#include "KeyImagePreperator.h"

//******************************************************************************
//*                             KeyImagePreparator                             *
//*                                                                            *
//*                          preparetes image for keying                       *
//*                                                                            * 
//* Converts image pixel value to abstract keyvalue L                          *                     
//*                                                                            *
//*                                                                            *
//* created new 18.1.2014 by TNT                                               *
//******************************************************************************

//------------------- construction and initialisation ----------------------

//*************************************************
// constructor
//
// does only init the member variables
// memory management is done by special functions
//*************************************************
imgproc::KeyImagePreparator::KeyImagePreparator()
{
}
                  
//*****************************
// destructor - do we need it?  
//*****************************
imgproc::KeyImagePreparator::~KeyImagePreparator(){}


//*************************************************************************
// SetImageBuffers
//
// sets the memories
// the setter has to make sure they are big enough. There is no check here.
//*************************************************************************
void imgproc::KeyImagePreparator::SetImageBuffers(float * const keyValues, 
                                                  char * const distances, 
                                                  unsigned int* const intTempbffer)
{
   KeyValues = keyValues;
   Distances = distances;
   IntTempbuffer = intTempbffer;
}

//****************************
// SetParameters
//
// sets the process parameters
//****************************
void imgproc::KeyImagePreparator::SetParameters(const unsigned int divider,       // size of tiles for background value finding (== height / divider), 
                                                const float threshold,            // lowest value of background. all below is foreground by definition
                                                const float autoThresholdadjust,  // corrects the automatically found threshold
                                                const unsigned int medianFilterRadius, // 0 means nothing
                                                const bool simpleThreshold,
                                                const KeyValueCalculatorParams& keyerParams)
{
  Divider = divider;
  Threshold = threshold;
  AutoThresholdadjust = autoThresholdadjust;
  MedianFilterRadius = medianFilterRadius;
  SimpleThreshold = simpleThreshold;
  KeyCalculator.SetParameters(keyerParams);
}  
 
//*****************************************************************************
// ProcessImageForKeying
// 
// pre process the image
// keyValues will be filled
// distances will be filled 
// (EK_PIXEL_FG_BACKGROUND == background, EK_PIXEL_NOT_PROCESSED == foreground) 
//
// INPUT:  InImage - unchanged
// OUTPUT: KeyValues, Distances with applied threshold
//*****************************************************************************
void imgproc::KeyImagePreparator::ProcessImageForKeying(const image::TTImage* const inImage){
  
  ImageIn = inImage;
  Width = inImage->Width();
  Height = inImage->Height();

  CalculateKeyValueFromInput();
  if (!SimpleThreshold) {
    ApplyThresholdByHistogrammAnalysis();
  }
  else{
    SetDistancesInitByThreshold();
  }
  SmoothSelection();

  //TestImageResult_Distance(TestImageOut); //#################
}

//*****************************************************************************
// CalculateKeyValueFromInput
//
// Creates the abstract key value from the image.
// For a simple (high-) luminance key its a black and white image of the image.
// TODO: make channel mixing cinfigurable in the future!
//
// INPUT:  InImage   - unchanged
// OUTPUT: KeyValues - set initially 
// TEMPORARELY USED: none
//*****************************************************************************
void imgproc::KeyImagePreparator::CalculateKeyValueFromInput(){

  //get rgb values and calculate abstract key value
  image::t_proc Rin, Gin, Bin;
  float Lin; 

  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){

      Rin = ImageIn->GetRed(x, y);
      Gin = ImageIn->GetGreen(x, y);
      Bin = ImageIn->GetBlue(x, y);

      Lin = KeyCalculator.CalcKeyValue(Rin, Gin, Bin);

      KeyValues[(x + y * Width)] = Lin;

    }
  }
}


//*********************************************************************************
// ApplyThresholdByHistogrammAnalysis
// 
// - goes in tiles through the image and build the local histogramm
// - guesses the real threshhold by analysing the histogramm
// - smeares the threshold values by bicubic interpolation over the image
// - applies the threshold and fills the distances buffer for further analysis
//
// INPUT:  KeyValues - unchanged
// OUTPUT: Distances - set initially 
// TEMPORARELY USED: none
//
//*********************************************************************************
void imgproc::KeyImagePreparator::ApplyThresholdByHistogrammAnalysis(){

  const unsigned int tileW = Width / Divider;
  const unsigned int tileH = Height / Divider;

  const unsigned int tilesHor = Divider;
  const unsigned int tilesVer = Divider;

  float * const backgroundValues = new float[tilesHor * tilesVer];

  Histogramm histogramm(HISTOGRAMM_ANALYSE_RESOLUTION);

  unsigned int foundBackgroundInTiles = 0;

  //STEP 1: loop through image tiles and make a historgramm analysis to find thresholds
  unsigned int xend, yend;
  for (unsigned int v = 0; v < tilesVer; ++v){
    for (unsigned int h = 0; h < tilesHor; ++h){
      //process tile
      histogramm.Reset();
      yend = v < (tilesVer - 1) ? tileH * (v + 1) : Height;
      for (unsigned int y = tileH * v; y < yend; ++y){
        xend = h < (tilesHor - 1) ? tileW * (h + 1) : Width;
        for (unsigned int x = tileW * h; x < xend; ++x){
          const float L = KeyValues[x + y * Width];
          histogramm.AddValueRel(L);
        }
      } 
      const std::vector<unsigned int> histVector = histogramm.GetSmoothedHistogramm(HISTOGRAMM_ANALYSE_SMOOTHFACTOR);
      const unsigned int max = histVector.back();
      const unsigned int threshHoldIndexInHistogramm = histogramm.GetIndexByRelValue(Threshold);
      const unsigned int backgroundBorderIndex = SearchForBackgroundBorderInHistogramm(histVector, threshHoldIndexInHistogramm);
      if (backgroundBorderIndex){
        //this only means, we found *something*
        //but it can be an artefact. e.g. if no background is actual available
        //Only value that are not to small compared to Threshold are allowed.
        //If they differ to much from each other is checked below in step 2. 
        const float backgroundValue = histogramm.GetRelValueByIndex(backgroundBorderIndex);
        if ((Threshold - backgroundValue) > HISTOGRAMM_ANALYSE_AUTO_THRESHOLD_ALLOWED_DIFFERENCE){
          backgroundValues[h + v * tilesHor] = 0.0f;
        }
        else{
          ++foundBackgroundInTiles;
          backgroundValues[h + v * tilesHor] = backgroundValue + AutoThresholdadjust;
        }
      }  
      else{
        backgroundValues[h + v * tilesHor] = 0.0f;
      }

      TestDrawHistogrammToTile(histVector, h, v, tileW, tileH, threshHoldIndexInHistogramm, backgroundBorderIndex, backgroundValues[h + v * tilesHor] > 0.0f);

      //end of tile
    }
  }

  //TestPrint_BackgroundValues("found Backgrounds", backgroundValues, tilesHor, tilesVer);

  //STEP 1a: APPLYING OF THRESHOLD WHEN NOTHING WAS FOUND
  //         no threshold could be detected
  //         so we just apply simple threshold then
  if (foundBackgroundInTiles == 0){
    SetDistancesInitByThreshold();
    return;
  }

  //STEP 2: ADDS MISSING VALUES BY INTERPOLATION
  //        checks if found background value is plausible. If not correct it. 
  //        correct missing tile-background value by interpolation from its neightbours
  //        theoretically after some loops all should be set, if at least one is found.
  bool correctedOne = true;
  while (correctedOne){
    correctedOne = false;
    for (unsigned int v = 0; v < tilesVer; ++v){
      for (unsigned int h = 0; h < tilesHor; ++h){
        const float currentValue = backgroundValues[h + v * tilesHor];
        const float interpolatedValue = InterpolateMissingBackgroudValueInTile(h, v, backgroundValues);
        if (interpolatedValue > 0.0f){
          //nothing detected ... use the interpolated value if existing
          if (currentValue == 0.0f){
            backgroundValues[h + v * tilesHor] = interpolatedValue;
            correctedOne = true;
          }
          //check for plausibility 
          else if (currentValue < (interpolatedValue - HISTOGRAMM_ANALYSE_THRESHOLD_LOWER_TOLERANCE)){
            backgroundValues[h + v * tilesHor] = interpolatedValue;
            correctedOne = true;
          }
        }
      }
    }
  }

  //TestPrint_BackgroundValues("after correction", backgroundValues, tilesHor, tilesVer);

  //STEP 3: ACTUAL APPLYING OF THRESHOLD
  //        use determind values for thresholding
  //        smear the tresholdvalus via bicubig interpolation of the thresholds found for each tile
  SetDistancesInitByBackgroundValues(backgroundValues);

  //clear temp buffers 
  delete[] backgroundValues;

}



//*****************************************************************************
// SearchForBackgroundBorderInHistogramm
//
// HELP: used in ApplyThresholdByHistogrammAnalysis
// 
// analyses the histogramm and finds the best mathing value for background value
// (indices in histogramm)
// return 0 if none can be detected
//*****************************************************************************
unsigned int imgproc::KeyImagePreparator::SearchForBackgroundBorderInHistogramm(const std::vector<unsigned int>& histVector,
                                                                                const unsigned int threshHoldIndexInHistogramm)
{
  const float SLOPE_FACTOR_TO_PEAK = 0.1f;
  const float SLOPE_REALATION_TO_PEAK = 0.3f;
  const float RELATION_TO_MAX_TO_BE_GOOD = 0.4f;

  const unsigned int max = histVector.back();

  std::vector<unsigned int> peakHeights;
  std::vector<unsigned int> peakPos;
  std::vector<unsigned int> slopeHeights;
  std::vector<unsigned int> slopePos;

  unsigned int searchType = 0; //0 search for peak, 1 search for slope, 2 check for positve 
  unsigned int peakValue = 0;
  unsigned int peakIndex = 0;
  int currSlope; 
  for (unsigned int i = histVector.size() - 2; i > 0; --i){
    const unsigned int hv1 = histVector[i - 1];
    const unsigned int hv = histVector[i];
    currSlope = static_cast<int>(hv1) - hv; 
    if (searchType == 0){
      if (hv1 > peakValue){ 
        peakValue = hv1;
        peakIndex = i - 1;
      }
      if (currSlope < 0){
        searchType = 1;
      }
    }
    else if (searchType == 1){
      if (currSlope > 0 || hv1 < (static_cast<float>(peakValue) * SLOPE_FACTOR_TO_PEAK)){
        peakHeights.push_back(peakValue);
        peakPos.push_back(peakIndex);
        slopeHeights.push_back(hv1);
        slopePos.push_back(i - 1);
        peakValue = 0;
        peakIndex = 0;
        searchType = currSlope > 0 ? 0 : 2;
      }
    }
    else{ //searchType == 2
      if (currSlope > 0){
        searchType = 0;
      }
    }
  } 

  //select best slope 
  unsigned int best = 0;
  for (unsigned int i = 0; i < slopePos.size(); ++i){
    //check if valid
    const unsigned int pos = slopePos[i];
    if (SLOPE_REALATION_TO_PEAK > static_cast<float>(slopeHeights[i]) / static_cast<float>(peakHeights[i])){
      if (best > 0){
        //check if it better
        //when still in range
        if (pos > threshHoldIndexInHistogramm){
          if (RELATION_TO_MAX_TO_BE_GOOD < static_cast<float>(peakHeights[i]) / static_cast<float>(max)){
            best = i + 1;
          }
        }
        else{
          break;
        }
      }
      //its the best
      else{
        best = i + 1;
      }
    }
  }

  unsigned int bestPos = best > 0 ? slopePos[best - 1] : 0;
  return bestPos;
}


//*****************************************************************************
// SetDistancesInitByThreshold
//
// HELP: used in ApplyThresholdByHistogrammAnalysis
//
// applies the threshold simply by unsing the given threshold value
// this is only neccessary if it couldn't be detected from the image
// (EK_PIXEL_FG_BACKGROUND == background, EK_PIXEL_NOT_PROCESSED == foreground) 
//*****************************************************************************
void imgproc::KeyImagePreparator::SetDistancesInitByThreshold(){
 for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      const float Lin = KeyValues[x + y * Width];
      if (Lin >= Threshold){
        Distances[x + y * Width] = EK_PIXEL_FG_BACKGROUND;
      }
      else{
        Distances[x + y * Width] = EK_PIXEL_NOT_PROCESSED;
      }
    }  
  } 
}

//*********************************************************
// InterpolateMissingBackgroudValueInTile
//
// HELP: used in ApplyThresholdByHistogrammAnalysis
//
// interpolates given tile value by sourounding neightbours
// returns interpolated value or 0 
//*********************************************************
float imgproc::KeyImagePreparator::InterpolateMissingBackgroudValueInTile(const unsigned int tileH, 
                                                                          const unsigned int tileV, 
                                                                          float * const backgroundValues)
{
  float weight = 0.0f;
  float value = 0.0f;

  unsigned int x1, y1;

  //-----left----
  if (tileH > 0){
    //upper
    if (tileV > 0){
      x1 = tileH - 1;
      y1 = tileV - 1;
      if (backgroundValues[x1 + y1 * Divider] > 0.0f){
        value += backgroundValues[x1 + y1 * Divider] * 0.707f;
        weight += 0.707f;
      }
    }
    //mid
    x1 = tileH - 1;
    y1 = tileV;
    if (backgroundValues[x1 + y1 * Divider] > 0.0f){
      value += backgroundValues[x1 + y1 * Divider];
      weight += 1.0f;
    }
    //lower
    if (tileV < (Divider - 1)){
      x1 = tileH - 1;
      y1 = tileV + 1;
      if (backgroundValues[x1 + y1 * Divider] > 0.0f){
        value += backgroundValues[x1 + y1 * Divider] * 0.707f;
        weight += 0.707f;
      }
    }
  }
  //------mid-----
  //upper
  if (tileV > 0){
    x1 = tileH;
    y1 = tileV - 1;
    if (backgroundValues[x1 + y1 * Divider] > 0.0f){
      value += backgroundValues[x1 + y1 * Divider];
      weight += 1.0f;
    }
  }
  //lower
  if (tileV < (Divider - 1)){
    x1 = tileH;
    y1 = tileV + 1;
    if (backgroundValues[x1 + y1 * Divider] > 0.0f){
      value += backgroundValues[x1 + y1 * Divider];
      weight += 1.0f;
    }
  }   
  //------right------
  if (tileH < (Divider - 1)){
    //upper
    if (tileV > 0){
      x1 = tileH + 1;
      y1 = tileV - 1;
      if (backgroundValues[x1 + y1 * Divider] > 0.0f){
        value += backgroundValues[x1 + y1 * Divider] * 0.707f;
        weight += 0.707f;
      }
    }
    //mid
    x1 = tileH + 1;
    y1 = tileV;
    if (backgroundValues[x1 + y1 * Divider] > 0.0f){
      value += backgroundValues[x1 + y1 * Divider];
      weight += 1.0f;
    }
    //lower
    if (tileV < (Divider - 1)){
      x1 = tileH + 1;
      y1 = tileV + 1;
      if (backgroundValues[x1 + y1 * Divider] > 0.0f){
        value += backgroundValues[x1 + y1 * Divider] * 0.707f;
        weight += 0.707f;
      }
    }
  }

  if (weight > 0.0f){
    value /= weight;
    return value;
  }
  else{
    return 0.0f;
  }
 
}

//***************************************************************
// SetDistancesInitByBackgroundValues
//
// HELP: used in ApplyThresholdByHistogrammAnalysis
//
// applies the threshold by interpolation of the backgroundValues
// determinded by histogramm analysis
//***************************************************************
void imgproc::KeyImagePreparator::SetDistancesInitByBackgroundValues(const float * const backgroundValues){
  const unsigned int tileW = Width / Divider;
  const unsigned int tileH = Height / Divider;

  BicubicInterpolatorKeying interpolator;

  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){

      const float xrel = (static_cast<float>(x) - static_cast<float>(tileW) / 2.0f) / static_cast<float>(tileW); 
      const float yrel = (static_cast<float>(y) - static_cast<float>(tileH) / 2.0f) / static_cast<float>(tileH); 
      const float backgroundThresholdInterpolated = interpolator.GetInterpolated(xrel, yrel, backgroundValues, Divider, Divider);
      
      const float Lin = KeyValues[x + y * Width];
      if (Lin >= backgroundThresholdInterpolated){
        Distances[x + y * Width] = EK_PIXEL_FG_BACKGROUND;
      }
      else{
        Distances[x + y * Width] = EK_PIXEL_NOT_PROCESSED;
      }
    }
  }

}

//***********************************************
// SmoothSelection
//
// removes small areas and smoothes out selection
//
// INPUT:  Distances - prefilled
// OUTPUT: Distances - smoothed  
// TEMPORARELY USED: IntTempbuffer
//***********************************************
void imgproc::KeyImagePreparator::SmoothSelection(){

  //NOTE: temp results will be in IntTempbuffer
  //      It's not necessary to copy the result back into Distances
  //      If this methods use the right input buffer.
  //      Only the result at the end must be in Distances
  if (MedianFilterRadius > 0) MedianFilterDistances();

  //HandleEnclaves();
}

//***********************************************
// HELP: MedianFilterDistances
//
// INPUT:  Distances - prefilled
// OUTPUT: Distances - filtered  
// TEMPORARELY USED: IntTempbuffer
//***********************************************
void imgproc::KeyImagePreparator::MedianFilterDistances(){

  int xg, yg;

  const unsigned int size = MedianFilterRadius * 2 + 1;
  const unsigned int medianThreshold = size * size / 2;
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){

      unsigned int countBackground = 0;
      for (unsigned int j = 0; j < size; j++){
        yg = static_cast<int>(y + j) - MedianFilterRadius;
        if (yg >= 0 && static_cast<unsigned int>(yg) < Height){
          for (unsigned int i = 0; i < size; i++){
            xg = static_cast<int>(x + i) - MedianFilterRadius;
            if (xg >= 0 && static_cast<unsigned int>(xg) < Width){
              if (Distances[xg + yg * Width] == EK_PIXEL_FG_BACKGROUND){
                ++countBackground;
              }
            }
          }
        }
      }

      if (countBackground > medianThreshold){
        IntTempbuffer[x + y * Width] = EK_PIXEL_FG_BACKGROUND;
      }
      else{
        IntTempbuffer[x + y * Width] = EK_PIXEL_NOT_PROCESSED;
      }
    }
  }

  //we can skip this if next method works from IntTempbuffer
  //never the less the result must be in Distances at the end
  for (unsigned int i = 0; i < Width * Height; ++i){
    Distances[i] = IntTempbuffer[i];
  }

}

//***********************************************
// HELP: HandleEnclaves
//
// INPUT:  Distances - prefilled
// OUTPUT: Distances - filtered  
// TEMPORARELY USED: IntTempbuffer
//***********************************************
void imgproc::KeyImagePreparator::HandleEnclaves(){



  //we can skip this if next method works from IntTempbuffer
  //never the less the result must be in Distances at the end
  for (unsigned int i = 0; i < Width * Height; ++i){
    Distances[i] = IntTempbuffer[i];
  }
}



//--------------------------------- test methods ---------------------------------

//*************************
// TestDrawHistogrammToTile
//*************************
void imgproc::KeyImagePreparator::TestDrawHistogrammToTile(const std::vector<unsigned int>& histVector, 
                                                           const unsigned int h, const unsigned int v, 
                                                           const unsigned int tileW, const unsigned int tileH,
                                                           const unsigned int highlightLow,
                                                           const unsigned int highlightHigh,
                                                           const bool valid)
{
  const unsigned int SPACE_VERT = 20;
  const unsigned int SPACE_HOR = 20;
  const unsigned int drawHeight = tileH - SPACE_VERT;

  const unsigned int x0 = h * tileW + SPACE_HOR / 2;
  const unsigned int y0 = v * tileH + SPACE_VERT / 2;

  unsigned int yg;

  const float max = static_cast<float>(histVector.back());
  for (unsigned int i = 0; i < (histVector.size() - 1); ++i){
    const unsigned int length = static_cast<unsigned int>(static_cast<float>(drawHeight * histVector[i]) / max + 0.5f); 
    const unsigned int x = x0 + i;
    if (i == highlightHigh){
      for (unsigned int y = y0; y <= (y0 + length); ++y){
        yg = y0 * 2 + drawHeight - y;
        TestImageOut->SetRed(x, yg, image::TTColorConv::ProcFromU8(255));
        TestImageOut->SetGreen(x, yg, image::TTColorConv::ProcFromU8(255));
        TestImageOut->SetBlue(x, yg, image::TTColorConv::ProcFromU8(10));
      }
      for (unsigned int y = (y0 + length + 1); y <= (y0 + drawHeight); ++y){
        yg = y0 * 2 + drawHeight - y;
        TestImageOut->SetRed(x, yg, image::TTColorConv::ProcFromU8(10));
        TestImageOut->SetGreen(x, yg, image::TTColorConv::ProcFromU8(255));
        TestImageOut->SetBlue(x, yg, image::TTColorConv::ProcFromU8(10));
      }
    }
    else if (i == highlightLow){
      for (unsigned int y = y0; y <= (y0 + length); ++y){
        yg = y0 * 2 + drawHeight - y;
        TestImageOut->SetRed(x, yg, image::TTColorConv::ProcFromU8(10));
        TestImageOut->SetGreen(x, yg, image::TTColorConv::ProcFromU8(255));
        TestImageOut->SetBlue(x, yg, image::TTColorConv::ProcFromU8(255));
      }
      for (unsigned int y = (y0 + length + 1); y <= (y0 + drawHeight); ++y){
        yg = y0 * 2 + drawHeight - y;
        TestImageOut->SetRed(x, yg, image::TTColorConv::ProcFromU8(255));
        TestImageOut->SetGreen(x, yg, image::TTColorConv::ProcFromU8(10));
        TestImageOut->SetBlue(x, yg, image::TTColorConv::ProcFromU8(10));
      }
    }
    
    else{
      for (unsigned int y = y0; y <= (y0 + length); ++y){
        yg = y0 * 2 + drawHeight - y;
        if (valid){
          TestImageOut->SetRed(x, yg, image::TTColorConv::ProcFromU8(10));
          TestImageOut->SetGreen(x, yg, image::TTColorConv::ProcFromU8(30));
          TestImageOut->SetBlue(x, yg, image::TTColorConv::ProcFromU8(255));
        }
        else{
          TestImageOut->SetRed(x, yg, image::TTColorConv::ProcFromU8(255));
          TestImageOut->SetGreen(x, yg, image::TTColorConv::ProcFromU8(50));
          TestImageOut->SetBlue(x, yg, image::TTColorConv::ProcFromU8(10));
        }
      }
    }
  }
}


//****************************************
// SetTestOutImage
// 
// sets buffer for test between processing
//****************************************
void imgproc::KeyImagePreparator::SetTestOutImage(image::TTImage* const outImage){
  TestImageOut = outImage;
}

//**********************************
// TestImageResult_KeyValues
//
// writes test stuff to the outimage
//**********************************
void imgproc::KeyImagePreparator::TestImageResult_KeyValues(image::TTImage* const outImage){
  float keyvalue;
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      keyvalue = KeyValues[x + y * Width];
      if (keyvalue < 0.0f) keyvalue = 0.0f;
      if (keyvalue > 1.0f) keyvalue = 1.0f;
      outImage->SetRed(x, y, keyvalue);
      outImage->SetGreen(x, y, keyvalue);
      outImage->SetBlue(x, y, keyvalue);
      outImage->SetAlpha(x, y, image::TTColorConv::ProcAlphaOpaque());
    }
  }
}


//**********************************
// TestImageResult_KeyValues
// 
// writes test stuff to the outimage
//**********************************
void imgproc::KeyImagePreparator::TestImageResult_Distance(image::TTImage* const outImage){
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      const unsigned int distance = Distances[x + y * Width];
      if (Distances[x + y * Width] == EK_PIXEL_FG_BACKGROUND){
        outImage->SetRed(x, y, image::TTColorConv::ProcFromU8(50));
        outImage->SetGreen(x, y, image::TTColorConv::ProcFromU8(60));
        outImage->SetBlue(x, y, image::TTColorConv::ProcFromU8(255));
      }
      else{
        outImage->SetRed(x, y, image::TTColorConv::ProcFromU8(255));
        outImage->SetGreen(x, y, image::TTColorConv::ProcFromU8(60));
        outImage->SetBlue(x, y, image::TTColorConv::ProcFromU8(30));
      }
      outImage->SetAlpha(x, y, image::TTColorConv::ProcAlphaOpaque());
    }
  }
}

//***************************
// TestPrint_BackgroundValues
// 
// writes values to consoled
//***************************
void imgproc::KeyImagePreparator::TestPrint_BackgroundValues(const std::string& label, float * const backgroundValues, const unsigned int tilesHor, const unsigned int tilesVer){
  std::cout << "------------------ " << label << " -----------------------" << std::endl;
  for (unsigned int v = 0; v < tilesVer; ++v){
    for (unsigned int h = 0; h < tilesHor; ++h){
      std::cout << backgroundValues[h + v * tilesHor] << " ";
    }
    std::cout << std::endl;
  }
  std::cout << "-----------------------------------------" << std::endl;

}

