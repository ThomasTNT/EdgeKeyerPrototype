#include "BacklightEdgeProcessor.h"


//******************************************************************************
//*                          BacklightEdgeProcessor                            *
//*                                                                            *
//*     handles the simulated backlight (or shadow if dark) for keying         *
//*                                                                            *
//*     creates an alpha mask for further processing e.g. in After Effects     *
//*                                                                            *
//* created new 30.10.2014 by TNT                                              *
//******************************************************************************

//************
// constructor
//************
imgproc::BacklightRampBuilder::BacklightRampBuilder(){}

//***********
// destructor
//***********
imgproc::BacklightRampBuilder::~BacklightRampBuilder(){}

//****************************
// SetParameters
//
// sets the current parameters
//****************************
void imgproc::BacklightRampBuilder::SetParameters(const BacklightRampParams& params){
  Params = params;
}

//***********************************
// GetBacklightIntensity
//
// actual calculation metheod
// pos < 0 == inside, pos > 0 outside
//***********************************
float imgproc::BacklightRampBuilder::GetBacklightIntensity(const float halfWidth, const int position){
  const unsigned int absPos = position < 0 ? -position : position;
  if (absPos > halfWidth || position == 0) return 0.0f;

  //#################################################################
  //for test at the moment
  //simple linear
  return static_cast<float>(absPos) / halfWidth;
  //#################################################################

}


//------------------- construction and initialisation ----------------------

//***********************************************
// constructor
//
// does only init the member variables
// memory management is done by special functions
//***********************************************
imgproc::BacklightEdgeProcessor::BacklightEdgeProcessor() : Params(),

                                                            MaxWidth(0),
                                                            MaxHeight(0),
                                                            MaxChannels(0),
                                                            MaxRampLength(0),

                                                            Width(0),
                                                            Height(0),
                                                            ColorChannels(3),

                                                            ImageIn(NULL),
                                                            ImageOut(NULL),

                                                            Distances(NULL),
                                                            Directions(NULL),
                                                            Predecessors(NULL),
                                                            RampWidths(NULL),
                                                            Flags(NULL),
                                                            Counters(NULL),
                                                            RoundItentifier(NULL),

                                                            MaxDistance(0)
{
                                                           
}

//***************
// destructor 
//
// do we need it?  
//***************
imgproc::BacklightEdgeProcessor::~BacklightEdgeProcessor(){
}

//********************************************************
// SetMaxRampLength
//
// sets the maximum ramp length
// keep it small for fast processing and less memory usage
//********************************************************
void imgproc::BacklightEdgeProcessor::SetMaxRampLength(const unsigned int maxRampLength){
  MaxRampLength = maxRampLength;
}

//**********************************************************
// SetMaxImageDimensions
//
// sets the maximum image dimensions (for memory allocation)
// NOTE: we assuming maxChannels == 3
//       larger values causes crash
//**********************************************************
void imgproc::BacklightEdgeProcessor::SetMaxImageDimensions(const unsigned int maxWidth, const unsigned int maxHeight, const unsigned int maxChannels){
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
void imgproc::BacklightEdgeProcessor::SetParameters(const BacklightEdgeProcessorParams& params){
  Params = params;

  
}

//************************************************
// GetProcessBufferSize
//
// returns the size of the process buffer in bytes
// SetMaxImageDimensions has to be called first 
//************************************************
size_t imgproc::BacklightEdgeProcessor::GetProcessBufferSize(){

  const size_t distancesSize = MaxWidth * MaxHeight * sizeof(unsigned int);
  const size_t directionsSize = MaxWidth * MaxHeight * sizeof(unsigned char);
  const size_t predecessorsSize = MaxWidth * MaxHeight * (EK_PIXEL_MAXPREDESSORS + 1) * sizeof(unsigned int);
  const size_t rampWidthsSize = MaxWidth * MaxHeight * sizeof(unsigned int);
  const size_t flagSize = MaxWidth * MaxHeight * sizeof(unsigned char);
  const size_t countersSize = MaxWidth * MaxHeight * sizeof(unsigned int);
  const size_t roundItentifierSize = MaxWidth * MaxHeight * sizeof(unsigned int);

  return distancesSize + directionsSize + predecessorsSize + rampWidthsSize + flagSize + countersSize + roundItentifierSize;
}

//***********************************
// SetProcessBuffers
//
// sets internal buffers from outside
//***********************************
void imgproc::BacklightEdgeProcessor::SetProcessBuffers(char * const procBuffer, const size_t procBufferSize){

  const size_t distancesSize = MaxWidth * MaxHeight * sizeof(char);
  const size_t directionsSize = MaxWidth * MaxHeight * sizeof(unsigned char);
  const size_t predecessorsSize = MaxWidth * MaxHeight * (EK_PIXEL_MAXPREDESSORS + 1) * sizeof(unsigned int);
  const size_t rampWidthsSize = MaxWidth * MaxHeight * sizeof(unsigned int);
  const size_t flagSize = MaxWidth * MaxHeight * sizeof(unsigned char);
  const size_t countersSize = MaxWidth * MaxHeight * sizeof(unsigned int);
  const size_t roundItentifierSize = MaxWidth * MaxHeight * sizeof(unsigned int);

  char * startPointer = procBuffer;

  Distances = reinterpret_cast<unsigned char*>(startPointer);
  startPointer += distancesSize;

  Directions = reinterpret_cast<unsigned char*>(startPointer);
  startPointer += directionsSize;

  Predecessors = reinterpret_cast<unsigned int*>(startPointer);
  startPointer += predecessorsSize;

  RampWidths = reinterpret_cast<unsigned int*>(startPointer);
  startPointer += rampWidthsSize;

  Flags = reinterpret_cast<unsigned char*>(startPointer);
  startPointer += flagSize;

  Counters = reinterpret_cast<unsigned int*>(startPointer);
  startPointer += countersSize;

  RoundItentifier = reinterpret_cast<unsigned int*>(startPointer);
  startPointer += roundItentifierSize;

}

//*****************************************
// CalcBacklightMask
//
// main method to process image
// it returns an alpha mask
// the memory must by provided from outside
//*****************************************
void imgproc::BacklightEdgeProcessor::CalcBacklightMask(const image::TTImage* inImage, image::TTImage* outImage){

  Width = inImage->Width();
  Height = inImage->Height();
  ColorChannels = inImage->ColorChannels();

  ImageIn = inImage;
  ImageOut = outImage;

  //INPUT:  ImageIn - unchanged
  //OUTPUT: Distances - set initially 
  SetDistancesInitially();

  //INPUT:  Distances - prefilled with threshold
  //OUTPUT: Distances - with foreground distances
  CalcDistances();
  //TestImageResult_Distance(ImageOut);
  //TestImageResult_MaxPoints(ImageOut);

  //set Predessorarray to EK_PIXEL_NO_PREDECESSOR as starting point
  ResetPredecessors();

  //INPUT:  Distances
  //        Predecessors - reseted   ???
  //OUTPUT: Directions
  //        Predecessors - prefilled  ???
  CalculateDirections();
  //TestImageResult_Directions(ImageOut);

  //searched the predessors based on the direction map
  //it tries to find one be variante the direction
  SetPredecessors();

  ResetRampWidthsAndCounter();

  //INPUT:  Distances
  //        Directions
  //        Predecessors ???
  SetRampWidths();
  //TestImageResult_RampWidths(outImage);

  RenderBacklights();

}



//************************************************
// SetDistancesInitially
//
// initially sets the distance map for processing
//
// INPUT:  InImage
// OUTPUT: Distances - prefilled 
//         Flags - prefilled
// TEMPORARELY USED: none
//************************************************
void imgproc::BacklightEdgeProcessor::SetDistancesInitially(){
  
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      const image::t_proc alpha = ImageIn->AlphaChannels() > 0 ? ImageIn->GetAlpha(x, y) : ImageIn->GetGray(x, y);
      if (alpha < Params.LowerAlpha){
        Distances[x + y * Width] = EK_PIXEL_FG_BACKGROUND;
        Flags[x + y * Width] = BACKLIGHTPROC_NOFLAGS; //outside
      }
      else if (alpha > Params.HigherAlpha){
        Distances[x + y * Width] = EK_PIXEL_FG_BACKGROUND;
        Flags[x + y * Width] = BACKLIGHTPROC_FLAG_INSIDE; //inside
      }
      else{
        Distances[x + y * Width] = EK_PIXEL_NOT_PROCESSED;
        Flags[x + y * Width] = BACKLIGHTPROC_NOFLAGS; //initially
      }
    }
  }
}

//***********************************************************
// CalcDistances
//
// Calculates distances.
//
// INPUT:  Distances - prefilled with threshold
// OUTPUT: Distances - with foreground distances
//         Flags - with inside flag and neightbour flag
// TEMPORARELY USED: none
//***********************************************************
void imgproc::BacklightEdgeProcessor::CalcDistances(){
  unsigned int x1, y1;

  for (unsigned int r = 0; r < (MaxRampLength); ++r){
    for (unsigned int y = 0; y < Height; y++){
      for (unsigned int x = 0; x < Width; x++){

        //Hint: at start they have the value EK_PIXEL_BK_FOREGROUND == 0 or EK_PIXEL_NOT_PROCESSED > r
        if (Distances[x + y * Width] == r){

          if (x == 859 && y == 296){
            std::cout << "ssdghsh" << std::endl;

          }
          const bool insideFlag = (Flags[x + y * Width] & BACKLIGHTPROC_FLAG_INSIDE) == 1;

          //process direct neightbours
          //-----left----
          if (x > 0){
            //upper
            if (y > 0){
              x1 = x - 1;
              y1 = y - 1;
              if (Distances[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
                Distances[x1 + y1 * Width] = r + 1;
                if (insideFlag) Flags[x1 + y1 * Width] |= BACKLIGHTPROC_FLAG_INSIDE;
                MaxDistance = Distances[x1 + y1 * Width];
              }
              if (Distances[x1 + y1 * Width] > r) Flags[x + y * Width] |= BACKLIGHTPROC_FLAG_HASHIGHERNEIGHTBOURS;
            }
            //mid
            x1 = x - 1;
            y1 = y;
            if (Distances[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
              Distances[x1 + y1 * Width] = r + 1;
              if (insideFlag) Flags[x1 + y1 * Width] |= BACKLIGHTPROC_FLAG_INSIDE;
              MaxDistance = Distances[x1 + y1 * Width];
            }
            if (Distances[x1 + y1 * Width] > r) Flags[x + y * Width] |= BACKLIGHTPROC_FLAG_HASHIGHERNEIGHTBOURS;
            //lower
            if (y < (Height - 1)){
              x1 = x - 1;
              y1 = y + 1;
              if (Distances[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
                Distances[x1 + y1 * Width] = r + 1;
                if (insideFlag) Flags[x1 + y1 * Width] |= BACKLIGHTPROC_FLAG_INSIDE;
                MaxDistance = Distances[x1 + y1 * Width];
              }
              if (Distances[x1 + y1 * Width] > r) Flags[x + y * Width] |= BACKLIGHTPROC_FLAG_HASHIGHERNEIGHTBOURS;
            }
          }
          //------mid-----
          //upper
          if (y > 0){
            x1 = x;
            y1 = y - 1;
            if (Distances[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
              Distances[x1 + y1 * Width] = r + 1;
              if (insideFlag) Flags[x1 + y1 * Width] |= BACKLIGHTPROC_FLAG_INSIDE;
              MaxDistance = Distances[x1 + y1 * Width];
            }
            if (Distances[x1 + y1 * Width] > r) Flags[x + y * Width] |= BACKLIGHTPROC_FLAG_HASHIGHERNEIGHTBOURS;
          }
          //lower
          if (y < (Height - 1)){
            x1 = x;
            y1 = y + 1;
            if (Distances[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
              Distances[x1 + y1 * Width] = r + 1;
              if (insideFlag) Flags[x1 + y1 * Width] |= BACKLIGHTPROC_FLAG_INSIDE;
              MaxDistance = Distances[x1 + y1 * Width];
            }
            if (Distances[x1 + y1 * Width] > r) Flags[x + y * Width] |= BACKLIGHTPROC_FLAG_HASHIGHERNEIGHTBOURS;
          }
          //------right------
          if (x < (Width - 1)){
            //upper
            if (y > 0){
              x1 = x + 1;
              y1 = y - 1;
              if (Distances[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
                Distances[x1 + y1 * Width] = r + 1;
                if (insideFlag) Flags[x1 + y1 * Width] |= BACKLIGHTPROC_FLAG_INSIDE;
                MaxDistance = Distances[x1 + y1 * Width];
              }
              if (Distances[x1 + y1 * Width] > r) Flags[x + y * Width] |= BACKLIGHTPROC_FLAG_HASHIGHERNEIGHTBOURS;
            }
            //mid
            x1 = x + 1;
            y1 = y;
            if (Distances[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
              Distances[x1 + y1 * Width] = r + 1;
              if (insideFlag) Flags[x1 + y1 * Width] |= BACKLIGHTPROC_FLAG_INSIDE;
              MaxDistance = Distances[x1 + y1 * Width];
            }
            if (Distances[x1 + y1 * Width] > r) Flags[x + y * Width] |= BACKLIGHTPROC_FLAG_HASHIGHERNEIGHTBOURS;
            //lower
            if (y < (Height - 1)){
              x1 = x + 1;
              y1 = y + 1;
              if (Distances[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
                Distances[x1 + y1 * Width] = r + 1;
                if (insideFlag) Flags[x1 + y1 * Width] |= BACKLIGHTPROC_FLAG_INSIDE;
                MaxDistance = Distances[x1 + y1 * Width];
              }
              if (Distances[x1 + y1 * Width] > r) Flags[x + y * Width] |= BACKLIGHTPROC_FLAG_HASHIGHERNEIGHTBOURS;
            }
          }
        }
      }
    }
  }
}

//*****************
// ResetPredecessor
//*****************
void imgproc::BacklightEdgeProcessor::ResetPredecessors(){
  for (unsigned int i = 0; i < Width * Height; i++){
    Predecessors[i * (EK_PIXEL_MAXPREDESSORS + 1)] = EK_PIXEL_NO_PREDECESSOR;
  }
}

//***********************************************************
// CalculateDirections
//
// Calculates the directions
//
// INPUT:  Distances
//         Predecessors - reseted
// OUTPUT: Directions
//         Predecessors - prefilled
// TEMPORARELY USED: none
//***********************************************************
void imgproc::BacklightEdgeProcessor::CalculateDirections(){

  int directionX;
  int directionY;

  //get the directiobs for each ramppixel
  for (unsigned int y = 0; y < Height; y++){
    for (unsigned int x = 0; x < Width; x++){
      if (Distances[x + y * Width] != EK_PIXEL_FG_BACKGROUND){
        CalcDirectionFromBoth(x, y, directionX, directionY);
        const unsigned char directionFromBorder = GetDirectionNumber(directionX, directionY);
        Directions[x + y * Width] = directionFromBorder;
      }
    }
  }

  //there may be pixel which direction couldn't be detected
  //NOTE: there are some pixels left in local minima which directions cannot be detected this way
  //TODO: check it's ok and if not add sucessesor-logic too. At the moment we look only at the predecessors.
  for (unsigned int y = 0; y < Height; y++){
    for (unsigned int x = 0; x < Width; x++){
      if ((Distances[x + y * Width] != EK_PIXEL_FG_BACKGROUND) == 0 && Directions[x + y * Width] == EK_PIXEL_NO_DIRECTION){
        FindDirectionsOfUndefDirPixel(x, y);
      }
    }
  }
  //some background pixel in a "valley" may not have a predessor and therefore not a direction 
  //but it dont't hurt at the moment

}


//*******************************************************************
// CalcDirectionFromBoth
//
// looks int the 8 sourounding pixel for those with value in ArrayMap 
//*******************************************************************
void imgproc::BacklightEdgeProcessor::CalcDirectionFromBoth(const unsigned int x, const unsigned int y, int& directionX, int& directionY){

  const int valuePredessor = Distances[x + y * Width] - 1;
  const int valueSucessor = Distances[x + y * Width] + 1;

  directionX = 0;
  directionY = 0;
  int rn;
  if (x > 0){
    //upper
    if (y > 0){
      rn = Distances[(x - 1) + (y - 1) * Width];
      if (rn == valuePredessor){
        directionX += 7070;
        directionY += 7070;
      }
      else if (rn == valueSucessor){
        directionX -= 7070;
        directionY -= 7070;
      }
    }
    //mid
    rn = Distances[(x - 1) + y * Width];
    if (rn == valuePredessor){
      directionX += 10000;
    }
    else if (rn == valueSucessor){
      directionX -= 10000;
    }
    //lower
    if (y < (Height - 1)){
      rn = Distances[(x - 1) + (y + 1) * Width];
      if (rn == valuePredessor){
        directionX += 7070;
        directionY -= 7070;
      }
      else if (rn == valueSucessor){
        directionX -= 7070;
        directionY += 7070;
      }
    }
  }
  //------mid-----
  //upper
  if (y > 0){
    rn = Distances[x + (y - 1) * Width];
    if (rn == valuePredessor){
      directionY += 10000;
    }
    else if (rn == valueSucessor){
      directionY -= 10000;
    }
  }
  //lower
  if (y < (Height - 1)){
    rn = Distances[x + (y + 1) * Width];
    if (rn == valuePredessor){
      directionY -= 10000;
    }
    else if (rn == valueSucessor){
      directionY += 10000;
    }
  }
  //------right------
  if (x < (Width - 1)){
    //upper
    if (y > 0){
      rn = Distances[(x + 1) + (y - 1) * Width];
      if (rn == valuePredessor){
        directionX -= 7070;
        directionY += 7070;
      }
      else if (rn == valueSucessor){
        directionX += 7070;
        directionY -= 7070;
      }
    }
    //mid
    rn = Distances[(x + 1) + y * Width];
    if (rn == valuePredessor){
      directionX -= 10000;
    }
    else if (rn == valueSucessor){
      directionX += 10000;
    }
    //lower
    if (y < (Height - 1)){
      rn = Distances[(x + 1) + (y + 1) * Width];
      if (rn == valuePredessor){
        directionX -= 7070;
        directionY -= 7070;
      }
      else if (rn == valueSucessor){
        directionX += 7070;
        directionY += 7070;
      }
    }
  }
}

//*************************************************************************
// HELP: FindDirectionsOfUndefDirPixel
//
// tries to find a direction of pixel where it could be found in normal way
// so we have to try other strategies for those pixel.
// We now that there must be at least on predecessor. So we can definitely
// find a direction (from the predesssors)
//*************************************************************************
void imgproc::BacklightEdgeProcessor::FindDirectionsOfUndefDirPixel(const unsigned int x, const unsigned int y){

  const int rCurr = Distances[x + y * Width];
  const int rPre = rCurr - 1;

  //at first we calculate the average direction of sourounding pixel with distance - 1
  //we hope to get a dominating direction
  const unsigned int averageDirection = GetAverageDirectionOfSurrounding(x, y, rPre);

  unsigned int numberOfPredecessors = 0;

  if (averageDirection != EK_PIXEL_NO_DIRECTION){

    //if we have a direction we just looking for potential predessor
    //even numbers are in between, odd are directed directly to a surounding pixel 
    //if we have at least one predessor, our job is done.
    //normally we should have 2 or 3 in good case
    //if not we need an other strategy, seems we have no valid predessors in the intrinsic direction
    numberOfPredecessors = SearchPredecessorsInDirection(x, y, rPre, averageDirection);
    if (numberOfPredecessors > 0){
      Directions[x + y * Width] = averageDirection;
    }
    else{
      unsigned int dirToCheck;
      for (int i = 1; i <= 7; ++i){
        dirToCheck = IncreaseDirection(averageDirection, i);
        numberOfPredecessors = SearchPredecessorsInDirection(x, y, rPre, dirToCheck);
        if (numberOfPredecessors > 0){
          Directions[x + y * Width] = dirToCheck;
          return;
        }
        dirToCheck = IncreaseDirection(averageDirection, -i);
        numberOfPredecessors = SearchPredecessorsInDirection(x, y, rPre, dirToCheck);
        if (numberOfPredecessors > 0){
          Directions[x + y * Width] = dirToCheck;
          return;
        }
      }
    }
  }
  else{
    //even the averageDirection is 0
    //so we'll try something else
    //we take the first predessor pointing to us or the best pointing to us
    SearchBestPointingPredessorAndTakeThisDirection(x, y, rPre);
  }
}


//*************************************************************
// HELP: GetAverageDirectionOfSurrounding
//
// Gets the average direction of the surrounding neightbours.
// The idea is to find the second best directions.
// But it can be this is not the best direction. 
//*************************************************************
unsigned int imgproc::BacklightEdgeProcessor::GetAverageDirectionOfSurrounding(const unsigned int x, const unsigned int y, const int rPre){

  int directionX = 0;
  int directionY = 0;

  unsigned int x1, y1;

  if (x > 0){
    //upper
    if (y > 0){
      x1 = x - 1;
      y1 = y - 1;
      if (Distances[x1 + y1 * Width] == rPre){
        const unsigned int direction = Directions[x1 + y1 * Width];
        AverageDirectionSum(direction, directionX, directionY);
      }
    }
    //mid
    x1 = x - 1;
    y1 = y;
    if (Distances[x1 + y1 * Width] == rPre){
      const unsigned int direction = Directions[x1 + y1 * Width];
      AverageDirectionSum(direction, directionX, directionY);
    }
    //lower
    if (y < (Height - 1)){
      x1 = x - 1;
      y1 = y + 1;
      if (Distances[x1 + y1 * Width] == rPre){
        const unsigned int direction = Directions[x1 + y1 * Width];
        AverageDirectionSum(direction, directionX, directionY);
      }
    }
  }
  //------mid-----
  //upper
  if (y > 0){
    x1 = x;
    y1 = y - 1;
    if (Distances[x1 + y1 * Width] == rPre){
      const unsigned int direction = Directions[x1 + y1 * Width];
      AverageDirectionSum(direction, directionX, directionY);
    }
  }
  //lower
  if (y < (Height - 1)){
    x1 = x;
    y1 = y + 1;
    if (Distances[x1 + y1 * Width] == rPre){
      const unsigned int direction = Directions[x1 + y1 * Width];
      AverageDirectionSum(direction, directionX, directionY);
    }
  }
  //------right------
  if (x < (Width - 1)){
    //upper
    if (y > 0){
      x1 = x + 1;
      y1 = y - 1;
      if (Distances[x1 + y1 * Width] == rPre){
        const unsigned int direction = Directions[x1 + y1 * Width];
        AverageDirectionSum(direction, directionX, directionY);
      }
    }
    //mid
    x1 = x + 1;
    y1 = y;
    if (Distances[x1 + y1 * Width] == rPre){
      const unsigned int direction = Directions[x1 + y1 * Width];
      AverageDirectionSum(direction, directionX, directionY);
    }
    //lower
    if (y < (Height - 1)){
      x1 = x + 1;
      y1 = y + 1;
      if (Distances[x1 + y1 * Width] == rPre){
        const unsigned int direction = Directions[x1 + y1 * Width];
        AverageDirectionSum(direction, directionX, directionY);
      }
    }
  }

  const unsigned int averageDirection = GetDirectionNumber(directionX, directionY);
  return averageDirection;
}


//*****************************************************
// SearchPredecessorsInDirection
//
// returns the numbers of predecessors in the direction
// it should be one, two or seldom three
//*****************************************************
unsigned int imgproc::BacklightEdgeProcessor::SearchPredecessorsInDirection(const unsigned int x,
                                                                            const unsigned int y,
                                                                            const int rPre,
                                                                            const unsigned int averageDirection)
{
  unsigned int numberOfPredessors = 0;

  unsigned int x1, y1;

  //upper left
  if (averageDirection == 7 || averageDirection == 8 || averageDirection == 9){
    if (x > 0 && y > 0){
      x1 = x - 1;
      y1 = y - 1;
      if (Distances[x1 + y1 * Width] == rPre){
        Predecessors[(x + y * Width) * (EK_PIXEL_MAXPREDESSORS + 1) + numberOfPredessors] = (x1 + y1 * Width);
        ++numberOfPredessors;
      }
    }
  }
  //mid left
  if (averageDirection == 5 || averageDirection == 6 || averageDirection == 7){
    if (x > 0){
      x1 = x - 1;
      y1 = y;
      if (Distances[x1 + y1 * Width] == rPre){
        Predecessors[(x + y * Width) * (EK_PIXEL_MAXPREDESSORS + 1) + numberOfPredessors] = (x1 + y1 * Width);
        ++numberOfPredessors;
      }
    }
  }
  //lower left
  if (averageDirection == 3 || averageDirection == 4 || averageDirection == 5){
    if (x > 0 && y < (Height - 1)){
      x1 = x - 1;
      y1 = y + 1;
      if (Distances[x1 + y1 * Width] == rPre){
        Predecessors[(x + y * Width) * (EK_PIXEL_MAXPREDESSORS + 1) + numberOfPredessors] = (x1 + y1 * Width);
        ++numberOfPredessors;
      }
    }
  }
  //upper mid
  if (averageDirection == 9 || averageDirection == 10 || averageDirection == 11){
    if (y > 0){
      x1 = x;
      y1 = y - 1;
      if (Distances[x1 + y1 * Width] == rPre){
        Predecessors[(x + y * Width) * (EK_PIXEL_MAXPREDESSORS + 1) + numberOfPredessors] = (x1 + y1 * Width);
        ++numberOfPredessors;
      }
    }
  }
  //lower mid
  if (averageDirection == 1 || averageDirection == 2 || averageDirection == 3){
    if (y < (Height - 1)){
      x1 = x;
      y1 = y + 1;
      if (Distances[x1 + y1 * Width] == rPre){
        Predecessors[(x + y * Width) * (EK_PIXEL_MAXPREDESSORS + 1) + numberOfPredessors] = (x1 + y1 * Width);
        ++numberOfPredessors;
      }
    }
  }
  //upper right
  if (averageDirection == 11 || averageDirection == 12 || averageDirection == 13){
    if (x < (Width - 1) && y > 0){
      x1 = x + 1;
      y1 = y - 1;
      if (Distances[x1 + y1 * Width] == rPre){
        Predecessors[(x + y * Width) * (EK_PIXEL_MAXPREDESSORS + 1) + numberOfPredessors] = (x1 + y1 * Width);
        ++numberOfPredessors;
      }
    }
  }
  //mid right
  if (averageDirection == 13 || averageDirection == 14 || averageDirection == 15){
    if (x < (Width - 1)){
      x1 = x + 1;
      y1 = y;
      if (Distances[x1 + y1 * Width] == rPre){
        Predecessors[(x + y * Width) * (EK_PIXEL_MAXPREDESSORS + 1) + numberOfPredessors] = (x1 + y1 * Width);
        ++numberOfPredessors;
      }
    }
  }
  //lower right
  if (averageDirection == 15 || averageDirection == 16 || averageDirection == 1){
    if (x < (Width - 1) && y < (Height - 1)){
      x1 = x + 1;
      y1 = y + 1;
      if (Distances[x1 + y1 * Width] == rPre){
        Predecessors[(x + y * Width) * (EK_PIXEL_MAXPREDESSORS + 1) + numberOfPredessors] = (x1 + y1 * Width);
        ++numberOfPredessors;
      }
    }
  }

  //set stop value again
  if (numberOfPredessors > 0){
    Predecessors[(x + y * Width) * (EK_PIXEL_MAXPREDESSORS + 1) + numberOfPredessors] = EK_PIXEL_NO_PREDECESSOR;
  }
 
  return numberOfPredessors;
}


//***************************************************************************
// SearchBestPointingPredessor
// 
// searches for the best predessors. Means which direction points best to us. 
//***************************************************************************
void imgproc::BacklightEdgeProcessor::SearchBestPointingPredessorAndTakeThisDirection(const unsigned int x, const unsigned int y, const int rPre){

  int best = LONG_MIN;
  unsigned int bestX = 0;
  unsigned int bestY = 0;
  unsigned int bestDirection = EK_PIXEL_NO_DIRECTION;
  unsigned int x1, y1;

  //Hint: the direction point to this pixel. Because its our (potential) predessor. 

  if (x > 0){
    //upper
    if (y > 0){
      x1 = x - 1;
      y1 = y - 1;
      if (Distances[x1 + y1 * Width] == rPre){
        const unsigned int direction = Directions[x1 + y1 * Width];
        const int sp = ScalarProductOfDirections(direction, 9);
        if (sp > best){
          best = sp;
          bestX = x1;
          bestY = y1;
          bestDirection = direction;
        }
      }
    }
    //mid
    x1 = x - 1;
    y1 = y;
    if (Distances[x1 + y1 * Width] == rPre){
      const unsigned int direction = Directions[x1 + y1 * Width];
      const int sp = ScalarProductOfDirections(direction, 9);
      if (sp > best){
        best = sp;
        bestX = x1;
        bestY = y1;
        bestDirection = direction;
      }
    }
    //lower
    if (y < (Height - 1)){
      x1 = x - 1;
      y1 = y + 1;
      if (Distances[x1 + y1 * Width] == rPre){
        const unsigned int direction = Directions[x1 + y1 * Width];
        const int sp = ScalarProductOfDirections(direction, 9);
        if (sp > best){
          best = sp;
          bestX = x1;
          bestY = y1;
          bestDirection = direction;
        }
      }
    }
  }
  //------mid-----
  //upper
  if (y > 0){
    x1 = x;
    y1 = y - 1;
    if (Distances[x1 + y1 * Width] == rPre){
      const unsigned int direction = Directions[x1 + y1 * Width];
      const int sp = ScalarProductOfDirections(direction, 9);
      if (sp > best){
        best = sp;
        bestX = x1;
        bestY = y1;
        bestDirection = direction;
      }
    }
  }
  //lower
  if (y < (Height - 1)){
    x1 = x;
    y1 = y + 1;
    if (Distances[x1 + y1 * Width] == rPre){
      const unsigned int direction = Directions[x1 + y1 * Width];
      const int sp = ScalarProductOfDirections(direction, 9);
      if (sp > best){
        best = sp;
        bestX = x1;
        bestY = y1;
        bestDirection = direction;
      }
    }
  }
  //------right------
  if (x < (Width - 1)){
    //upper
    if (y > 0){
      x1 = x + 1;
      y1 = y - 1;
      if (Distances[x1 + y1 * Width] == rPre){
        const unsigned int direction = Directions[x1 + y1 * Width];
        const int sp = ScalarProductOfDirections(direction, 9);
        if (sp > best){
          best = sp;
          bestX = x1;
          bestY = y1;
          bestDirection = direction;
        }
      }
    }
    //mid
    x1 = x + 1;
    y1 = y;
    if (Distances[x1 + y1 * Width] == rPre){
      const unsigned int direction = Directions[x1 + y1 * Width];
      const int sp = ScalarProductOfDirections(direction, 9);
      if (sp > best){
        best = sp;
        bestX = x1;
        bestY = y1;
        bestDirection = direction;
      }
    }
    //lower
    if (y < (Height - 1)){
      x1 = x + 1;
      y1 = y + 1;
      if (Distances[x1 + y1 * Width] == rPre){
        const unsigned int direction = Directions[x1 + y1 * Width];
        const int sp = ScalarProductOfDirections(direction, 9);
        if (sp > best){
          best = sp;
          bestX = x1;
          bestY = y1;
          bestDirection = direction;
        }
      }
    }
  }

  if (best != LONG_MIN){
    Directions[x + y * Width] = bestDirection;
    Predecessors[(x + y * Width) * (EK_PIXEL_MAXPREDESSORS + 1)] = (bestX + bestY * Width);
    Predecessors[(x + y * Width) * (EK_PIXEL_MAXPREDESSORS + 1) + 1] = EK_PIXEL_NO_PREDECESSOR; //stop value
  }

}


//***********************************************************
// SetPredessors
//
// sets the predessors in the ramps, which are not set yet
//
// INPUT:  Distances
//         Directions
//         Predecessors - prefilled 
// OUTPUT: Predecessors - completed
//***********************************************************
void imgproc::BacklightEdgeProcessor::SetPredecessors(){

  //NOTE: direction show from lower r to higher r from predessor to sucessor 
  for (unsigned int y = 0; y < Height; y++){
    for (unsigned int x = 0; x < Width; x++){
      //in ramp?
      if (Distances[x + y * Width] > 0){
        //no predecessors yet? 
        if (Predecessors[(x + y * Width) * (EK_PIXEL_MAXPREDESSORS + 1)] == EK_PIXEL_NO_PREDECESSOR){

          const unsigned int direction = Directions[x + y * Width];
          const int r = Distances[x + y * Width];
          const int rPre = r - 1;

          //search in the original direction
          unsigned int numberOfPredessors = SetPredecessorsByDirectionForOnePixel(x, y, rPre, direction);
          if (numberOfPredessors == 0){
            unsigned int newDirection;
            for (int i = 1; i <= 7; ++i){
              newDirection = IncreaseDirection(direction, i);
              numberOfPredessors = SetPredecessorsByDirectionForOnePixel(x, y, rPre, newDirection);
              if (numberOfPredessors > 0){
                break;
              }
              newDirection = IncreaseDirection(direction, -i);
              numberOfPredessors = SetPredecessorsByDirectionForOnePixel(x, y, rPre, newDirection);
              if (numberOfPredessors > 0){
                break;
              }
            }
          }
        }
      }
    }
  }
}


//***********************************************
// HELP: SetPredecessorsByDirectionForOnePixel
//
// sets the predessors by direction for one pixel
//***********************************************
unsigned int imgproc::BacklightEdgeProcessor::SetPredecessorsByDirectionForOnePixel(const unsigned int x,
                                                                                    const unsigned int y,
                                                                                    const int rPre,
                                                                                    const unsigned char direction)
{
  unsigned int numberOfPredessors = 0;
  unsigned int x1, y1;

  //upper left
  if (direction == 6 || direction == 7 || direction == 8 || direction == 9 || direction == 10){
    if (x > 0 && y > 0){
      x1 = x - 1;
      y1 = y - 1;
      if (Distances[x1 + y1 * Width] == rPre){
        Predecessors[(x + y * Width) * (EK_PIXEL_MAXPREDESSORS + 1) + numberOfPredessors] = (x1 + y1 * Width);
        ++numberOfPredessors;
      }
    }
  }
  //mid left
  if (direction == 4 || direction == 5 || direction == 6 || direction == 7 || direction == 8){
    if (x > 0){
      x1 = x - 1;
      y1 = y;
      if (Distances[x1 + y1 * Width] == rPre){
        Predecessors[(x + y * Width) * (EK_PIXEL_MAXPREDESSORS + 1) + numberOfPredessors] = (x1 + y1 * Width);
        ++numberOfPredessors;
      }
    }
  }
  //lower left
  if (direction == 2 || direction == 3 || direction == 4 || direction == 5 || direction == 6){
    if (x > 0 && y < (Height - 1)){
      x1 = x - 1;
      y1 = y + 1;
      if (Distances[x1 + y1 * Width] == rPre){
        Predecessors[(x + y * Width) * (EK_PIXEL_MAXPREDESSORS + 1) + numberOfPredessors] = (x1 + y1 * Width);
        ++numberOfPredessors;
      }
    }
  }
  //upper mid
  if (direction == 8 || direction == 9 || direction == 10 || direction == 11 || direction == 12){
    if (y > 0){
      x1 = x;
      y1 = y - 1;
      if (Distances[x1 + y1 * Width] == rPre){
        Predecessors[(x + y * Width) * (EK_PIXEL_MAXPREDESSORS + 1) + numberOfPredessors] = (x1 + y1 * Width);
        ++numberOfPredessors;
      }
    }
  }
  //lower mid
  if (direction == 0 || direction == 1 || direction == 2 || direction == 3 || direction == 4){
    if (y < (Height - 1)){
      x1 = x;
      y1 = y + 1;
      if (Distances[x1 + y1 * Width] == rPre){
        Predecessors[(x + y * Width) * (EK_PIXEL_MAXPREDESSORS + 1) + numberOfPredessors] = (x1 + y1 * Width);
        ++numberOfPredessors;
      }
    }
  }
  //upper right
  if (direction == 10 || direction == 11 || direction == 12 || direction == 13 || direction == 14){
    if (x < (Width - 1) && y > 0){
      x1 = x + 1;
      y1 = y - 1;
      if (Distances[x1 + y1 * Width] == rPre){
        Predecessors[(x + y * Width) * (EK_PIXEL_MAXPREDESSORS + 1) + numberOfPredessors] = (x1 + y1 * Width);
        ++numberOfPredessors;
      }
    }
  }
  //mid right
  if (direction == 12 || direction == 13 || direction == 14 || direction == 15 || direction == 0){
    if (x < (Width - 1)){
      x1 = x + 1;
      y1 = y;
      if (Distances[x1 + y1 * Width] == rPre){
        Predecessors[(x + y * Width) * (EK_PIXEL_MAXPREDESSORS + 1) + numberOfPredessors] = (x1 + y1 * Width);
        ++numberOfPredessors;
      }
    }
  }
  //lower right
  if (direction == 14 || direction == 15 || direction == 0 || direction == 1 || direction == 2){
    if (x < (Width - 1) && y < (Height - 1)){
      x1 = x + 1;
      y1 = y + 1;
      if (Distances[x1 + y1 * Width] == rPre){
        Predecessors[(x + y * Width) * (EK_PIXEL_MAXPREDESSORS + 1) + numberOfPredessors] = (x1 + y1 * Width);
        ++numberOfPredessors;
      }
    }
  }

  //set stop value again
  if (numberOfPredessors > 0){
    Predecessors[(x + y * Width) * (EK_PIXEL_MAXPREDESSORS + 1) + numberOfPredessors] = EK_PIXEL_NO_PREDECESSOR;
  }

  if (numberOfPredessors > 8){
    std::cout << "sdöghdh" << std::endl;
  }
  return numberOfPredessors;
}


//**************************
// ResetRampWidthsAndCounter
//**************************
void imgproc::BacklightEdgeProcessor::ResetRampWidthsAndCounter(){
  for (unsigned int i = 0; i < Width * Height; i++){
    RampWidths[i] = 0;
    Counters[i] = 0;
    RoundItentifier[i] = 0;
  }
}

//***********************************************************
// SetRampWidths
//
// checks the length of te ramp the pixel belongs to
// for averaging it will be summed and count in counters
//
// INPUT:  Distances
//         Directions
//         Predecessors ???
// OUTPUT: RampWidths
//         Counters
//***********************************************************
void imgproc::BacklightEdgeProcessor::SetRampWidths(){

  //NOTE: some pixels, especially max pixels, will not be set here
  //its rampwidth is taken by its distance directly
  int xp, yp;
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      //maximum pixel?
      if ((Flags[x + y * Width] & BACKLIGHTPROC_FLAG_HASHIGHERNEIGHTBOURS) == 0){
        const unsigned int r = Distances[x + y * Width];
        //tell all pixel around which ramp size they have
        for (unsigned int j = 0; j <= r * 2; ++j){
          yp = static_cast<int>(y + j) - r;
          if (yp >= 0 && yp < static_cast<int>(Height)){
            for (unsigned int i = 0; i <= r * 2; ++i){
              xp = static_cast<int>(x + i) - r;
              if (xp >= 0 && xp < static_cast<int>(Width)){
                if (Distances[xp + yp * Width] < r){
                  RampWidths[xp + yp * Width] += r;
                  Counters[xp + yp * Width] += 1;
                }
              }
            }
          }
        }
      }
    }
  }

  //OLD
  //loop from maximal distances
  //all pixels that are processed 
  /*for (unsigned int r = MaxDistance; r > 0; --r){
    for (unsigned int y = 0; y < Height; ++y){
      //std::cout << "SetRampWidths: y " << y << std::endl;
      for (unsigned int x = 0; x < Width; ++x){
        //std::cout << "SetRampWidths: x " << x << std::endl;
        if (y == 0 && x == 272){
          //std::cout << "dighdgh" << std::endl;
        }
        const unsigned int roundId = x + y * Width + r * Width * Height;
        //unprocessed and with current distances
        //all pixels which are already processed, cannot be a new starting (==maximal) point
        if (Counters[x + y * Width] == 0 && Distances[x + y * Width] == r){
        //if ((Flags[x + y * Width] & BACKLIGHTPROC_FLAG_PROCESSED) == 0 && Distances[x + y * Width] == r){
          SetRampWidthsOnePixelRecursively(x, y, r, roundId);
          //return; //###############
        }
      }
    }
  }*/
}

//**********************************
// SetRampWidthsOnePixelRecursively
//**********************************
void imgproc::BacklightEdgeProcessor::SetRampWidthsOnePixelRecursively(const unsigned int x, const unsigned int y, const unsigned r, const unsigned int roundId){
  //std::cout << "SetRampWidthsOnePixelRecursively: " << x << ", " << y << std::endl;

  //set the values for this pixel
  RampWidths[x + y * Width] += r;
  Counters[x + y * Width] += 1;
  RoundItentifier[x + y * Width] = roundId;

  //loop recursively through predessors
  //loop through all predessors
  unsigned int numberOfPredecessesors = 0;
  for (unsigned int i = 0; i <= EK_PIXEL_MAXPREDESSORS; ++i){
    const unsigned int predecessor = Predecessors[(x + y * Width) * (EK_PIXEL_MAXPREDESSORS + 1) + i];
    if (predecessor == EK_PIXEL_NO_PREDECESSOR) break;
    const unsigned int x1 = predecessor % Width;
    const unsigned int y1 = predecessor / Width;
    //process predessesor only if it was not processed in this round already
    //(to prevent infinit loops)
    if (RoundItentifier[x1 + y1 * Width] != roundId){
      SetRampWidthsOnePixelRecursively(x1, y1, r, roundId);
    }
  }
}

//***********************************************************
// RenderBacklights
//
// renders the backlights
//
// INPUT:  Distances
//         Flags
//
// OUTPUT: ImageOut
//***********************************************************
void imgproc::BacklightEdgeProcessor::RenderBacklights(){
  BacklightRamp.SetParameters(Params.BacklightParams);

  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){

      if (x == 839 && y == 296){
        std::cout << "dödh" << std::endl;
      }

      float backlight = 0.0f;

      const unsigned int n = Counters[x + y * Width];
      if (n > 0){
        const float halfWidth = static_cast<float>(RampWidths[x + y * Width]) / static_cast<float>(n);
        const int position = (Flags[x + y * Width] & BACKLIGHTPROC_FLAG_INSIDE) == 1 ? -Distances[x + y * Width] : Distances[x + y * Width];
        backlight = BacklightRamp.GetBacklightIntensity(halfWidth, position);
      }
      else{
        const unsigned int r = Distances[x + y * Width];
        const float halfWidth = static_cast<float>(r);
        const int position = (Flags[x + y * Width] & BACKLIGHTPROC_FLAG_INSIDE) == 1 ? -static_cast<int>(r) : r;
        backlight = BacklightRamp.GetBacklightIntensity(static_cast<float>(r), position);
      }

      const unsigned int currDirection = (Flags[x + y * Width] & BACKLIGHTPROC_FLAG_INSIDE) == 0 ? Directions[x + y * Width] : InverseDirection(Directions[x + y * Width]);
      float dirFactor = ScalarProductLikeFactor(4, currDirection);
      if (dirFactor < 0) dirFactor = 0.0f;
      ImageOut->SetRed(x, y, backlight * dirFactor);
      ImageOut->SetGreen(x, y, backlight * dirFactor);
      ImageOut->SetBlue(x, y, backlight * dirFactor);
    }
  }
}



//--------------------------------- test methods ---------------------------------


//**********************************
// TestImageResult_KeyValues
// 
// writes test stuff to the outimage
//**********************************
void imgproc::BacklightEdgeProcessor::TestImageResult_Distance(image::TTImage* const outImage){
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      const unsigned int distance = Distances[x + y * Width];
      if (Distances[x + y * Width] == EK_PIXEL_NOT_PROCESSED){
        outImage->SetRed(x, y, 0.1f);
        outImage->SetGreen(x, y, 0.1f);
        outImage->SetBlue(x, y, 0.1f);
      }
      else if ((Flags[x + y * Width] & BACKLIGHTPROC_FLAG_INSIDE) == 0){
        outImage->SetRed(x, y, 0.1f * Distances[x + y * Width]);
        outImage->SetGreen(x, y, 0.05f * Distances[x + y * Width]);
        outImage->SetBlue(x, y, image::TTColorConv::ProcFromU8(Distances[x + y * Width]));
      }
      else{
        outImage->SetRed(x, y, image::TTColorConv::ProcFromU8(Distances[x + y * Width]));
        outImage->SetGreen(x, y, 0.08f * Distances[x + y * Width]);
        outImage->SetBlue(x, y, 0.1f * Distances[x + y * Width]);
      }
    }
  }
}

//**********************************
// TestImageResult_MaxPoints
// 
// writes test stuff to the outimage
//**********************************
void imgproc::BacklightEdgeProcessor::TestImageResult_MaxPoints(image::TTImage* const outImage){
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      if (Distances[x + y * Width] > 0 && (Flags[x + y * Width] & BACKLIGHTPROC_FLAG_HASHIGHERNEIGHTBOURS) == 0){
        outImage->SetRed(x, y, 1.0f);
        outImage->SetGreen(x, y, 1.0f);
        outImage->SetBlue(x, y, 0.0f);
      }
      else {
        outImage->SetRed(x, y, 0.0f);
        outImage->SetGreen(x, y, 0.0f);
        outImage->SetBlue(x, y, 0.0f);
      }

      /*if (x == 859 && y == 296){
        outImage->SetRed(x, y, 1.0f);
        outImage->SetGreen(x, y, 0.0f);
        outImage->SetBlue(x, y, 0.0f);
      }*/
    }
  }
}

//**********************************
// TestImageResult_Directions
// 
// writes test stuff to the outimage
//**********************************
void imgproc::BacklightEdgeProcessor::TestImageResult_Directions(image::TTImage* const outImage){
  unsigned char R, G, B;
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      switch (Directions[x + y * Width]){
      case  0: R = 0;   G = 64;  B = 255; break; //225°
      case  1: R = 34;  G = 0;   B = 255; break; //248°
      case  2: R = 128; G = 0;   B = 255; break; //270°
      case  3: R = 221; G = 0;   B = 255; break; //292°
      case  4: R = 255; G = 0;   B = 191; break; //315°
      case  5: R = 255; G = 0;   B = 136; break; //328°
      case  6: R = 255; G = 0;   B = 0;   break; //0°
      case  7: R = 255; G = 98;  B = 0;   break; //22°
      case  8: R = 255; G = 191; B = 0;   break; //45°
      case  9: R = 221; G = 255; B = 0;   break; //68°
      case 10: R = 128; G = 255; B = 0;   break; //90°
      case 11: R = 34;  G = 255; B = 0;   break; //112°
      case 12: R = 0;   G = 255; B = 64;  break; //135°
      case 13: R = 0;   G = 255; B = 161; break; //158°
      case 14: R = 0;   G = 255; B = 255; break; //180°
      case 15: R = 0;   G = 161; B = 255; break; //202°
      default: R = 0;   G = 0;   B = 0;   //unknown
      }
      outImage->SetRed(x, y, image::TTColorConv::ProcFromU8(R));
      outImage->SetGreen(x, y, image::TTColorConv::ProcFromU8(G));
      outImage->SetBlue(x, y, image::TTColorConv::ProcFromU8(B));
    }
  }
}

//**********************************
// TestImageResult_RampWidths
// 
// writes test stuff to the outimage
//**********************************
void imgproc::BacklightEdgeProcessor::TestImageResult_RampWidths(image::TTImage* const outImage){
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      const unsigned int distance = Distances[x + y * Width];
      const unsigned int r = RampWidths[x + y * Width];
      const unsigned int c = Counters[x + y * Width];
      float v = c > 0 ? static_cast<float>(r) / static_cast<float>(c) : 0.0f;
      if (v > 0){
        //std::cout << "dughdlgh" << std::endl;
      }
      v /= MaxDistance;
      if ((Flags[x + y * Width] & BACKLIGHTPROC_FLAG_INSIDE) == 0){
        outImage->SetRed(x, y, 1.0f * v);
        outImage->SetGreen(x, y, 0.5f * v);
        outImage->SetBlue(x, y, 0.1f * v);
      }
      else{
        outImage->SetRed(x, y, 0.0f * v);
        outImage->SetGreen(x, y, 0.8f * v);
        outImage->SetBlue(x, y, 1.0f * v);
      }
    }
  }
}