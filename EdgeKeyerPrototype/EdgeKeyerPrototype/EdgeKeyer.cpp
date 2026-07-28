#include "EdgeKeyer.h"

  
//------------------- construction and initialisation ----------------------

//***********************************************
// constructor
//
// does only init the member variables
// memory management is done by special functions
//***********************************************
imgproc::EdgeKeyer::EdgeKeyer()
{
}

//***************
// destructor 
//
// do we need it?  
//***************
imgproc::EdgeKeyer::~EdgeKeyer(){
}

//********************************************************
// SetMaxRampLength
//
// sets the maximum ramp length
// keep it small for fast processing and less memory usage
//********************************************************
void imgproc::EdgeKeyer::SetMaxRampLength(const unsigned int maxRampLength){
  MaxRampLength = maxRampLength;
}

//**********************************************************
// SetMaxImageDimensions
//
// sets the maximum image dimensions (for memory allocation)
// NOTE: we assuming maxChannels == 3
//       larger values causes crash
//**********************************************************
void imgproc::EdgeKeyer::SetMaxImageDimensions(const unsigned int maxWidth, const unsigned int maxHeight, const unsigned int maxChannels){
  MaxWidth = maxWidth;
  MaxHeight = maxHeight;
  MaxChannels = maxChannels;
}



//**********************************************************************************************************
// SetParameters
// 
// sets the config values
// IMPORTANT: after setting the parameters it may me necessary to reallocate the used memory
//            After setting parameter call GetProcessBufferSize() and reallocate memory if size has changed.
//            Call in any case SetProcessBuffers() again to trigger memory reorganisation if the behaviour
//            Of underlaying process classes have changed!
//**********************************************************************************************************
void imgproc::EdgeKeyer::SetParameters(const EdgeKeyerParams& params){
  Params = params;

  //set params in process classes, too.
  Preparator.SetParameters(Params.AutoThresholdDivider, Params.Threshold, Params.AutoThresholdadjust, Params.MedianFilterSize, Params.SimpleThreshold, Params.KeyerParams);
  Analyser.SetParameters(Params.Rampwidth);
  BackgroundCollector.SetParameters(Params.Rampwidth, Params.KeyerParams);
  GradientRenderer.SetParameters(Params.Rampwidth, 
                                 Params.KeyerParams, 
                                 Params.Sharpness, 
                                 Params.InnerTransparancyThreshold, 
                                 Params.ForegroundBydefinition,
                                 Params.DesaturationDarkerFactor,
                                 Params.SmallDetailsSize,
                                 Params.SmallDetailsSizeTolerance,
                                 Params.SmallDetailsTransparency);
}

//************************************************
// GetProcessBufferSize
//
// returns the size of the process buffer in bytes
// SetMaxImageDimensions has to be called first 
//************************************************
size_t imgproc::EdgeKeyer::GetProcessBufferSize(){

  //ask process classes for requirements memory requirements
  const size_t keyValuesBufferSize = MaxWidth * MaxHeight * sizeof(float);
  const size_t distancesSize = MaxWidth * MaxHeight * sizeof(unsigned int);
  const size_t pixelTypesSize = MaxWidth * MaxHeight * sizeof(unsigned char);
  const size_t directionsSize = MaxWidth * MaxHeight * sizeof(unsigned char);
  const size_t predecessorsSize = MaxWidth * MaxHeight * (EK_PIXEL_MAXPREDESSORS + 1) * sizeof(unsigned int);
  const size_t successorsSize = MaxWidth * MaxHeight * (EK_PIXEL_MAXSUCCESSORS + 1) * sizeof(unsigned int);
  const size_t backgroundSize = MaxWidth * MaxHeight * MaxChannels * sizeof(float);
  const size_t foregroundValuesSize = MaxWidth * MaxHeight * sizeof(float);
  const size_t foregroundValuesDesatSize = MaxWidth * MaxHeight * sizeof(float);
  const size_t renderImageSize = MaxWidth * MaxHeight * MaxChannels * sizeof(image::t_proc);
  const size_t borderdirectionsSize = MaxWidth * MaxHeight * 2 * sizeof(unsigned int);
  const size_t rampKeyValuesSize = MaxWidth * MaxHeight * Params.Rampwidth * 2 * sizeof(float);

  const size_t tempFloatBufferSize = MaxWidth * MaxHeight * MaxChannels * sizeof(float);
  const size_t tempIntBufferSize = MaxWidth * MaxHeight * sizeof(unsigned int);
  const size_t tempIntBuffer2Size = MaxWidth * MaxHeight * sizeof(unsigned int);
  
  return   keyValuesBufferSize + distancesSize + pixelTypesSize + directionsSize + predecessorsSize + successorsSize
         + backgroundSize + foregroundValuesSize + foregroundValuesDesatSize + renderImageSize + borderdirectionsSize
         + rampKeyValuesSize + tempFloatBufferSize + tempIntBufferSize + tempIntBuffer2Size;
}

//***********************************
// SetProcessBuffers
//
// sets internal buffers from outside
//***********************************
void imgproc::EdgeKeyer::SetProcessBuffers(char * const procBuffer, const size_t procBufferSize){

  const size_t keyValuesBufferSize = MaxWidth * MaxHeight * sizeof(float);
  const size_t distancesSize = MaxWidth * MaxHeight * sizeof(char);
  const size_t pixelTypesSize = MaxWidth * MaxHeight * sizeof(unsigned char);
  const size_t directionsSize = MaxWidth * MaxHeight * sizeof(unsigned char);
  const size_t predecessorsSize = MaxWidth * MaxHeight * (EK_PIXEL_MAXPREDESSORS + 1) * sizeof(unsigned int);
  const size_t successorsSize = MaxWidth * MaxHeight * (EK_PIXEL_MAXSUCCESSORS + 1) * sizeof(unsigned int);
  const size_t foregroundValuesSize = MaxWidth * MaxHeight * sizeof(float);
  const size_t foregroundValuesDesatSize = MaxWidth * MaxHeight * sizeof(float);
  const size_t renderImageSize = MaxWidth * MaxHeight * MaxChannels * sizeof(image::t_proc);
  const size_t backgroundSize = MaxWidth * MaxHeight * MaxChannels * sizeof(image::t_proc);
  const size_t borderdirectionsSize = MaxWidth * MaxHeight * 2 * sizeof(unsigned int);
  const size_t rampKeyValuesSize = MaxWidth * MaxHeight * Params.Rampwidth * 2 * sizeof(float);

  const size_t tempFloatBufferSize = MaxWidth * MaxHeight * MaxChannels * sizeof(float);
  const size_t tempIntBufferSize = MaxWidth * MaxHeight * sizeof(unsigned int);
  const size_t tempIntBuffer2Size = MaxWidth * MaxHeight * sizeof(unsigned int);

  char * startPointer = procBuffer;
  KeyValues = reinterpret_cast<float*>(startPointer);
  startPointer += keyValuesBufferSize;

  Distances = reinterpret_cast<char*>(startPointer);
  startPointer += distancesSize;

  PixelTypes = reinterpret_cast<unsigned char*>(startPointer);
  startPointer += pixelTypesSize;

  Directions = reinterpret_cast<unsigned char*>(startPointer);
  startPointer += directionsSize;

  Predecessors = reinterpret_cast<unsigned int*>(startPointer);
  startPointer += predecessorsSize;
  
  Successors = reinterpret_cast<unsigned int*>(startPointer);
  startPointer += successorsSize;

  BorderDirections = reinterpret_cast<unsigned int*>(startPointer);
  startPointer += borderdirectionsSize;

  BackgroundValues = reinterpret_cast<image::t_proc*>(startPointer);
  startPointer += backgroundSize;

  ForegroundValues = reinterpret_cast<float*>(startPointer);
  startPointer += foregroundValuesDesatSize;
  
  RenderImage = reinterpret_cast<float*>(startPointer);
  startPointer += renderImageSize;

  ForegroundValuesDesat = reinterpret_cast<float*>(startPointer);
  startPointer += foregroundValuesSize;

  RampKeyValues = reinterpret_cast<float*>(startPointer);
  startPointer += rampKeyValuesSize;

  FloatTempBuffer = reinterpret_cast<float*>(startPointer);
  startPointer += tempFloatBufferSize;

  IntTempBuffer = reinterpret_cast<unsigned int*>(startPointer);
  startPointer += tempIntBufferSize;

  IntTempBuffer2 = reinterpret_cast<unsigned int*>(startPointer);
  startPointer += tempIntBuffer2Size;

  Preparator.SetImageBuffers(KeyValues, 
                             Distances, 
                             IntTempBuffer);

  Analyser.SetImageBuffers(Distances, 
                           PixelTypes, 
                           Directions, 
                           Predecessors, 
                           Successors,
                           BorderDirections, 
                           IntTempBuffer);  //tempDistances

  BackgroundCollector.SetImageBuffers(BackgroundValues, 
                                      IntTempBuffer, //procCounter
                                      PixelTypes, 
                                      Distances, 
                                      Directions,
                                      Predecessors);

  GradientRenderer.SetImageBuffers(KeyValues, 
                                   BackgroundValues, 
                                   ForegroundValues,
                                   ForegroundValuesDesat,
                                   FloatTempBuffer, //Temp
                                   RenderImage, //RenderImage
                                   IntTempBuffer,   //procCounter
                                   IntTempBuffer2,  //roundIndex
                                   PixelTypes, 
                                   Distances, 
                                   Directions, 
                                   Predecessors,
                                   Successors,
                                   BorderDirections,
                                   RampKeyValues);
}

//*********************************************
// KeyImage
// 
// main method to process image
// it returns corrected image and an alpha mask
// the memory must by provided from outside
//*********************************************
void imgproc::EdgeKeyer::KeyImage(const image::TTImage* inImage,
                                  image::TTImage* outImage,
                                  image::TTImage* alphaImage,  //seperately, if outImage has alpha channel, then its the same there
                                  const EdgeKeyResult keyresult)
{
  std::cout << "imgproc::EdgeKeyer::KeyImage start" << std::endl;

  Width = inImage->Width();
  Height = inImage->Height();
  ColorChannels = inImage->ColorChannels();

  ImageIn = inImage;
  ImageOut = outImage;
  AlphaImage = alphaImage;

  Analyser.SetTestOutImage(ImageOut);              //for internal test out
  BackgroundCollector.SetTestOutImage(ImageOut);   //for internal test out

  //---------------------- 1st ---------------------------
  //search threshold value and apply threshold
  //INPUT:  KeyValues - unchanged
  //OUTPUT: Distances - set initially 
  Preparator.SetTestOutImage(ImageOut); //for test

  if (keyresult == KEYRESULT_DISTANCES){
    //Preparator.SetWriteTestHistogramm(true);
  }

  Preparator.ProcessImageForKeying(ImageIn);

  if (keyresult == KEYRESULT_KEYVALUE){
    Preparator.TestImageResult_KeyValues(ImageOut);
  }
  if (keyresult == KEYRESULT_THRESHOLD){
    Preparator.TestImageResult_Distance(ImageOut);
  }
  std::cout << "image preparation ready" << std::endl;

  //---------------------- 2nd ---------------------------
  //Here the geometric analysis is done. 
  //We now know the alignment of pixel, their neighbours, the ramppositions etc.
  // INPUT:  Distances with applied threshold
  // OUTPUT: Distances completed
  //         PixelTypes 
  //         Directions
  //         BorderDirections
  if (   keyresult == KEYRESULT_KEYED_IMAGE
      || keyresult == KEYRESULT_DISTANCES
      || keyresult == KEYRESULT_DIRECTIONS
      || keyresult == KEYRESULT_BACKGROUNDVALUES
      || keyresult == KEYRESULT_FOREGROUNDVALUES
      || keyresult == KEYRESULT_FOREGROUNDVALUESDESAT)
  {

    Analyser.AnalyseGeometry(Width, Height);

    if (keyresult == KEYRESULT_DISTANCES){
      Analyser.TestImageResult_Distances(ImageOut);
    }
    else if (keyresult == KEYRESULT_DIRECTIONS){
      Analyser.TestImageResult_Directions(ImageOut);
    }
      //Analyser.TestImageResult_PixelTypes(ImageOut);
      //Analyser.TestImageResult_Predessors(ImageOut);
      //Analyser.TestImageResult_Successors(ImageOut);
    std::cout << "geometric analysing ready" << std::endl;
  }

  if (   keyresult == KEYRESULT_KEYED_IMAGE
      || keyresult == KEYRESULT_BACKGROUNDVALUES
      || keyresult == KEYRESULT_FOREGROUNDVALUES
      || keyresult == KEYRESULT_FOREGROUNDVALUESDESAT)
  {

    BackgroundCollector.CollectBackgroundValues(ImageIn, Width, Height);

    if (keyresult == KEYRESULT_BACKGROUNDVALUES){
      BackgroundCollector.TestImageResult_Background(ImageOut);
    }
    std::cout << "Background collection ready" << std::endl;
  }
  if (   keyresult == KEYRESULT_KEYED_IMAGE
      || keyresult == KEYRESULT_FOREGROUNDVALUES
      || keyresult == KEYRESULT_FOREGROUNDVALUESDESAT)
  {

    GradientRenderer.KeyImage(ImageIn, ImageOut, AlphaImage, Width, Height, ColorChannels);

    if (keyresult == KEYRESULT_FOREGROUNDVALUES){
      GradientRenderer.TestImageResult_ForegroundValues(ImageOut);
    }
    else if (keyresult == KEYRESULT_FOREGROUNDVALUESDESAT){
      GradientRenderer.TestImageResult_ForegroundValuesDesat(ImageOut);
    }
    //GradientRenderer.TestImageResult_RampKeyValues(ImageOut, 5);

    std::cout << "ramp rendering ready" << std::endl;
  }
  std::cout << "imgproc::EdgeKeyer::KeyImage ready" << std::endl;
}
