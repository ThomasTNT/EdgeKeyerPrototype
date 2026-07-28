#include "BackgroundValueCollector.h"


//******************************************************************************
//*                          BackgroundValueCollector                          *
//*                                                                            *
//*                 looks for the actual background value to use               *
//*                                                                            * 
//*                                                                        *
//*                                                                            *
//* created new 10.2.2014 by TNT                                               *
//******************************************************************************

//------------------- construction and initialisation ----------------------

//*************************************************
// constructor
//
// does only init the member variables
// memory management is done by special functions
//*************************************************
imgproc::BackgroundValueCollector::BackgroundValueCollector() : RampWidth(10),
                                                                ImageIn(NULL),
                                                                PixelTypes(NULL),
                                                                Distances(NULL), 
                                                                Directions(NULL),
                                                                Predecessors(NULL),
                                                                BackgroundValues(NULL),
                                                                ProcCounter(NULL),
                                                                Width(0), 
                                                                Height(0), 
                                                                TestImageOut(NULL)
{
}
        
//*****************************
// destructor - do we need it?  
//*****************************
imgproc::BackgroundValueCollector::~BackgroundValueCollector(){}

//*************************************************************************
// SetImageBuffers
//
// sets the memories
// the setter has to make sure they are big enough. There is no check here.
//*************************************************************************
void imgproc::BackgroundValueCollector::SetImageBuffers(image::t_proc * const backgroundValues, 
                                                        unsigned int * const procCounter, 
                                                        const unsigned char * const pixelTypes,
                                                        const char * const distances,
                                                        const unsigned char * const directions,
                                                        const unsigned int * const predecessors)
{
  BackgroundValues = backgroundValues;
  ProcCounter = procCounter;
  PixelTypes = pixelTypes;
  Distances = distances;
  Directions = directions;
  Predecessors = predecessors;
}

//****************************
// SetParameters
//
// sets the process parameters
//****************************
void imgproc::BackgroundValueCollector::SetParameters(const unsigned int rampwidth,     // width of the stripe to analyse
                                                      const KeyValueCalculatorParams& keyerParams)
{
  RampWidth = rampwidth;
  KeyCalculator.SetParameters(keyerParams);
}  

//********************************
// CollectBackgroundValues
//
//
// gets the background values
//
// INPUT:  InImage - unchanged
//         Distances - unchanged
//         Directions - unchanged
//         PixelTypes - unchanged
// OUTPUT: BackgroundValues
//         
// TEMP:   ProcCounter;
//********************************
void imgproc::BackgroundValueCollector::CollectBackgroundValues(const image::TTImage* const inImage, const unsigned int w, const unsigned int h){
  ImageIn = inImage;
  Width = w;
  Height = h;

  PrefillBackgroundValueAndZeroCounter();
  CollectBackgroundFromOutsideToInside();

}

//*************************************************************
// PrefillBackgroundValueAndZeroCounter
//
// prefilles the backgoundvalus and resets the process counters
//
// INPUT:  PixelTypes - unchanged
// OUTPUT: BackgroundValues - prefilled
//         ProcCounter - set to 0
//*************************************************************
void imgproc::BackgroundValueCollector::PrefillBackgroundValueAndZeroCounter(){
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      //foreground
      if (PixelTypes[x + y * Width] & EK_PIXELTYPE_FOREGROUND){
        BackgroundValues[(x + y * Width) * 3    ] = 0.0f;
        BackgroundValues[(x + y * Width) * 3 + 1] = 0.0f;
        BackgroundValues[(x + y * Width) * 3 + 2] = 0.0f;
      }
      //background
      else{
        //assuming we got a float value ...
        BackgroundValues[(x + y * Width) * 3    ] = ImageIn->GetRed(x, y);
        BackgroundValues[(x + y * Width) * 3 + 1] = ImageIn->GetGreen(x, y);
        BackgroundValues[(x + y * Width) * 3 + 2] = ImageIn->GetBlue(x, y);
      }
      ProcCounter[x + y * Width] = 0;
    }
  }
}


//*************************************************************
// CollectBackgroundFromOutsideToInside
//
//
// actually gets the background value to use until the longer
// foreground ramp
//
// INPUT:  PixelTypes - unchanged
//         Distances - unchanged
//         Directions - unchanged
//         BackgroundValues - prefilled
//
// OUTPUT: BackgroundValues
//
// TEMP:   ProcCounter
//*************************************************************
void imgproc::BackgroundValueCollector::CollectBackgroundFromOutsideToInside(){

  //first step get background from outside to foreground
  //outer edge (r == -RampWidth) is already set, so we that at the next "row"
  for (int r = -static_cast<int>(RampWidth) + 1; r <= static_cast<int>(RampWidth * 2); ++r){
    for (unsigned int y = 0; y < Height; ++y){
      for (unsigned int x = 0; x < Width; ++x){
        if (Distances[x + y * Width] == r){
          GetGradientBackgroundColorForOnePixel(x, y, r);
        }
      }
    }
  }
}


//*************************************************************************************
// HELP: GetGradientBackgroundColorForOnePixel
//
// read background value for one pixel in the sequence from unique background to border
// by following the directions "gradient"
//*************************************************************************************
void imgproc::BackgroundValueCollector::GetGradientBackgroundColorForOnePixel(const unsigned int x, 
                                                                              const unsigned int y, 
                                                                              const int rCurr)
{
 
  const int rPre = rCurr - 1;

  const unsigned int direction = Directions[x + y * Width];

  //in background
  if (rCurr <= 0){

    //read value from predessors 
    float Rbpre, Gbpre, Bbpre;
    const unsigned int readPredecessors = ReadBackgroundColorFromPredecessors(x, y, rPre, Rbpre, Gbpre, Bbpre);

    //read own value
    float Rbc, Gbc, Bbc;
    ReadBackgroundColorAtOnePixelAndPeriphery(x, y, rCurr, Rbc, Gbc, Bbc);

    //decide which value of background we will take
    const float Lbc = KeyCalculator.CalcKeyValue(Rbc, Gbc, Bbc);
    const float Lbpre = KeyCalculator.CalcKeyValue(Rbpre, Gbpre, Bbpre);
    if (Lbc > Lbpre){
      BackgroundValues[(x + y * Width) * 3    ] = Rbc;
      BackgroundValues[(x + y * Width) * 3 + 1] = Gbc;
      BackgroundValues[(x + y * Width) * 3 + 2] = Bbc;
    }
    else{
      BackgroundValues[(x + y * Width) * 3    ] = Rbpre;
      BackgroundValues[(x + y * Width) * 3 + 1] = Gbpre;
      BackgroundValues[(x + y * Width) * 3 + 2] = Bbpre;
    }

  }
  else{

    //read value from predessors 
    float Rbpre, Gbpre, Bbpre;
    const unsigned int readPredecessors = ReadBackgroundColorFromPredecessors(x, y, rPre, Rbpre, Gbpre, Bbpre);

    BackgroundValues[(x + y * Width) * 3    ] = Rbpre;
    BackgroundValues[(x + y * Width) * 3 + 1] = Gbpre;
    BackgroundValues[(x + y * Width) * 3 + 2] = Bbpre;

  }

}

//**********************************************************
// HELP: ReadBackgroundColorFromPredecessors
//
// Reads the background color from predecessors.
// Returns number of actual real predecessors. If this is 0
// this value could not be read an you have to try an other
// strategy.
//**********************************************************
unsigned int imgproc::BackgroundValueCollector::ReadBackgroundColorFromPredecessors(const unsigned int x, 
                                                                                    const unsigned int y,
                                                                                    const int rPre,
                                                                                    float& Rbpre,
                                                                                    float& Gbpre,
                                                                                    float& Bbpre)
{           
  Rbpre = 0.0f;
  Gbpre = 0.0f;
  Bbpre = 0.0f;

  unsigned int n = 0;

  float Rtemp, Gtemp, Btemp;
  for (unsigned int i = 0; i <= EK_PIXEL_MAXPREDESSORS; ++i){

    const unsigned int predecessor = Predecessors[(x + y * Width) * (EK_PIXEL_MAXPREDESSORS + 1) + i];
    if (predecessor == EK_PIXEL_NO_PREDECESSOR) break;

    const unsigned int x1 = predecessor % Width; 
    const unsigned int y1 = predecessor / Width;

     ReadBackgroundColorAtOnePixelAndPeriphery(x1, y1, rPre, Rtemp, Gtemp, Btemp);
     Rbpre += Rtemp;
     Gbpre += Gtemp;
     Bbpre += Btemp;
     ++n;
  }
  //normize 
  if (n > 1){
    Rbpre /= n;
    Gbpre /= n;
    Bbpre /= n;
  }

  return n;
}


//**********************************************************
// HELP: ReadBackgroundColorAtOnePixelAndPeriphery
//
// reads a value by quasi gauss weighted surrounding pixels
//
//  | 1 2 1 |
//  | 2 4 2 |
//  | 1 2 1 |
//
// but only pixels which matches
//**********************************************************
void imgproc::BackgroundValueCollector::ReadBackgroundColorAtOnePixelAndPeriphery(const unsigned int x, 
                                                                                  const unsigned int y, 
                                                                                  const int r, 
                                                                                  float& R, 
                                                                                  float& G, 
                                                                                  float& B)
{
 
  //reset the value, no adding in method itself
  R = 0.0f; 
  G = 0.0f;
  B = 0.0f;

  //Note: theres no need to check if it is background. Since background pixels have negative distances. 
  unsigned int x1, y1;
  float weightSum = 0.0f;

  //---- left ----
  if (x > 0){
    //upper
    if (y > 0){
      x1 = x - 1;
      y1 = y - 1;
      if (Distances[x1 + y1 * Width] == r){
        R += BackgroundValues[(x1 + y1 * Width) * 3    ];
        G += BackgroundValues[(x1 + y1 * Width) * 3 + 1];
        B += BackgroundValues[(x1 + y1 * Width) * 3 + 2];
        weightSum += 1.0f;
      }
    }
    //mid
    x1 = x - 1;
    y1 = y;
    if (Distances[x1 + y1 * Width] == r){
      R += BackgroundValues[(x1 + y1 * Width) * 3    ] * 2.0f;
      G += BackgroundValues[(x1 + y1 * Width) * 3 + 1] * 2.0f;
      B += BackgroundValues[(x1 + y1 * Width) * 3 + 2] * 2.0f;
      weightSum += 2.0f;
    }
    //lower
    if (y < (Height - 1)){
      x1 = x - 1;
      y1 = y + 1;
      if (Distances[x1 + y1 * Width] == r){
        R += BackgroundValues[(x1 + y1 * Width) * 3    ];
        G += BackgroundValues[(x1 + y1 * Width) * 3 + 1];
        B += BackgroundValues[(x1 + y1 * Width) * 3 + 2];
        weightSum += 1.0f;
      }
    }
  }
  //------mid-----
  //upper
  if (y > 0){
    x1 = x;
    y1 = y - 1;
    if (Distances[x1 + y1 * Width] == r){
      R += BackgroundValues[(x1 + y1 * Width) * 3    ] * 2.0f;
      G += BackgroundValues[(x1 + y1 * Width) * 3 + 1] * 2.0f;
      B += BackgroundValues[(x1 + y1 * Width) * 3 + 2] * 2.0f;
      weightSum += 2.0f;
    }

  }
  //lower
  if (y < (Height - 1)){
    x1 = x;
    y1 = y + 1;
    if (Distances[x1 + y1 * Width] == r){
      R += BackgroundValues[(x1 + y1 * Width) * 3    ] * 2.0f;
      G += BackgroundValues[(x1 + y1 * Width) * 3 + 1] * 2.0f;
      B += BackgroundValues[(x1 + y1 * Width) * 3 + 2] * 2.0f;
      weightSum += 2.0f;
    }
  }   
  //------right------
  if (x < (Width - 1)){
    //upper
    if (y > 0){
      x1 = x + 1;
      y1 = y - 1;
      if (Distances[x1 + y1 * Width] == r){
        R += BackgroundValues[(x1 + y1 * Width) * 3    ];
        G += BackgroundValues[(x1 + y1 * Width) * 3 + 1];
        B += BackgroundValues[(x1 + y1 * Width) * 3 + 2];
        weightSum += 1.0f;
      }
    }
    //mid
    x1 = x + 1;
    y1 = 1;
    if (Distances[x1 + y1 * Width] == r){
      R += BackgroundValues[(x1 + y1 * Width) * 3    ] * 2.0f;
      G += BackgroundValues[(x1 + y1 * Width) * 3 + 1] * 2.0f;
      B += BackgroundValues[(x1 + y1 * Width) * 3 + 2] * 2.0f;
      weightSum += 2.0f;
    }
    //lower
    if (y < (Height - 1)){
      x1 = x + 1;
      y1 = 1 + 1;
      if (Distances[x1 + y1 * Width] == r){
        R += BackgroundValues[(x1 + y1 * Width) * 3    ];
        G += BackgroundValues[(x1 + y1 * Width) * 3 + 1];
        B += BackgroundValues[(x1 + y1 * Width) * 3 + 2];
        weightSum += 1.0f;
      }
    }
  }

  //add center, too
  if (Distances[x + y * Width] == r){
    R += BackgroundValues[(x + y * Width) * 3    ] * 4.0f;
    G += BackgroundValues[(x + y * Width) * 3 + 1] * 4.0f;
    B += BackgroundValues[(x + y * Width) * 3 + 2] * 4.0f;
    weightSum += 4.0f;
  }

  //normize
  if (weightSum > 0){
    R /= weightSum;
    G /= weightSum;
    B /= weightSum;
  }
}


//--------------------------------- test methods ---------------------------------

//****************************************
// SetTestOutImage
// 
// sets buffer for test between processing
//****************************************
void imgproc::BackgroundValueCollector::SetTestOutImage(image::TTImage* const outImage){
  TestImageOut = outImage;
}

//**********************************
// TestImageResult_Distances
//
// writes test stuff to the outimage
//**********************************
void imgproc::BackgroundValueCollector::TestImageResult_Background(image::TTImage* const outImage){
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      outImage->SetRed(x, y, BackgroundValues[(x + y * Width) * 3]);
      outImage->SetGreen(x, y, BackgroundValues[(x + y * Width) * 3 + 1]);
      outImage->SetBlue(x, y, BackgroundValues[(x + y * Width) * 3 + 2]);
      outImage->SetAlpha(x, y, image::TTColorConv::ProcAlphaOpaque());
    }
  }
}

