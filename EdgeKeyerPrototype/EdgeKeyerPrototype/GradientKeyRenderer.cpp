#include "GradientKeyRenderer.h"


//******************************************************************************
//*                            GradientKeyRenderer                             *
//*                                                                            *
//* Implementation of key image renderering where the ramps were processed     *
//* by going through the "gradient" (means distances) from outside to inside.  *
//* And additionally into the background ramp to get smoother egdes.           *
//*                                                                            *
//* created new 16.2.2014 by TNT                                               *
//******************************************************************************

//------------------- construction and initialisation ----------------------

//*************************************************
// constructor
//
// does only init the member variables
// memory management is done by special functions
//*************************************************
imgproc::GradientKeyRenderer::GradientKeyRenderer()
{
}
        
//*****************************
// destructor - do we need it?  
//*****************************
imgproc::GradientKeyRenderer::~GradientKeyRenderer(){}

//*************************************************************************
// SetImageBuffers
//
// sets the memories
// the setter has to make sure they are big enough. There is no check here.
//*************************************************************************
void imgproc::GradientKeyRenderer::SetImageBuffers(const float * const keyValues,
                                                   const image::t_proc * const backgroundValues,
                                                   float * const foregroundValues,
                                                   float * const foregroundValuesDesat,
                                                   image::t_proc * const renderImage,
                                                   float * const tempBuffer,
                                                   unsigned int * const procCounter, 
                                                   unsigned int * const roundIndex,
                                                   const unsigned char * const pixelTypes,
                                                   const char * const distances,
                                                   const unsigned char * const directions,
                                                   const unsigned int * const predecessors,
                                                   unsigned int * const successors,
                                                   const unsigned int * const borderDirections,
                                                   float * const rampKeyValues)
{
  KeyValues = keyValues;
  BackgroundValues = backgroundValues;
  ForegroundValues = foregroundValues;
  ForegroundValuesDesat = foregroundValuesDesat;
  TempBuffer = tempBuffer;
  RenderImage = renderImage;
  ProcCounter = procCounter;
  RoundIndex = roundIndex;
  PixelTypes = pixelTypes;
  Distances = distances;
  Directions = directions;
  Predecessors = predecessors;
  Successors = successors;
  BorderDirections = borderDirections;
  RampKeyValues = rampKeyValues;
}

//****************************
// SetParameters
//
// sets the process parameters
//****************************
void imgproc::GradientKeyRenderer::SetParameters(const unsigned int rampwidth,     // width of the stripe to analyse
                                                 const KeyValueCalculatorParams& keyerParams,
                                                 const float sharpness,
                                                 const float innerTransparencyThreshold,
                                                 const float foregroundBydefinition,
                                                 const float desaturationDarkerFactor,
                                                 const float smallDetailsSize,
                                                 const float smallDetailsSizeTolerance,
                                                 const float smallDetailsTransparency)
{
  RampWidth = rampwidth;
  DesaturationDarkerFactor = desaturationDarkerFactor;
  KeyCalculator.SetParameters(keyerParams);
  Analyser.Init(rampwidth);
  Analyser.SetParams(sharpness, innerTransparencyThreshold, foregroundBydefinition);
  SmallDetailsSize = smallDetailsSize;
  SmallDetailsSizeTolerance = smallDetailsSizeTolerance;
  SmallDetailsTransparency = smallDetailsTransparency;
}  

//**********************************
// keys the image
//
// INPUT:  InImage - unchanged
//         Distances - unchanged
//         Directions - unchanged
//         PixelTypes - unchanged
// OUTPUT: imageOut 
//         alphaOut
//         
// TEMP:   ProcCounter;
//***********************************
void imgproc::GradientKeyRenderer::KeyImage(const image::TTImage* const inImage,
                                            image::TTImage* const imageOut, 
                                            image::TTImage* const alphaOut,
                                            const unsigned int w, 
                                            const unsigned int h, 
                                            const unsigned int channels)
{
  ImageIn = inImage;
  ImageOut = imageOut;
  AlphaOut = alphaOut;
  Width = w;
  Height = h;
  ColorChannels = channels;

  //builds ramps values
  CollectKeyValues();
  //TODO hem!!!!!

  //gets and prepares the foreground values
  ResetRenderBuffers();
  CalcForegroundValuesInForegroundRamp();
  SetForegroundValuesInBackgroundRamp();
  SmoothForegroundValues(true);

  WriteResultImage();

  //test
  Analyser.Stat_TestPrint();
}

//**************************************
// CollectKeyValues
//
// collects the key values over the ramp
//
// INPUT:  KeyValues - unchanged
//         Distances - unchanged
//         PixelTypes - unchanged
//         Predecessors - unchanged
//
// OUTPUT: RampKeyValues 
//***************************************
void imgproc::GradientKeyRenderer::CollectKeyValues(){
  for (unsigned int r = 0; r < RampWidth * 2; ++r){
    for (unsigned int y = 0; y < Height; y++){
      for (unsigned int x = 0; x < Width; x++){
        if (Distances[x + y * Width] == r){
          ReadRampValuesOnePixel(x, y, r);
        }
      }
    }
  }
}


//**********************************************************
// ReadRampValuesOnePixel
// 
//
// reads the ramp values from the predecessor and sums them 
//**********************************************************
void imgproc::GradientKeyRenderer::ReadRampValuesOnePixel(const unsigned int x, const unsigned int y, const unsigned int rCurr){
  
  float * tempRamp = new float[RampWidth * 2];
 
  //get values from predecessors and its weighted periphery
  if (rCurr > 0){

    const unsigned int rPre = rCurr - 1;

    //zero the ramp
    for (unsigned int r = 0; r <= rPre; ++r) RampKeyValues[(x + y * Width) * RampWidth * 2 + r] = 0.0f;

    //loop through all predessors
    unsigned int numberOfPredecessesors = 0;
    for (unsigned int i = 0; i <= EK_PIXEL_MAXPREDESSORS; ++i){
      const unsigned int predecessor = Predecessors[(x + y * Width) * (EK_PIXEL_MAXPREDESSORS + 1) + i];
      if (predecessor == EK_PIXEL_NO_PREDECESSOR) break;
      const unsigned int x1 = predecessor % Width; 
      const unsigned int y1 = predecessor / Width;
      //zero temp
      for (unsigned int r = 0; r <= rPre; ++r) tempRamp[r] = 0.0f;
      //read values 
      ReadKeyValuesAndAddToTemp(x1, y1, rPre, tempRamp);
      //add pixelvalues stored in temop to ramp
      for (unsigned int r = 0; r <= rPre; ++r) RampKeyValues[(x + y * Width) * RampWidth * 2 + r] += tempRamp[r];
      ++numberOfPredecessesors;
    }
    //normize values
    if (numberOfPredecessesors > 1){
      for (unsigned int r = 0; r <= rPre; ++r) RampKeyValues[(x + y * Width) * RampWidth * 2 + r] /= numberOfPredecessesors;
    }

  }

  //get own value and add it at last position
  RampKeyValues[(x + y * Width) * RampWidth * 2 + rCurr] = KeyValues[(x + y * Width)];

  delete[] tempRamp;
}

//******************************************************************
// ReadKeyValuesAndAddToTemp
// 
//
// reads the ramp values from given position and weighted peripheriy
// NOTE: rPre is at least 0! So its unsigned 
//******************************************************************
void imgproc::GradientKeyRenderer::ReadKeyValuesAndAddToTemp(const unsigned int x, const unsigned int y, const unsigned int rPre, float * const tempRamp){
  
  float weightedSum = 0.0f;

  //center point
  if (Distances[x + y * Width] == rPre){
    for (unsigned int r = 0; r <= rPre; ++r){
      tempRamp[r] += RampKeyValues[(x + y * Width) * RampWidth * 2 + r] * 4.0f;
    }
    weightedSum += 4.0f;
  }

  //weighted periphery
  unsigned int x1, y1;

  //-----left----
  if (x > 0){
    //upper
    if (y > 0){
      x1 = x - 1;
      y1 = y - 1;
      if (Distances[x1 + y1 * Width] == rPre){
        for (unsigned int r = 0; r <= rPre; ++r){
          tempRamp[r] += RampKeyValues[(x1 + y1 * Width) * RampWidth * 2 + r];
        }
        weightedSum += 1.0f;
      }
    }
    //mid
    x1 = x - 1;
    y1 = y;
    if (Distances[x1 + y1 * Width] == rPre){
      for (unsigned int r = 0; r <= rPre; ++r){
        tempRamp[r] += RampKeyValues[(x1 + y1 * Width) * RampWidth * 2 + r] * 2.0f;
      }
      weightedSum += 2.0f;
    }
    //lower
    if (y < (Height - 1)){
      x1 = x - 1;
      y1 = y + 1;
      if (Distances[x1 + y1 * Width] == rPre){
        for (unsigned int r = 0; r <= rPre; ++r){
          tempRamp[r] += RampKeyValues[(x1 + y1 * Width) * RampWidth * 2 + r];
        }
        weightedSum += 1.0f;
      }
    }
  }
  //------mid-----
  //upper
  if (y > 0){
    x1 = x;
    y1 = y - 1;
    if (Distances[x1 + y1 * Width] == rPre){
      for (unsigned int r = 0; r <= rPre; ++r){
        tempRamp[r] += RampKeyValues[(x1 + y1 * Width) * RampWidth * 2 + r] * 2.0f;
      }
      weightedSum += 2.0f;
    }
  }
  //lower
  if (y < (Height - 1)){
    x1 = x;
    y1 = y + 1;
    if (Distances[x1 + y1 * Width] == rPre){
      for (unsigned int r = 0; r <= rPre; ++r){
        tempRamp[r] += RampKeyValues[(x1 + y1 * Width) * RampWidth * 2 + r] * 2.0f;
      }
      weightedSum += 2.0f;
    }
  }   
  //------right------
  if (x < (Width - 1)){
    //upper
    if (y > 0){
      x1 = x + 1;
      y1 = y - 1;
      if (Distances[x1 + y1 * Width] == rPre){
        for (unsigned int r = 0; r <= rPre; ++r){
          tempRamp[r] += RampKeyValues[(x1 + y1 * Width) * RampWidth * 2 + r];
        }
        weightedSum += 1.0f;
      }
    }
    //mid
    x1 = x + 1;
    y1 = y;
    if (Distances[x1 + y1 * Width] == rPre){
      for (unsigned int r = 0; r <= rPre; ++r){
        tempRamp[r] += RampKeyValues[(x1 + y1 * Width) * RampWidth * 2 + r] * 2.0f;
      }
      weightedSum += 2.0f;
    }
    //lower
    if (y < (Height - 1)){
      x1 = x + 1;
      y1 = y + 1;
      if (Distances[x1 + y1 * Width] == rPre){
        for (unsigned int r = 0; r <= rPre; ++r){
          tempRamp[r] += RampKeyValues[(x1 + y1 * Width) * RampWidth * 2 + r];
        }
        weightedSum += 1.0f;
      }
    }
  }

  //normizw
  if (weightedSum > 0.0f){
    for (unsigned int r = 0; r <= rPre; ++r){
      tempRamp[r] /= weightedSum;
    }
  }

}

//******************************
// ResetRenderBuffers
//
// resets the render buffers
//
// OUTPUT: RenderImage - zeroed
//         ProcCounter - zeroed
//******************************
void imgproc::GradientKeyRenderer::ResetRenderBuffers(){
  for (unsigned int i = 0; i < Width * Height * ColorChannels; ++i) RenderImage[i] = 0.0f;
  for (unsigned int i = 0; i < Width * Height; ++i) ForegroundValues[i] = 0.0f;
  for (unsigned int i = 0; i < Width * Height; ++i) ForegroundValuesDesat[i] = 0.0f;
  for (unsigned int i = 0; i < Width * Height; ++i) ProcCounter[i] = 0;
  for (unsigned int i = 0; i < Width * Height; ++i) RoundIndex[i] = 0;
}


//********************************************************************
// CalcForegroundValuesInForegroundRamp
// 
// analyses and renders all normal foreground ramps to the renderimage
//
// INPUT:  KeyValues - unchanged
//         BackgroundValues - unchanged
//         Distances - unchanged
//         Directions - unchanged
//         Predecessors - unchanged
//         PixelTypes - unchanged
//         RampKeyValue  - unchanged
// 
// OUTPUT: ForegroundValues 
//         ForegroundValuesDesat
//         ProcCounter
//
//********************************************************************
void imgproc::GradientKeyRenderer::CalcForegroundValuesInForegroundRamp(){

  static unsigned int counter = 0;
  //renders from inside out all those who are not processed yet
  //we render until 1 (NOTE: 0 is background) 
  //the hems should have been processed before
  for (int r = RampWidth; r > 0; --r){
    for (unsigned int y = 0; y < Height; ++y){
      for (unsigned int x = 0; x < Width; ++x){

        if (x == 594 && y == 110){
          std::cout << "STOP" << std::endl;
        }
        //in foreground ramp 
        if (Distances[x + y * Width] == r && ProcCounter[x + y * Width] == 0){

          unsigned int rToCheck = r; //normal case 

          //check special case if a lower pixel in ramp has no sucessor
          //in this case we should build a new ramp and not thread it as 
          //small detail ramp
          if ((PixelTypes[x + y * Width] & EK_PIXELTYPE_MAXEND) == 0 && Successors[(x + y * Width) * (EK_PIXEL_MAXSUCCESSORS + 1)] == 0){
          
            const unsigned int r1 = CompleteRampForPixelWithoutSucessors(x, y, r);
            if (r1 > 0){
              //we have a longer ramp now from new found successors
              rToCheck = r1 -1;
            }
          }
          
          const KeyAnalyserRampValues rampHandlingValues = AnalyseRampFromPixel(x, y, rToCheck);

          //infinity to indicate invalid
          //we are not competent to choose the right value out of rampHandlingValues
          const unsigned int roundIndex = x + y * Width + r * Width * Height;
          CalculateForegroundValuesForRampRecursively(x, y, rampHandlingValues, INVALID_FLOAT, roundIndex);
        }
      }
    }
  }
}

//*********************************************
// CompleteRampForPixelWithSucessors
//
// completes the ramp by findig new successors
// and build a longer ramp
//********************************************
unsigned int imgproc::GradientKeyRenderer::CompleteRampForPixelWithoutSucessors(const unsigned int x, const unsigned int y, const unsigned int r){
  
  const unsigned int direction = Directions[x + y * Width];
  if (direction == EK_PIXEL_NO_DIRECTION){ std::cout << "There is no direction! " << x << ", " << y << std::endl; return 0; }

  //Hint: we are looking for one with the same distance that already has a real sucessor
  unsigned int xs, ys;
  const bool foundOne = SearchBestPointingSuccessor(x, y, r, xs, ys);
  if (foundOne){
    //eigher we are on a hem the we use the one from the other side
    //or we actually a an orphanange pixel

    //indicate that we are a fake ramp in case we have "children" 
    //they can take our ramp direcly then
    Successors[(x + y * Width) * (EK_PIXEL_MAXSUCCESSORS + 1)] = EK_PIXEL_NO_SUCCESSOR_BUT_RAMP;
    const unsigned int rampLength = CompleteOrphanRamp(x, y, xs, ys, r);
    return rampLength;
  }
  else{
    //nothing found: thats ok for pixel that are inside smaller structures
    return 0;
  }
}

//***************************************************************************
// SearchBestPointingSuccessor
// 
// searches for the best successors. Means which direction points best to us. 
//
// same algorithmus as 
// KeyGeometricAnalyser::SearchBestPointingPredessorAndTakeThisDirection
//***************************************************************************
bool imgproc::GradientKeyRenderer::SearchBestPointingSuccessor(const unsigned int x, const unsigned int y, const int r, unsigned int &xs, unsigned int &ys){

  //equal distance
  int best = LONG_MIN;
  unsigned int bestX = 0;
  unsigned int bestY = 0;
  unsigned int bestDirection = EK_PIXEL_NO_DIRECTION;

  //equal distances but also an orphan
  int besto = LONG_MIN;
  unsigned int bestXo = 0;
  unsigned int bestYo = 0;
  unsigned int bestDirectiono = EK_PIXEL_NO_DIRECTION;

  //higher pixel
  int best1 = LONG_MIN;
  unsigned int bestX1 = 0;
  unsigned int bestY1 = 0;
  unsigned int bestDirection1 = EK_PIXEL_NO_DIRECTION;

  unsigned int x1, y1;

  //we point to this pixel
  const unsigned int direction = Directions[x + y * Width];

  if (x > 0){
    //upper
    if (y > 0){
      x1 = x - 1;
      y1 = y - 1;
      const unsigned int numSuccessors = Successors[(x1 + y1 * Width) * (EK_PIXEL_MAXSUCCESSORS + 1)];
      if (Distances[x1 + y1 * Width] == r && numSuccessors > 0){
        const int sp = ScalarProductOfDirections(direction, 1);
        if (numSuccessors == EK_PIXEL_NO_SUCCESSOR_BUT_RAMP){
          if (sp > best){
            besto = sp;
            bestXo = x1;
            bestYo = y1;
            bestDirectiono = direction;
          }
        }
        else{
          if (sp > best){
            best = sp;
            bestX = x1;
            bestY = y1;
            bestDirection = direction;
          }
        }
      }
      else if (Distances[x1 + y1 * Width] == (r + 1)){
        const int sp = ScalarProductOfDirections(direction, 1);
        if (sp > best1){
          best1 = sp;
          bestX1 = x1;
          bestY1 = y1;
          bestDirection1 = direction;
        }
      }
    }
    //mid
    x1 = x - 1;
    y1 = y;
    const unsigned int numSuccessors = Successors[(x1 + y1 * Width) * (EK_PIXEL_MAXSUCCESSORS + 1)];
    if (Distances[x1 + y1 * Width] == r && numSuccessors > 0){
      const int sp = ScalarProductOfDirections(direction, 15);
      if (numSuccessors == EK_PIXEL_NO_SUCCESSOR_BUT_RAMP){
        if (sp > best){
          besto = sp;
          bestXo = x1;
          bestYo = y1;
          bestDirectiono = direction;
        }
      }
      else{
        if (sp > best){
          best = sp;
          bestX = x1;
          bestY = y1;
          bestDirection = direction;
        }
      }
    }
    else if (Distances[x1 + y1 * Width] == (r + 1)){
      const int sp = ScalarProductOfDirections(direction, 15);
      if (sp > best1){
        best1 = sp;
        bestX1 = x1;
        bestY1 = y1;
        bestDirection1 = direction;
      }
    }
    //lower
    if (y < (Height - 1)){
      x1 = x - 1;
      y1 = y + 1;
      const unsigned int numSuccessors = Successors[(x1 + y1 * Width) * (EK_PIXEL_MAXSUCCESSORS + 1)];
      if (Distances[x1 + y1 * Width] == r && numSuccessors > 0){
        const int sp = ScalarProductOfDirections(direction, 13);
        if (numSuccessors == EK_PIXEL_NO_SUCCESSOR_BUT_RAMP){
          if (sp > best){
            besto = sp;
            bestXo = x1;
            bestYo = y1;
            bestDirectiono = direction;
          }
        }
        else{
          if (sp > best){
            best = sp;
            bestX = x1;
            bestY = y1;
            bestDirection = direction;
          }
        }
      }
      else if (Distances[x1 + y1 * Width] == (r + 1)){
        const int sp = ScalarProductOfDirections(direction, 13);
        if (sp > best1){
          best1 = sp;
          bestX1 = x1;
          bestY1 = y1;
          bestDirection1 = direction;
        }
      }
 
    }
  }
  //------mid-----
  //upper
  if (y > 0){
    x1 = x;
    y1 = y - 1;
    const unsigned int numSuccessors = Successors[(x1 + y1 * Width) * (EK_PIXEL_MAXSUCCESSORS + 1)];
    if (Distances[x1 + y1 * Width] == r && numSuccessors > 0){
      const int sp = ScalarProductOfDirections(direction, 3);
      if (numSuccessors == EK_PIXEL_NO_SUCCESSOR_BUT_RAMP){
        if (sp > best){
          besto = sp;
          bestXo = x1;
          bestYo = y1;
          bestDirectiono = direction;
        }
      }
      else{
        if (sp > best){
          best = sp;
          bestX = x1;
          bestY = y1;
          bestDirection = direction;
        }
      }
    }
    else if (Distances[x1 + y1 * Width] == (r + 1)){
      const int sp = ScalarProductOfDirections(direction, 3);
      if (sp > best1){
        best1 = sp;
        bestX1 = x1;
        bestY1 = y1;
        bestDirection1 = direction;
      }
    }
  }
  //lower
  if (y < (Height - 1)){
    x1 = x;
    y1 = y + 1;
    const unsigned int numSuccessors = Successors[(x1 + y1 * Width) * (EK_PIXEL_MAXSUCCESSORS + 1)];
    if (Distances[x1 + y1 * Width] == r && numSuccessors > 0){
      const int sp = ScalarProductOfDirections(direction, 11);
      if (numSuccessors == EK_PIXEL_NO_SUCCESSOR_BUT_RAMP){
        if (sp > best){
          besto = sp;
          bestXo = x1;
          bestYo = y1;
          bestDirectiono = direction;
        }
      }
      else{
        if (sp > best){
          best = sp;
          bestX = x1;
          bestY = y1;
          bestDirection = direction;
        }
      }
    }
    else if (Distances[x1 + y1 * Width] == (r + 1)){
      const int sp = ScalarProductOfDirections(direction, 11);
      if (sp > best1){
        best1 = sp;
        bestX1 = x1;
        bestY1 = y1;
        bestDirection1 = direction;
      }
    }
  }
  //------right------
  if (x < (Width - 1)){
    //upper
    if (y > 0){
      x1 = x + 1;
      y1 = y - 1;
      const unsigned int numSuccessors = Successors[(x1 + y1 * Width) * (EK_PIXEL_MAXSUCCESSORS + 1)];
      if (Distances[x1 + y1 * Width] == r && numSuccessors > 0){
        const int sp = ScalarProductOfDirections(direction, 5);
        if (numSuccessors == EK_PIXEL_NO_SUCCESSOR_BUT_RAMP){
          if (sp > best){
            besto = sp;
            bestXo = x1;
            bestYo = y1;
            bestDirectiono = direction;
          }
        }
        else{
          if (sp > best){
            best = sp;
            bestX = x1;
            bestY = y1;
            bestDirection = direction;
          }
        }
      }
      else if (Distances[x1 + y1 * Width] == (r + 1)){
        const int sp = ScalarProductOfDirections(direction, 5);
        if (sp > best1){
          best1 = sp;
          bestX1 = x1;
          bestY1 = y1;
          bestDirection1 = direction;
        }
      }
    }
    //mid
    x1 = x + 1;
    y1 = y;
    const unsigned int numSuccessors = Successors[(x1 + y1 * Width) * (EK_PIXEL_MAXSUCCESSORS + 1)];
    if (Distances[x1 + y1 * Width] == r && numSuccessors > 0){
      const int sp = ScalarProductOfDirections(direction, 7);
      if (numSuccessors == EK_PIXEL_NO_SUCCESSOR_BUT_RAMP){
        if (sp > best){
          besto = sp;
          bestXo = x1;
          bestYo = y1;
          bestDirectiono = direction;
        }
      }
      else{
        if (sp > best){
          best = sp;
          bestX = x1;
          bestY = y1;
          bestDirection = direction;
        }
      }
    }
    else if (Distances[x1 + y1 * Width] == (r + 1)){
      const int sp = ScalarProductOfDirections(direction, 7);
      if (sp > best1){
        best1 = sp;
        bestX1 = x1;
        bestY1 = y1;
        bestDirection1 = direction;
      }
    }
    //lower
    if (y < (Height - 1)){
      x1 = x + 1;
      y1 = y + 1;
      const unsigned int numSuccessors = Successors[(x1 + y1 * Width) * (EK_PIXEL_MAXSUCCESSORS + 1)];
      if (Distances[x1 + y1 * Width] == r && numSuccessors > 0){
        const int sp = ScalarProductOfDirections(direction, 9);
        if (numSuccessors == EK_PIXEL_NO_SUCCESSOR_BUT_RAMP){
          if (sp > best){
            besto = sp;
            bestXo = x1;
            bestYo = y1;
            bestDirectiono = direction;
          }
        }
        else{
          if (sp > best){
            best = sp;
            bestX = x1;
            bestY = y1;
            bestDirection = direction;
          }
        }
      }
      else if (Distances[x1 + y1 * Width] == (r + 1)){
        const int sp = ScalarProductOfDirections(direction, 9);
        if (sp > best1){
          best1 = sp;
          bestX1 = x1;
          bestY1 = y1;
          bestDirection1 = direction;
        }
      }
    }
  }

  if (best1 != LONG_MIN){
    xs = bestX1;
    ys = bestY1;
    return true;
  }
  if (best != LONG_MIN){
    xs = bestX;
    ys = bestY;
    return true;
  }
  /*if (besto != LONG_MIN){
    xs = bestXo;
    ys = bestYo;
    return true;
  }*/
  else{
    return false;
  }

}


//***************************
// CompleteOrphanRamp
//
// recursively build new ramp
//***************************
unsigned int imgproc::GradientKeyRenderer::CompleteOrphanRamp(const unsigned int x, const unsigned int y,
                                                              const unsigned int xs, const unsigned int ys,
                                                              const unsigned int r)
{
  unsigned int * const sums = new unsigned int[RampWidth * 2]; //we need more then RampWidth + 2, but not more than the double
  for (unsigned int i = 0; i < RampWidth * 2; ++i) sums[i] = 0;
  float * const ramp = &RampKeyValues[(x + y * Width) * RampWidth * 2];
  for (unsigned int i = r + 1; i < RampWidth * 2; ++i) ramp[i] = 0.0f;
  const unsigned int roundIndex = x + y * Width + r * Width * Height + 0x8000000; //we just add a number high enough to make sure it's uniqe compared to normal ramp handling 
  const unsigned int rampLength = CompleteOrphanRampRecursively(x, y, xs, ys, r, r + 1, sums, roundIndex);
  for (unsigned int i = r + 1; i < RampWidth * 2; ++i){
    if (sums[i] > 0.0f && ramp[i] != INVALID_FLOAT){
      ramp[i] /= static_cast<float>(sums[i]);
    }
    else{
      ramp[i] = INVALID_FLOAT;
    }
  }
  delete[] sums;
  return rampLength;
}

//******************************
// CompleteOrphanRampRecursively
//
// recursively build new ramp
//******************************
unsigned int imgproc::GradientKeyRenderer::CompleteOrphanRampRecursively(const unsigned int x, const unsigned int y,
                                                                         const unsigned int xs, const unsigned int ys, 
                                                                         const unsigned int ro, 
                                                                         const unsigned int pos,
                                                                         unsigned int * const sums,
                                                                         const unsigned int roundIndex)
{

  unsigned int rampLength = pos;
  RoundIndex[xs + ys * Width] = roundIndex;
  
  float * const ramp = &RampKeyValues[(x + y * Width) * RampWidth * 2];
  const unsigned int r = Distances[xs + ys * Width];

  //is this pixel also an orphan pixel?
  //if yes use its ramp, it should be completed already
  const unsigned int numSuccSucc = Successors[(xs + ys * Width) * (EK_PIXEL_MAXSUCCESSORS + 1)];
  if (numSuccSucc == EK_PIXEL_NO_SUCCESSOR_BUT_RAMP){
    //we found a orphan pixel, too
    //we just use all its values
    float * const rampS = &RampKeyValues[(xs + ys * Width) * RampWidth * 2];
    for (unsigned int i = pos, j = r;  i < RampWidth * 2; ++i, ++j){
      const float value = RampKeyValues[(xs + ys * Width) * RampWidth * 2 + j];
      if (value != INVALID_FLOAT){
        ramp[i] += value;
        ++sums[i];
        ++rampLength;
      }
      else{
        ramp[i] = INVALID_FLOAT;
        sums[i] = 0;
      }
    }
  }
  else{
    //handle current successor
    const float value = RampKeyValues[(xs + ys * Width) * RampWidth * 2 + r];
    ramp[pos] += value;
    ++sums[pos];

    //search next successors
    if (r < RampWidth){
      for (unsigned int i = 0; i < numSuccSucc; ++i){
        const unsigned int succ = Successors[(xs + ys * Width) * (EK_PIXEL_MAXSUCCESSORS + 1) + i + 1];
        const unsigned int xsnext = succ % Width;
        const unsigned int ysnext = succ / Width;
        if (RoundIndex[xsnext + ysnext * Width] != roundIndex){
          const unsigned int posNext = pos + 1;
          const unsigned int rampLengthCurr = CompleteOrphanRampRecursively(x, y, xsnext, ysnext, ro, posNext, sums, roundIndex);
          if (rampLengthCurr > rampLength) rampLength = rampLengthCurr;
        }
      }
    }
  } 

  return rampLength;
}

//*******************************************************
// AnalyseRampFromPixel
//
// build the ramp from this pixel
// analyses it and creates the ramp blending informations
//*******************************************************
imgproc::KeyAnalyserRampValues imgproc::GradientKeyRenderer::AnalyseRampFromPixel(const unsigned int x, const unsigned int y, const unsigned int r){
  const float * const ramp = &RampKeyValues[(x + y * Width) * RampWidth * 2];
  const unsigned int rampLength = r + 1; // one more for 0
  const KeyAnalyserRampValues keyRampValues = Analyser.Analyse(ramp, rampLength);
  return keyRampValues;
}


//*****************************************************
// CalculateForegroundValueForRamp
// 
// gets the foregraound values for the ramp
// they will be added and ProcCounter will be increased
//*****************************************************
void imgproc::GradientKeyRenderer::CalculateForegroundValuesForRampRecursively(const unsigned int x, 
                                                                               const unsigned int y, 
                                                                               const KeyAnalyserRampValues& rampHandlingValues, 
                                                                               const float LvToUse,
                                                                               const unsigned int roundIndex)
{
  //estimate the foreground value for this pixel
  //LvToUse will be updated when we are reaching the corresponding pixel
  //LvToUse is valid for all predessors then 
  const float LvToUseForPredessors = CalcForegroundValueOnePixelInRamp(x, y, rampHandlingValues, LvToUse);
  if (LvToUseForPredessors == INVALID_FLOAT){
    //ramp type not yet implemented or something went wrong
    std::cerr << "Invalid Ramp at " << x << ", " << y << "!" << std::endl;
    return;
  }

  for (unsigned int i = 0; i <= EK_PIXEL_MAXPREDESSORS; ++i){
    const unsigned int predecessor = Predecessors[(x + y * Width) * (EK_PIXEL_MAXPREDESSORS + 1) + i];
    if (predecessor == EK_PIXEL_NO_PREDECESSOR) break;

    const unsigned int xpre = predecessor % Width;
    const unsigned int ypre = predecessor / Width;

    //foreground and not processed in this run yet?
    if ((PixelTypes[xpre + ypre * Width] & EK_PIXELTYPE_FOREGROUND) != 0 && RoundIndex[xpre + ypre * Width] != roundIndex){
      RoundIndex[xpre + ypre * Width] = roundIndex;
      CalculateForegroundValuesForRampRecursively(xpre, ypre, rampHandlingValues, LvToUseForPredessors, roundIndex);
    }
  }
}


//*********************************************************************
// CalcForegroundValueOnePixelInRamp
//
// estimate the foreground value for this pixel
// LvToUse will be updated when we are reaching the corresponding pixel
//*********************************************************************
float imgproc::GradientKeyRenderer::CalcForegroundValueOnePixelInRamp(const unsigned int x,
                                                                      const unsigned int y,
                                                                      const KeyAnalyserRampValues& rampHandlingValues,
                                                                      const float LvToUse)
{
  const unsigned int r = Distances[x + y * Width];

  const image::t_proc Rb = BackgroundValues[(x + y * Width) * 3];
  const image::t_proc Gb = BackgroundValues[(x + y * Width) * 3 + 1];
  const image::t_proc Bb = BackgroundValues[(x + y * Width) * 3 + 2];
  const float Lb = KeyCalculator.CalcKeyValue(Rb, Gb, Bb);
  //switch ramptypes

  //--------------------------------- simple type ---------------------------------
  if (   rampHandlingValues.RampType == KEYANALYSER_RAMP_TYPE_FIRST_FULL
      || rampHandlingValues.RampType == KEYANALYSER_RAMP_TYPE_BREAK
      || rampHandlingValues.RampType == KEYANALYSER_RAMP_TYPE_TRANSMONOTON)   //at the moment all threaded as the same single slope
  {

    //this is the simplest case
    //one defined foreground egde and all behind is full foreground 
    //for desaturation the next minimum is used

    //if LvToUse is invalid, we use those from the ramp analysing valus
    float Lv = LvToUse != INVALID_FLOAT ? LvToUse : rampHandlingValues.ForegroundValue;

    //if we are on the edge use the real value
    //the value will be used by all predessors
    const unsigned int rv = rampHandlingValues.ForegroundIndex;
    if (r >= rv){
      Lv = KeyValues[x + y * Width];
    }

    //store the ForegroundValue for Keying
    Lv = ApplyCorrectionForSmallDetails(Lv, Lb, rampHandlingValues.RampLength);
    ForegroundValues[x + y * Width] += Lv;

    //for desaturation (hence backcolor removing)
    if (r < rampHandlingValues.MinAfterForegroundIndex){
      float LvSat = rampHandlingValues.MinAfterForegroundValue;
      LvSat = ApplyCorrectionForSmallDetails(LvSat, Lb, rampHandlingValues.RampLength);
      ForegroundValuesDesat[x + y * Width] += LvSat;
    }
    else{
      ForegroundValuesDesat[x + y * Width] += Lv;
    }

    ++ProcCounter[x + y * Width];

    //return the ForgrounD value, it will be used by all predessors
    return Lv;

  }
  //---------------------- douple slope inner value is higher (more transparent) --------------------
  else if (rampHandlingValues.RampType == KEYANALYSER_RAMP_TYPE_DOUBLE_INNER_HIGHER){
    //In this case we have an inner transparency.
    //Depending on its high we handle this betweeen a simple type and the other type
    //and blend the results together, so that this converge to the simple type.

    //if LvToUse is invalid, we use those from the ramp analysing valus
    float Lv1 = LvToUse != INVALID_FLOAT ? LvToUse : rampHandlingValues.ForegroundValue;

    //if we are on the edge use the real value
    //the value will be used by all predessors
    const unsigned int rv1 = rampHandlingValues.ForegroundIndex;
    if (r > rv1){
      Lv1 = KeyValues[x + y * Width];
    }

    //the second egde
    float Lv2;
    const unsigned int rv2 = rampHandlingValues.ForegroundIndexOther;
    if (r > rv2){
      //use the real value beyound rv2
      Lv2 = KeyValues[x + y * Width];
    }
    else{
      Lv2 = rampHandlingValues.ForegroundValueOther;
    }

    //linear blend from Lv1 to Lv2
    float Lv;
    if (r <= rv1){
      Lv = Lv1;
    }
    else if (r >= rv2){
      Lv = Lv2;
    }
    else{
      const float factor = static_cast<float>(r - rv1) / static_cast<float>(rv2 - rv1);
      Lv = (1.0f - factor) * Lv1 + factor * Lv2;
    }

    //blend from this value to simple slope accourding to blend
    //blendfactor == 0 -> simple slope
    //blendfactor == 1 -> pure double slope
    Lv = Lv * rampHandlingValues.BlendFactor + (1.0f - rampHandlingValues.BlendFactor) * Lv1;

    
    //for desaturation (hence backcolor removing) use the maximum
    float LvSat;
    if (r < rampHandlingValues.MinAfterForegroundIndex){
      LvSat = rampHandlingValues.MinAfterForegroundValue > Lv ? rampHandlingValues.MinAfterForegroundValue : Lv;
    }
    else{
      LvSat = KeyValues[x + y * Width];
    }

    //store the ForegroundValue for Keying
    Lv = ApplyCorrectionForSmallDetails(Lv, Lb, rampHandlingValues.RampLength);
    ForegroundValues[x + y * Width] += Lv;

    LvSat = ApplyCorrectionForSmallDetails(LvSat, Lb, rampHandlingValues.RampLength);
    ForegroundValuesDesat[x + y * Width] += LvSat;

    ++ProcCounter[x + y * Width];

    //return Lv1 just like simple type 
    return Lv1;
  }
  //---------------------- douple slope inner value is lower (more opaque) --------------------------
  else if (rampHandlingValues.RampType == KEYANALYSER_RAMP_TYPE_DOUBLE_INNER_LOWER){

    //if LvToUse is invalid, we use those from the ramp analysing valus
    float Lv1 = LvToUse != INVALID_FLOAT ? LvToUse : rampHandlingValues.ForegroundValue;

    //if we are on the edge use the real value
    //the value will be used by all predessors
    const unsigned int rv1 = rampHandlingValues.ForegroundIndex;
    if (r > rv1){
      Lv1 = KeyValues[x + y * Width];
    }

    //the second egde
    float Lv2;
    const unsigned int rv2 = rampHandlingValues.ForegroundIndexOther;
    if (r > rv2){
      //use the real value beyound rv2
      Lv2 = KeyValues[x + y * Width];
    }
    else{
      Lv2 = rampHandlingValues.ForegroundValueOther;
    }

    //blend from Lv1 to Lv2 according to blendfactor
    //blendfactor == 0 -> Lv1 only
    //blendfactor == 1 -> Lv2 only
    //blendfactor is always >0 and <1 otherway it would be a simple type!
    float Lv = (1.0f - rampHandlingValues.BlendFactor) * Lv1 + rampHandlingValues.BlendFactor * Lv2;
   
    //for desaturation (hence backcolor removing) use the maximum
    float LvSat;
    if (r < rampHandlingValues.MinAfterForegroundIndex){
      LvSat = rampHandlingValues.MinAfterForegroundValue > Lv ? rampHandlingValues.MinAfterForegroundValue : Lv;
    }
    else{
      LvSat = KeyValues[x + y * Width];
    }

    //store the ForegroundValue for Keying
    Lv = ApplyCorrectionForSmallDetails(Lv, Lb, rampHandlingValues.RampLength);
    ForegroundValues[x + y * Width] += Lv;

    LvSat = ApplyCorrectionForSmallDetails(LvSat, Lb, rampHandlingValues.RampLength);
    ForegroundValuesDesat[x + y * Width] += LvSat;

    ++ProcCounter[x + y * Width];

    //return Lv1 just like simple type 
    return Lv1;

  }
   
  else{
    return INVALID_FLOAT;
  }
}

//**********************************
// ApplyCorrectionForSmallDetails
// 
// makes smaller details transparent
//**********************************
float imgproc::GradientKeyRenderer::ApplyCorrectionForSmallDetails(const float Lv, const float Lb, const unsigned int rampLength){


  float k1;

  if (SmallDetailsTransparency == 0.0f){
    //nothing to do
    return Lv;
  }
  else if (rampLength <= SmallDetailsSize){
    k1 = SmallDetailsTransparency;
  }
  else if (rampLength > (SmallDetailsSize + SmallDetailsSizeTolerance)){
    //k1 == 0.0f therefor we need not to calculate and return it directly
    return Lv;
  }
  else{
    k1 = SmallDetailsTransparency - SmallDetailsTransparency * (rampLength - SmallDetailsSize) / SmallDetailsSizeTolerance;
  }

  const float Lv1 = (Lv - k1 * Lb) / (1.0f - k1);
  //clip to zero???
  return Lv1;
}


//***************************************************
// SetForegroundValuesInBackgroundRamp
//
// adds the foreground values for the background ramp
//
// INPUT:  ForegroundValues 
//         ForegroundValuesDesat
//         ProcCounter
//
// OUTPUT: ForegroundValues 
//         ForegroundValuesDesat
//         ProcCounter
//***************************************************
void imgproc::GradientKeyRenderer::SetForegroundValuesInBackgroundRamp(){

  //distances are negative in background ramp
  for (int r = 0; r >= -static_cast<int>(RampWidth); --r){
  //for (int r = 0; r >= -2; --r){
    for (unsigned int y = 0; y < Height; ++y){
      for (unsigned int x = 0; x < Width; ++x){
        //if (x == 1197 && y == 283){
        //  std::cout << "dulghd" << std::endl;
        //}
        const unsigned char pixelTypeInfo = PixelTypes[x + y * Width];
        if ((pixelTypeInfo & EK_PIXELTYPE_FOREGROUND) == 0 && Distances[x + y * Width] == r){
          GetForgroundValuesForBackgroundPixel(x, y, r);
        }
      }
    }
  }
}


//*************************************
// GetForgroundValuesForBackgroundPixel
//*************************************
void imgproc::GradientKeyRenderer::GetForgroundValuesForBackgroundPixel(const unsigned int x, const unsigned int y, const int r){

  if (x == 1143 && y == 285){
    std::cout << "xxxx" << std::endl;
  }

  float Lv = 0.0f;
  float LvSat = 0.0f;
  unsigned int n = 0;

  unsigned int x1, y1;

  const unsigned int rPre = r + 1; //hint: negative values for distances in background ramp

  //-----left----
  if (x > 0){
    //upper
    if (y > 0){
      x1 = x - 1;
      y1 = y - 1;
      if (Distances[x1 + y1 * Width] == rPre){
        Lv    += ForegroundValues[x1 + y1 * Width] / ProcCounter[x1 + y1 * Width];
        LvSat += ForegroundValuesDesat[x1 + y1 * Width] / ProcCounter[x1 + y1 * Width];
        ++n;
      }
    }
    //mid
    x1 = x - 1;
    y1 = y;
    if (Distances[x1 + y1 * Width] == rPre){
      Lv += ForegroundValues[x1 + y1 * Width] / ProcCounter[x1 + y1 * Width];
      LvSat += ForegroundValuesDesat[x1 + y1 * Width] / ProcCounter[x1 + y1 * Width];
      ++n;
    }
    //lower
    if (y < (Height - 1)){
      x1 = x - 1;
      y1 = y + 1;
      if (Distances[x1 + y1 * Width] == rPre){
        Lv += ForegroundValues[x1 + y1 * Width] / ProcCounter[x1 + y1 * Width];
        LvSat += ForegroundValuesDesat[x1 + y1 * Width] / ProcCounter[x1 + y1 * Width];
        ++n;
      }
    }
  }
  //------mid-----
  //upper
  if (y > 0){
    x1 = x;
    y1 = y - 1;
    if (Distances[x1 + y1 * Width] == rPre){
      Lv += ForegroundValues[x1 + y1 * Width] / ProcCounter[x1 + y1 * Width];
      LvSat += ForegroundValuesDesat[x1 + y1 * Width] / ProcCounter[x1 + y1 * Width];
      ++n;
    }
  }
  //lower
  if (y < (Height - 1)){
    x1 = x;
    y1 = y + 1;
    if (Distances[x1 + y1 * Width] == rPre){
      Lv += ForegroundValues[x1 + y1 * Width] / ProcCounter[x1 + y1 * Width];
      LvSat += ForegroundValuesDesat[x1 + y1 * Width] / ProcCounter[x1 + y1 * Width];
      ++n;
    }
  }
  //------right------
  if (x < (Width - 1)){
    //upper
    if (y > 0){
      x1 = x + 1;
      y1 = y - 1;
      if (Distances[x1 + y1 * Width] == rPre){
        Lv += ForegroundValues[x1 + y1 * Width] / ProcCounter[x1 + y1 * Width];
        LvSat += ForegroundValuesDesat[x1 + y1 * Width] / ProcCounter[x1 + y1 * Width];
        ++n;
      }
    }
    //mid
    x1 = x + 1;
    y1 = y;
    if (Distances[x1 + y1 * Width] == rPre){
      Lv += ForegroundValues[x1 + y1 * Width] / ProcCounter[x1 + y1 * Width];
      LvSat += ForegroundValuesDesat[x1 + y1 * Width] / ProcCounter[x1 + y1 * Width];
      ++n;
    }
    //lower
    if (y < (Height - 1)){
      x1 = x + 1;
      y1 = y + 1;
      if (Distances[x1 + y1 * Width] == rPre){
        Lv += ForegroundValues[x1 + y1 * Width] / ProcCounter[x1 + y1 * Width];
        LvSat += ForegroundValuesDesat[x1 + y1 * Width] / ProcCounter[x1 + y1 * Width];
        ++n;
      }
    }
  }
  if (n > 1){
    Lv /= static_cast<float>(n);
    LvSat /= static_cast<float>(n);
  }
  ForegroundValues[x + y * Width] += Lv;
  ForegroundValuesDesat[x + y * Width] += LvSat;
  ++ProcCounter[x + y * Width];
}




//********************************************
// SmoothForegroundValues
//
// blurs the foreground values intelligently (true) or simply sets Foreground correctly (false)
//
// INPUT:  ForegroundValues 
//         ForegroundValuesDesat
//         ProcCounter
//
// OUTPUT: ForegroundValues 
//         ForegroundValuesDesat
//
// TEMP:   TempBuffer
//********************************************
void imgproc::GradientKeyRenderer::SmoothForegroundValues(const bool smooth){

  //actual smoothing
  if (smooth){
    SmoothForegroundValuesEdge();
    SmoothForegroundValuesDesat();
  }
  //divide by n 
  else{
    for (unsigned int y = 0; y < Height; ++y){
      for (unsigned int x = 0; x < Width; ++x){
        const unsigned int n = ProcCounter[x + y * Width];
        if (n > 1){
          ForegroundValues[x + y * Width] /= static_cast<float>(n);
          ForegroundValuesDesat[x + y * Width] /= static_cast<float>(n);
        }
      }
    }
  }
}

//***************************
// SmoothForegroundValuesEdge
//
// smoothes foreground values
//***************************
void imgproc::GradientKeyRenderer::SmoothForegroundValuesEdge(){
  unsigned int xg, yg;
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      const unsigned char pixelTypeInfo = PixelTypes[x + y * Width];
      //in ramp

      if ((pixelTypeInfo & EK_PIXELTYPE_UNIQUE) == 0){
        const float keyvalue = KeyValues[x + y * Width];
        const unsigned int n = ProcCounter[x + y * Width];
        const float foreground = n > 0 ? ForegroundValues[x + y * Width] / static_cast<float>(n) : ForegroundValues[x + y * Width];
        const float epsilon = keyvalue > foreground ? keyvalue - foreground : foreground - keyvalue;

        if (epsilon > 0.000001f){
          int sumWeight = 0;
          float value = 0.0f;
          if (y > 0){
            if (x > 0){
              xg = x - 1;
              yg = y - 1;
              const unsigned int n = ProcCounter[xg + yg * Width];
              if (n > 0){
                const float L = ForegroundValues[xg + yg * Width] / static_cast<float>(n);
                value += L;
                sumWeight += 1;
              }
            }
            xg = x;
            yg = y - 1;
            const unsigned int n = ProcCounter[xg + yg * Width];
            if (n > 0){
              const float L = ForegroundValues[xg + yg * Width] / static_cast<float>(n);
              value += L * 2;
              sumWeight += 2;
            }
            if (x < (Width - 1)){
              xg = x + 1;
              yg = y - 1;
              const unsigned int n = ProcCounter[xg + yg * Width];
              if (n > 0){
                const float L = ForegroundValues[xg + yg * Width] / static_cast<float>(n);
                value += L;
                sumWeight += 1;
              }
            }
          }
          if (x > 0){
            xg = x - 1;
            yg = y;
            const unsigned int n = ProcCounter[xg + yg * Width];
            if (n > 0){
              const float L = ForegroundValues[xg + yg * Width] / static_cast<float>(n);
              value += L * 2;
              sumWeight += 2;
            }
          }
          xg = x;
          yg = y;
          const unsigned int n = ProcCounter[xg + yg * Width];
          if (n > 0){
            const float L = ForegroundValues[xg + yg * Width] / static_cast<float>(n);
            value += L * 4;
            sumWeight += 4;
          }
          if (x < (Width - 1)){
            xg = x + 1;
            yg = y;
            const unsigned int n = ProcCounter[xg + yg * Width];
            if (n > 0){
              const float L = ForegroundValues[xg + yg * Width] / static_cast<float>(n);
              value += L * 2;
              sumWeight += 2;
            }
          }
          if (y < (Height - 1)){
            if (x > 0){
              xg = x - 1;
              yg = y + 1;
              const unsigned int n = ProcCounter[xg + yg * Width];
              if (n > 0){
                const float L = ForegroundValues[xg + yg * Width] / static_cast<float>(n);
                value += L;
                sumWeight += 1;
              }
            }
            xg = x;
            yg = y + 1;
            const unsigned int n = ProcCounter[xg + yg * Width];
            if (n > 0){
              const float L = ForegroundValues[xg + yg * Width] / static_cast<float>(n);
              value += L * 2;
              sumWeight += 2;
            }
            if (x < (Width - 1)){
              xg = x + 1;
              yg = y + 1;
              const unsigned int n = ProcCounter[xg + yg * Width];
              if (n > 0){
                const float L = ForegroundValues[xg + yg * Width] / static_cast<float>(n);
                value += L;
                sumWeight += 1;
              }
            }
            if (sumWeight > 0){
              TempBuffer[x + y * Width] = value / static_cast<float>(sumWeight);
            }
          }
          
        }
        else{
          //set it directly for full opaque pixels
          TempBuffer[x + y * Width] = foreground;
        }
      }
      //background
      else{
        //TO DO LATER
      }
    }
  }

  //copy it back to foreground
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      const unsigned char pixelTypeInfo = PixelTypes[x + y * Width];
      //in ramp
      if ((pixelTypeInfo & EK_PIXELTYPE_UNIQUE) == 0){
        ForegroundValues[x + y * Width] = TempBuffer[x + y * Width];
      }
    }
  }   
}

//********************************************
// SmoothForegroundValuesDesat
//
// smoothes foreground values for desaturation
//********************************************
void imgproc::GradientKeyRenderer::SmoothForegroundValuesDesat(){
  unsigned int xg, yg;
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      const unsigned char pixelTypeInfo = PixelTypes[x + y * Width];
      //in ramp
      if ((pixelTypeInfo & EK_PIXELTYPE_UNIQUE) == 0){
        int sumWeight = 0;
        float value = 0.0f;
        if (y > 0){
          if (x > 0){
            xg = x - 1;
            yg = y - 1;
            const unsigned int n = ProcCounter[xg + yg * Width];
            if (n > 0){
              const float L = ForegroundValuesDesat[xg + yg * Width] / static_cast<float>(n);
              value += L;
              sumWeight += 1;
            }
          }
          xg = x;
          yg = y - 1;
          const unsigned int n = ProcCounter[xg + yg * Width];
          if (n > 0){
            const float L = ForegroundValuesDesat[xg + yg * Width] / static_cast<float>(n);
            value += L * 2;
            sumWeight += 2;
          }
          if (x < (Width - 1)){
            xg = x + 1;
            yg = y - 1;
            const unsigned int n = ProcCounter[xg + yg * Width];
            if (n > 0){
              const float L = ForegroundValuesDesat[xg + yg * Width] / static_cast<float>(n);
              value += L;
              sumWeight += 1;
            }
          }
        }
        if (x > 0){
          xg = x - 1;
          yg = y;
          const unsigned int n = ProcCounter[xg + yg * Width];
          if (n > 0){
            const float L = ForegroundValuesDesat[xg + yg * Width] / static_cast<float>(n);
            value += L * 2;
            sumWeight += 2;
          }
        }
        xg = x;
        yg = y;
        const unsigned int n = ProcCounter[xg + yg * Width];
        if (n > 0){
          const float L = ForegroundValuesDesat[xg + yg * Width] / static_cast<float>(n);
          value += L * 4;
          sumWeight += 4;
        }
        if (x < (Width - 1)){
          xg = x + 1;
          yg = y;
          const unsigned int n = ProcCounter[xg + yg * Width];
          if (n > 0){
            const float L = ForegroundValuesDesat[xg + yg * Width] / static_cast<float>(n);
            value += L * 2;
            sumWeight += 2;
          }
        }
        if (y < (Height - 1)){
          if (x > 0){
            xg = x - 1;
            yg = y + 1;
            const unsigned int n = ProcCounter[xg + yg * Width];
            if (n > 0){
              const float L = ForegroundValuesDesat[xg + yg * Width] / static_cast<float>(n);
              value += L;
              sumWeight += 1;
            }
          }
          xg = x;
          yg = y + 1;
          const unsigned int n = ProcCounter[xg + yg * Width];
          if (n > 0){
            const float L = ForegroundValuesDesat[xg + yg * Width] / static_cast<float>(n);
            value += L * 2;
            sumWeight += 2;
          }
          if (x < (Width - 1)){
            xg = x + 1;
            yg = y + 1;
            const unsigned int n = ProcCounter[xg + yg * Width];
            if (n > 0){
              const float L = ForegroundValuesDesat[xg + yg * Width] / static_cast<float>(n);
              value += L;
              sumWeight += 1;
            }
          }
          if (sumWeight > 0){
            TempBuffer[x + y * Width] = value / static_cast<float>(sumWeight);
          }
        }
        //background
        else{
          //TO DO LATER
        }
      }
    }
  }

  //copy it back to foreground
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      const unsigned char pixelTypeInfo = PixelTypes[x + y * Width];
      //in ramp
      if ((pixelTypeInfo & EK_PIXELTYPE_UNIQUE) == 0){
        ForegroundValuesDesat[x + y * Width] = TempBuffer[x + y * Width];
      }
    }
  }
}


//********************************************
// WriteResultImage
//
// write all to the result buffer
// pure foreground and background directly
// ramps with averaging of preprocessed values
//
// INPUT:  InImage
// 
// OUTPUT: OutImage
//         AlphaOut
//********************************************
void imgproc::GradientKeyRenderer::WriteResultImage(){

  const image::t_proc opaque = image::TTColorConv::ProcAlphaOpaque();
  const image::t_proc transparent = image::TTColorConv::ProcAlphaTransparent();
  const bool writeAlphaChannel = ImageOut->AlphaChannels() > 0;
  const bool writeAlphaImage = AlphaOut != NULL;

  image::t_proc r, g, b, a;

  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      const unsigned char pixelTypeInfo = PixelTypes[x + y * Width];
      //foreground
      if (pixelTypeInfo & EK_PIXELTYPE_FOREGROUND){
        //pure foreground
        if (pixelTypeInfo & EK_PIXELTYPE_UNIQUE){
          //copy the foreground values from input image directly
          ImageOut->SetRed(x, y, ImageIn->GetRed(x, y));
          ImageOut->SetGreen(x, y, ImageIn->GetGreen(x, y));
          ImageOut->SetBlue(x, y, ImageIn->GetBlue(x, y));
          //set alpha to 1.0
          if (writeAlphaChannel) ImageOut->SetAlpha(x, y, opaque);
          if (writeAlphaImage) AlphaOut->SetGray(x, y, opaque);
        }
        else{
          BlendPixel(x, y, r, g, b, a);
          ImageOut->SetRed(x, y, r);
          ImageOut->SetGreen(x, y, g);
          ImageOut->SetBlue(x, y, b);
          if (writeAlphaChannel) ImageOut->SetAlpha(x, y, a);
          if (writeAlphaImage) AlphaOut->SetGray(x, y, a);
        }
      } 
      //background
      else {
        //pure background
        if (pixelTypeInfo & EK_PIXELTYPE_UNIQUE){
          //set values to 0
          ImageOut->SetRed(x, y, 0.0f);
          ImageOut->SetGreen(x, y, 0.0f);
          ImageOut->SetBlue(x, y, 0.0f);
          //set alpha to 1.0
          if (writeAlphaChannel) ImageOut->SetAlpha(x, y, transparent);
          if (writeAlphaImage) AlphaOut->SetGray(x, y, transparent);
        }
        else{
          BlendPixel(x, y, r, g, b, a);
          ImageOut->SetRed(x, y, r);
          ImageOut->SetGreen(x, y, g);
          ImageOut->SetBlue(x, y, b);
          if (writeAlphaChannel) ImageOut->SetAlpha(x, y, a);
          if (writeAlphaImage) AlphaOut->SetGray(x, y, a);
        }
      }
    }
  }
}


//**************************************************************
// BlendPixel
//
// actual keying of one pixel
// blends pixel, removes background and does further corrections
//**************************************************************
void imgproc::GradientKeyRenderer::BlendPixel(const unsigned int x, const unsigned int y, image::t_proc &r, image::t_proc &g, image::t_proc &b, image::t_proc &a){
  
  if (x == 1682 && y == 406){
    std::cout << "dulghd" << std::endl;
  }
  const unsigned char pixelTypeInfo = PixelTypes[x + y * Width];

  //at the moment no special processing of longer ramp pixels
  //so we just copy them
  if (pixelTypeInfo & EK_PIXELTYPE_LONGERRAMP){
    //copy the foreground values from input image directly
    r = ImageIn->GetRed(x, y);
    g = ImageIn->GetGreen(x, y);
    b = ImageIn->GetBlue(x, y);
    a = image::TTColorConv::ProcAlphaOpaque();
  }
  else{

    //do the whole processing

    //get all vales
    const float Lv = ForegroundValues[x + y * Width];
    const float LvSat = ForegroundValuesDesat[x + y * Width];
    
    const image::t_proc Rb = BackgroundValues[(x + y * Width) * 3];
    const image::t_proc Gb = BackgroundValues[(x + y * Width) * 3 + 1];
    const image::t_proc Bb = BackgroundValues[(x + y * Width) * 3 + 2];

    const float Lb = KeyCalculator.CalcKeyValue(Rb, Gb, Bb);

    const image::t_proc Rin = ImageIn->GetRed(x, y);
    const image::t_proc Gin = ImageIn->GetGreen(x, y);
    const image::t_proc Bin = ImageIn->GetBlue(x, y);

    const float  Lin = KeyValues[x + y * Width]; //they are already calculated

    //calculate k simply
    float k = (Lin - Lv) / (Lb - Lv);
    if (k < 0.0f) k = 0.0f;
    if (k > 1.0f) k = 1.0f;

    //calculate k for desaturation
    float kSat = (Lin - LvSat) / (Lb - LvSat);
    if (kSat < 0.0f) kSat = 0.0f;
    if (kSat > 1.0f) kSat = 1.0f;

    //DesaturationDarkerFactor for blending both desaturation methods
    kSat = kSat * DesaturationDarkerFactor + k * (1.0f - DesaturationDarkerFactor);

    //remove backcolor
    image::t_proc R = Rin - kSat * Rb;
    if (R < 0.0f) R = 0.0f;
    image::t_proc G = Gin - kSat * Gb;
    if (G < 0.0f) G = 0.0f;
    image::t_proc B = Bin - kSat * Bb;
    if (B < 0.0f) B = 0.0f;

    //reconstruct color
    const float kreconst = kSat;
    if (kreconst > 0.0f && kreconst < 1.0f){
      R = R / (1.0f - kreconst);
      G = G / (1.0f - kreconst);
      B = B / (1.0f - kreconst);
    }

    //set result values
    r = R;
    g = G;
    b = B;
    a = 1.0f - k;

  }
}













//--------------------------------- test methods ---------------------------------

//****************************************
// SetTestOutImage
// 
// sets buffer for test between processing
//****************************************
void imgproc::GradientKeyRenderer::SetTestOutImage(image::TTImage* const outImage){
  TestImageOut = outImage;
}

//**********************************
// TestImageResult_RampKeyValues
//
// writes test stuff to the outimage
//**********************************
void imgproc::GradientKeyRenderer::TestImageResult_RampKeyValues(image::TTImage* const outImage, const unsigned int rCheck){
  outImage->SetImageZero();
 
  for (unsigned int r = 0; r < RampWidth * 2; ++r){
    for (unsigned int y = 0; y < Height; ++y){
      for (unsigned int x = 0; x < Width; ++x){
        if (Distances[x + y * Width] == r){
          const int rToRead = r >= rCheck ? rCheck : r;
          const float value = RampKeyValues[(x + y * Width) * RampWidth * 2 + rToRead];
          const unsigned char pixelTypeInfo = PixelTypes[x + y * Width];
          if (pixelTypeInfo & EK_PIXELTYPE_LONGERRAMP){
            outImage->SetRed(x, y, value * 1.0f);
            outImage->SetGreen(x, y, value * 1.0f);
            outImage->SetBlue(x, y, value * 0.0f);
          }
          else{
            outImage->SetRed(x, y, value * 1.0f);
            outImage->SetGreen(x, y, value * 1.0f);
            outImage->SetBlue(x, y, value * 1.0f);
          }
          outImage->SetAlpha(x, y, image::TTColorConv::ProcAlphaOpaque());
        }
      }
    }
  }
  
}

//**********************************
// TestImageResult_RampKeyValues
//
// writes test stuff to the outimage
//**********************************
void imgproc::GradientKeyRenderer::TestImageResult_ForegroundValues(image::TTImage* const outImage){
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      //const float value = ProcCounter[x + y * Width] > 0 ? ForegroundValues[x + y * Width] / ProcCounter[x + y * Width] : 0.0f;
      const float value = ForegroundValues[x + y * Width];
      
      outImage->SetRed(x, y, value * 1.0f);
      outImage->SetGreen(x, y, value * 1.0f);
      outImage->SetBlue(x, y, value * 1.0f);
      outImage->SetAlpha(x, y, image::TTColorConv::ProcAlphaOpaque());
    }
  }
}

//**********************************
// TestImageResult_RampKeyValues
//
// writes test stuff to the outimage
//**********************************
void imgproc::GradientKeyRenderer::TestImageResult_ForegroundValuesDesat(image::TTImage* const outImage){
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){

      if (x == 513 && y == 418){
        std::cout << "hedsgdh" << std::endl;
      }
      //const float value = ProcCounter[x + y * Width] > 0 ? ForegroundValues[x + y * Width] / ProcCounter[x + y * Width] : 0.0f;
      const float value = ForegroundValuesDesat[x + y * Width];
      outImage->SetRed(x, y, value * 1.0f);
      outImage->SetGreen(x, y, value * 1.0f);
      outImage->SetBlue(x, y, value * 1.0f);
      outImage->SetAlpha(x, y, image::TTColorConv::ProcAlphaOpaque());
    }
  }
}