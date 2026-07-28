# EdgeKeyer – Analyse & Roadmap

Stand: 2026-06-27. Ergänzt die ursprüngliche `analyse_claude` (Performance-Erstbefund).
Alle Datei/Zeilen-Verweise auf `EdgeKeyerPrototype/EdgeKeyerPrototype/EdgeKeyerPrototype/`.

---

## 0. Was der Algorithmus ist

Kein Chroma-Keyer, sondern ein **geometrischer Gradient-Matting-Algorithmus** auf
Luminanzbasis. Pipeline (`EdgeKeyer::KeyImage`, EdgeKeyer.cpp:220 + `AnalyseGeometry`,
KeyGeometricAnalyser.cpp:87):

1. **KeyImagePreparator** – lokaler Auto-Schwellwert per Kachel-Histogramm, bikubisch
   übers Bild interpoliert → Binärmaske in `Distances`.
2. **KeyGeometricAnalyser** – zweiseitige Distanztransformation (FG/BG),
   Gradientenrichtungen, Predecessor/Successor-Ketten, Hem-Erkennung.
3. **BackgroundValueCollector** – propagiert saubere Hintergrundfarbe entlang der
   Ketten ins Bild → ortsabhängige BG-Farbmap.
4. **GradientKeyRenderer** – liest Key-Werte entlang der Predecessor-Kette, analysiert
   das Ramp-Profil → echte Semi-Transparenz (Haare) vs. harte Kante.

Urteil: konzeptionell stark. Ramp-*Profil* statt nur Distanzwert ist ungewöhnlich und
gut für Backlight/Screens, wo Chroma-Keying versagt.

---

## 1. Performance – deutliche Verbesserungen möglich (15–40× realistisch)

### 1.1 Distanztransformation – größtes Problem
`CalcBackgroundDistances` / `CalcForeGroundDistances` (KeyGeometricAnalyser.cpp:156 / 250)
sind BFS als wiederholter Vollbild-Scan:
```cpp
for (r = 0; r <= Rampwidth; ++r)        // FG-Variante sogar r < Rampwidth*2
  for (y …) for (x …)
    if (TempDistances[...] == r) { …expandiere… }
```
- O(W·H·Rampwidth), FG doppelt. ~99 % der Iterationen treffen `== r` nicht → reine
  Bandbreite, miserable Cache-Lokalität.
- **Fix:** echte Queue-BFS / Ping-Pong-Frontier. Jeder Bandpixel einmal → O(Band).
  Bei Rampwidth 20 grob **10–20×**. Vollständige zweipass-EDT (Felzenszwalb) lohnt
  NICHT, da nur ein schmales Band gebraucht wird – bandbegrenzte Queue ist schneller
  und einfacher.
- **Achtung:** derselbe Rescan-Muster steckt auch im `BackgroundValueCollector`
  (CollectBackgroundFromOutsideToInside, BackgroundValueCollector.cpp:149) → profitiert
  vom selben Umbau.

### 1.2 Bikubik pro Pixel
`SetDistancesInitByBackgroundValues` (KeyImagePreparator.cpp:471) ruft
`interpolator.GetInterpolated()` für jeden Pixel. Threshold-Map ist nur Divider×Divider
(z.B. 7×7) → einmal in Float-Array vorberechnen, dann Array-Lookup.

### 1.3 sqrt in Hem-Suche
`SearchHemByRadius` (8 Stellen ab KeyGeometricAnalyser.cpp:1253): alle Vergleiche `d<dMin`
→ mit quadrierten Distanzen vergleichen, sqrt nur einmal am Ende.

### 1.4 "Median"-Filter
`MedianFilterDistances` (KeyImagePreparator.cpp:523) ist binärer Mehrheitsfilter
O(W·H·(2R+1)²). R nur 1–2 → niedrige Priorität. SAT machte es O(W·H).

### 1.5 Kein Multithreading
Header: "Not thread safe". Alle Vollbild-Pässe außer der BFS sind pixelunabhängig und
tile-parallelisierbar (Threshold, Combine, Directions, Hem, finales Rendern).

### 1.6 Speicher
`RampKeyValues` = W·H·Rampwidth·2 floats. 4K + Rampwidth 20 ≈ **1,3 GB** nur dieser
Buffer. Für AE/interaktiv: Ramp-Profil on-the-fly lesen statt voll materialisieren.

### 1.7 Inkonsistenz (kein Crash)
`GetProcessBufferSize` budgetiert `Distances` mit sizeof(unsigned int) (EdgeKeyer.cpp:86),
`SetProcessBuffers` legt mit sizeof(char) aus (Z.115). Über-allokiert, beim Aufräumen
vereinheitlichen.

---

## 2. Automatischer Haar-/Detail-Durchgang (Ziel fürs AE-Plugin)

### 2.1 Ist-Zustand: zwei manuelle Jobs
Pro Shot lief ein `KEYTYPE_EDGE_KEYER` (Silhouette) + separater `KEYTYPE_GLOBAL_KEYER`
(Output `..._hair`, Suffix `_HAIR_DARKER`) mit **3 handgepipetteten Farben**
(Himmel / Haar-an-Kante / Haar-dunkel; siehe KeyMain.cpp:100-110).

`GlobalKeyer::GetKeyfactor` (GlobalKeyer.cpp:156) = **globale** Farb-Linien-Projektion
`k = (lumIn - lumF)/(lumB - lumF)` mit globalen Pipettenfarben. Aktiv ist eine
handabgestimmte Kanalmischung `-0.9R+0.4G+1.64B` (radiale Distanzvariante auskommentiert).

### 2.2 Zentrale Erkenntnis: halbe Automatik existiert schon
Der `BackgroundValueCollector` baut bereits eine **ortsabhängige BG-Farbmap**:
- Prefill: BG-Pixel = eigene RGB (saubere Stützstellen), FG-Pixel = 0
  (BackgroundValueCollector.cpp:107).
- Wellenfront außen→innen über vorzeichenbehaftete `Distances` (neg=BG, 0=Kante,
  pos=FG bis Rampwidth*2).
- Pro Pixel: im BG (r≤0) helleren von Eigen-/Vorgängerwert nehmen (Heuristik gegen
  Kontamination, Z.190); im FG (r>0) Vorgängerwert weitertragen = **BG hinter Haar
  extrapolieren**.
- Glättung längs des Rings (3×3-Gauß, nur Nachbarn mit `Distances==r`).

### 2.3 BUGS im Collector (vor Portierung fixen!)
`ReadBackgroundColorAtOnePixelAndPeriphery`, rechter Block:
- Z.364 `y1 = 1;`     → muss `y1 = y;`
- Z.374 `y1 = 1 + 1;` → muss `y1 = y + 1;`
Rechte Peripherie-Proben lesen aus Bildzeile 1/2 statt aus `y`. Maskiert, weil nur
Glättungsterm – aber falsch. Nicht in den FG-Collector mitkopieren.

### 2.4 Neu: ForegroundValueCollector (Spiegelbild, ~1 Tag)
Gespiegelte Kopie, Geometrie (Directions/Ketten) wird geteilt. Vier Änderungen:
1. Prefill umdrehen: FG-Pixel = eigene RGB, BG = 0.
2. Laufrichtung umdrehen: hohes r (tiefer FG) → niedriges r.
3. Ketten: `Successors` statt `Predecessors` als Quelle.
4. Gewinner-Heuristik umdrehen: dunklere Probe gewinnt (niedrigerer Key-Value) –
   ersetzt die manuelle `ForegroundDarkest`-Pipette.
Kosten: +1 W·H·3-Float-Buffer. Empfehlung: gemeinsame, richtungsparametrisierte Basis
ziehen statt 3×3-Block zweimal pflegen.

### 2.5 Strukturerkennung (Teil A) → Confidence-Map S ∈ [0,1]
Ersetzt den primitiven `ApplyCorrectionForSmallDetails` (GradientKeyRenderer.cpp:1100,
nutzt heute nur Ramp-Länge als Indikator + festen Transparenz-Push).

Signale:
- **Ramp-Länge** `rampLength` – liegt vor (rampHandlingValues).
- **High-Pass-Energie** – Gauß-Differenz vorhanden (GlobalKeyer.cpp:316).
- **Key-Ambiguität** `4·key·(1-key)` – als Gate, nur wo Edge-Key unentschlossen.

Zusammenführen:
```
S = Band(d) · Ambiguität(key) · f(struktur)      // danach räumlich glätten
```
`Band(d)`: harte Restriktion aufs Ramp-Band (|d| ≤ RampWidth·k) – wichtigste Absicherung
gegen Falsch-Positive.

### 2.6 Finaler Blend
```
α_color = clamp( GetKeyfactor(C, FG[x,y], BG[x,y]) )    // GetKeyfactor lokal gefüttert
α_final = (1 - S·strength)·α_geo + (S·strength)·α_color
```
- `strength=0` ⇒ exakt heutiges Verhalten (Regressionstest gegen Projektkopie!).
- Farbkorrektur/Desaturation analog mit `BG[x,y]` statt globaler Farbe → Haarsaum-
  Farbstich verschwindet ortsabhängig.

### 2.7 Risiken
- Falsch-Positive (Textur im Himmel, Motion-Blur) → `Structure Sensitivity`-Regler +
  Bandbindung.
- Sample-Mangel hinter dichtem Haar → S dort dämpfen. Signal vorhanden: `n`-Returnwert
  von `ReadBackgroundColorFromPredecessors` (heute verworfen) = BG-Konfidenz.
- Temporal: S aus Varianz flackert → erst räumliche Glättung, echte Zeitstabilisierung
  später.
- Pipette als manuellen Override behalten (Auto = Default).

### 2.8 Pinch-Point Leak ("Achselhöhlenproblem")
Heller Restfleck (1px / 2×2 / 3×3) in spitzen, konkaven Vordergrund-Zwickeln (Achseln,
Finger-/Bein-Zwischenräume). Hintergrund schimmert durch, aber der Pixel ist durch
optische Verschmierung dunkler als offener Himmel → wird als FG/halbtransparent
fehldetektiert. Sichtbar v.a. bei dunklem Vordergrund.

Fehlerkette:
1. **Schwellwert-Wurzel:** optische Verschmierung mischt helles Sky mit dunklem FG →
   Keyvalue fällt unter den lokal interpolierten Threshold → als `NOT_PROCESSED`
   (FG-Seite) klassifiziert, schon vor der Geometrie.
2. **Geometrie holt's nicht zurück:** im engen Zwickel sehr kurze, mehrdeutige Ramp.
   Hem-Detektor (`SearchHemByRadius`) erhält *konvexe* Spitzen (Haar), entfernt aber
   keine *konkaven* Zwickel.
3. **Sichtbar:** Restfleck heller als dunkler FG ringsum.

WICHTIG: lokales Farb-Matting allein reicht NICHT — der abgedunkelte Pixel liegt
farblich zwischen lokalem Sky und FG → `GetKeyfactor` gibt Bruchteil-Alpha, Fleck bleibt
matt sichtbar. Es ist eine **topologische/morphologische** Entscheidung: Zwickel zu
schmal für echten FG → voll entfernen.

Erkennungssignale (aus vorhandenen Strukturen):
- **Topologie:** Connected-Components auf Threshold-Map; Haupt-BG = vom Bildrand
  erreichbare Riesenkomponente, getrennte Kleinstkomponenten = eingeschlossen. Das ist
  das nie umgesetzte `HandleEnclaves()` (auskommentiert KeyImagePreparator.cpp:513).
- **Konkavität:** spiegelbildlich zum Hem-Detektor (8-Sektoren-Border) – konvex behalten,
  konkav = Kandidat.
- **Größe:** `Max Pocket Size`-Guard (1–3 px).
- **Lokaler Kontrast:** `L_pixel ≫ L_localFG` (lokale FG-Map aus 2.4) + helles BG nahe.

Fix: chirurgischer Post-Pass **"Pocket Cleanup"** = endlich implementiertes
`HandleEnclaves`, aber konkavitäts- + helligkeitsgegated → kleine helle Ausreißer in
konkaven, BG-nahen Zwickeln auf `α=0` (1px-Feather). Gating schützt legitime helle
FG-Details (Schmuck, Augen-Glanzlicht, Wasserfunkeln) – die liegen nicht in
BG-verbundenen Zwickeln. Gehört in die Struktur/Cleanup-Familie (nach ForegroundCollector),
nutzt PixelTypes + Hem-Sektor-Maschinerie + lokale FG-Map mit.

### 2.9 Hem-Stufe: berechnet, aber unkonsumiert ("totes Holz")
Ein **Hem** (Saum) ist ein Ramp-Pixel, an dem das 1-Kante-Modell bricht: Kante auf
*mehreren* Seiten → dünne Haarsträhne, Spitze/Tip, oder konkaver Zwickel. Soll zu zwei
Ramps statt einer gehören.

Ablauf:
- `SearchForegroundHemByRadius` / `SearchBackgroundHemByRadius` (KeyGeometricAnalyser.cpp:
  1168 / 1187) → `SearchHemByRadius` (Z.1204): Quadratring mit Halbkante R=|Distance| um
  den Pixel, scannt die 4 Seiten nach Kantenpixeln (`Distances==0`), merkt globales
  Minimum (`nearestSector`) + Minimum je 8-Sektor (`dMinBySec[8]`).
- `CheckIfHemPixel` (Z.1627): Hem, wenn auch im **gegenüberliegenden** Sektor eine Kante
  liegt. Abgesichert durch `CalcScalarProduct` (Z.1853): Skalarprodukt der zwei
  Kantenrichtungen **< 0** ⇒ Winkel > 90° ⇒ echte gegenüberliegende Kanten (Pinch/Spitze),
  nicht nur gekrümmte durchgehende Kante.
- Speichert `EK_PIXELTYPE_HEM` + `BorderDirections[*2]` (primär) / `[*2+1]` (zweite,
  gegenüberliegende Kante). Absicht: Renderer sollte Ramp entlang BEIDER Kanten lesen.

POINTE: aktuell **nicht ins Keying angeschlossen**.
- `BorderDirections` wird nirgends gelesen, nur geschrieben.
- `EK_PIXELTYPE_HEM` nur in `TestImageResult_PixelTypes` (Z.2007/2039 = Debug-Viz) gelesen.
- Läuft also pro Frame mit (teure 8-Sektor-Scans + sqrt), Ergebnis wird verworfen.

Zwei latente Bugs (heute harmlos, weil Ergebnis verworfen – zünden beim Anschließen):
- Z.1643: `yMinBySec[34]` → Out-of-Bounds (Array Größe 8), soll `[3]`.
- Z.1814: `case 7` prüft `dMinBySec[3]`, nutzt aber `xMinBySec[7]/yMinBySec[7]` →
  Sektor-Mismatch (Muster der anderen Cases wäre `[3]`/`[3]`).

Relevanz: das ist die fertige Geometrie-Maschine für 2.5 (Struktur) und 2.8 (Pinch-Point).
**Skalarprodukt-Vorzeichen = konvex/konkav-Diskriminator** – konvexe Spitzen (Haar)
behalten, konkave Zwickel (Achsel) → Pocket-Cleanup-Kandidat. Beim Umbau dreierlei
zugleich: Bugs fixen, Hem im Renderer konsumieren (dünne Haare), konkave Variante fürs
Pocket-Cleanup abzweigen. Vorsicht beim Perf-Umbau (1.x): die sqrt-Scans hier nicht
"optimieren" bevor entschieden ist, ob/wie die Stufe konsumiert wird.

### 2.10 Renderer: zweite Kantenrichtung konsumieren — Designentscheidung A vs. B
Wie der Renderer HEUTE EINE Ramp liest:
- `CollectKeyValues` → `RampKeyValues` (GradientKeyRenderer.cpp:149): pro Pixel ein
  Key-Wert-**Profil** entlang der Predecessor-Kette zur *nächsten* Kante. Pixel erbt
  Vorgänger-Teilprofil (gemittelt + 3×3-Periphery, `ReadKeyValuesAndAddToTemp`) und hängt
  eigenen Wert an Position rCurr an (Z.203). Dieses Profil liest der `KeyRampAnalyser`
  (sanfter Anstieg = Semi-Transparenz vs. Sprung = harte Kante).
- `CalcForegroundValuesInForegroundRamp` (Z.366): innen→außen, `AnalyseRampFromPixel` +
  rekursive Propagation, `ProcCounter` markiert Erledigtes.
- Grundannahme: **jeder Pixel gehört zu GENAU EINER Ramp / hat EINE nächste Kante.**

Smoking Guns (Hem-Konsum geplant, nie gebaut):
- Z.123 `//TODO hem!!!!!` direkt nach CollectKeyValues.
- Z.372 Kommentar "the hems should have been processed before" — Hauptschleife setzt
  einen Hem-Pass voraus, der fehlt.

Warum 1 Ramp bei Hems falsch: dünne Strähne sitzt ZWISCHEN zwei Kanten, Hintergrundanteil
von beiden Seiten, erreicht in der Mitte nie Voll-FG → Ein-Kante-Modell überschätzt
Deckung → Strähne zu opak.

Was Konsum der zweiten Richtung (`BorderDirections[*2+1]`) bräuchte:
1. Eigener Hem-Pass VOR der Hauptschleife (das fehlende TODO), markiert Hems via
   ProcCounter>0.
2. Zweites Profil entlang `[*2+1]`. Endpunkt, keine Kette → entweder On-the-fly-
   Linien-Sampling Pixel→Endpunkt (kein Extra-Speicher) ODER zweite Predecessor-Kette
   (sauberer, +1 RampKeyValues-Slot/Hem-Pixel).
3. Beidseitiges Profil kombinieren: zwei kurze Ramps, Mittelmaximum < Voll-FG ⇒
   halbtransparent + BG von beiden Seiten, KEINE lange opake Ramp. (= echter neuer
   Analyse-Algorithmus, nicht nur Verkabelung.)

ENTSCHEIDUNG — zwei Wege zum selben Ziel (korrekte Dünn-Haar-Deckung):
- **Weg A (Hem-Doppelramp):** rein geometrisch/profilbasiert. Aufwendig (neuer beidseitiger
  Analyse-Algo).
- **Weg B (lokales Farb-Matting, = 2.4/2.5):** mit lokalem FG[x,y] UND BG[x,y] ist
  `α_color = GetKeyfactor(C,FG,BG)` für die Strähne direkt korrekt — beidseitiger BG steckt
  schon in der propagierten BG-Map. Macht die teure Hem-Doppelramp für die Deckungs-
  schätzung weitgehend überflüssig.
- **Empfehlung: B.** Weniger neuer Spezialcode, löst Haar UND Pinch-Point (2.8) mit
  derselben Infrastruktur. Hem-*Geometrie* bleibt wertvoll für 2.8 (konkav/konvex) und zum
  Gaten, wo Farb-Matting greift — aber kein eigenes Profil-Verfahren nötig.

---

## 3. AE-Plugin

Machbar (du hast die Erfahrung: ThreeSixty, ChromeErazor). Kern ist AE-frei, sauber
modularisiert, keine Fremdabhängigkeiten außer TTLibs.

Stolpersteine:
- Mehrere sequentielle Vollbild-Pässe → `iterate_generic` parallelisiert nur einen Pass;
  Pässe sequentiell in `RenderImage()` orchestrieren (wie ChromeErazor), je Pass intern
  parallel.
- `TTImage` → `PF_LayerDef`-Adapter.
- Speicher (1,3 GB @4K) im Pre-Render-Buffer; vorher on-the-fly RampKeyValues.
- UI: Basis vs. Experte gruppieren. Haar: 1 Häkchen "Hair/Detail Recovery" +
  Structure Sensitivity / Recovery Strength / Detail Softness, darunter manuelle
  Override-Pipetten.

---

## 4. Empfohlene Reihenfolge

0. **Projekt kopieren** (A/B-Vergleich) – erledigt der User.
1. Collector-Bugs (2.3) fixen.
2. **Queue-BFS** für Distanztransformation (1.1) – größter Hebel, isoliert gegen
   KeyMain.cpp-Referenzbilder testbar.
3. Bikubik-Vorberechnung (1.2) + sqrt-Eliminierung (1.3) + Tile-Multithreading (1.5).
4. **ForegroundValueCollector** (2.4) – Voraussetzung für α_color.
5. Confidence S ohne High-Pass (nur Ramp-Länge + Ambiguität), Debug-Output
   `KEYRESULT_STRUCTURE_CONFIDENCE`. Blend mit `strength=0` muss pixelidentisch sein.
6. High-Pass zuschalten, Sensitivity abstimmen.
7. **Pocket Cleanup** gegen Pinch-Point Leak (2.8) – Connected-Components +
   Konkavitäts-/Helligkeits-Gating, nutzt lokale FG-Map.
8. **Dann** AE-Portierung.

Grundsatz: erst optimieren/automatisieren, dann portieren – sonst friert man den
langsamen Code in AE ein.
