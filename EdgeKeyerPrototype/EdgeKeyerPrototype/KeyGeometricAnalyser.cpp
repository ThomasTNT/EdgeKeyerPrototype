#include "KeyGeometricAnalyser.h"

//******************************************************************************
//*                           KeyGeometricAnalyser                             *
//*                                                                            *
//* Does all geometric analysation as preparation for value reading.           *
//* It does not read any pixel value itself.                                   *
//* It works only on the thresholded image.                                    *                     
//*                                                                            *
//*                                                                            *
//* created new 23.1.2014 by TNT                                               *
//******************************************************************************

//------------------- construction and initialisation ----------------------

//*************************************************
// constructor
//
// does only init the member variables
// memory management is done by special functions
//*************************************************
imgproc::KeyGeometricAnalyser::KeyGeometricAnalyser() : Distances(NULL), 
                                                        PixelTypes(NULL),
                                                        Directions(NULL),
                                                        Predecessors(NULL),
                                                        BorderDirections(NULL),
                                                        TempDistances(NULL),
                                                        Rampwidth(10),
                                                        Width(0), 
                                                        Height(0), 
                                                        TestImageOut(NULL)
{
}
                  
//*****************************
// destructor - do we need it?  
//*****************************
imgproc::KeyGeometricAnalyser::~KeyGeometricAnalyser(){}


//*************************************************************************
// SetImageBuffers
//
// sets the memories
// the setter has to make sure they are big enough. There is no check here.
//*************************************************************************
void imgproc::KeyGeometricAnalyser::SetImageBuffers(char * const distances,
                                                    unsigned char * const pixelTypes,
                                                    unsigned char * const directions,
                                                    unsigned int * const predecessors,
                                                    unsigned int * const successors,
                                                    unsigned int * const borderDirections,
                                                    unsigned int * const tempDistances)
{
   Distances = distances;
   PixelTypes = pixelTypes;
   Directions = directions;
   Predecessors = predecessors;
   Successors = successors;
   BorderDirections = borderDirections;
   TempDistances = tempDistances;
}

//****************************
// SetParameters
//
// sets the process parameters
//****************************
void imgproc::KeyGeometricAnalyser::SetParameters(const unsigned int rampwidth     // width of the stripe to analyse
                                                  )
{
  Rampwidth = rampwidth;
}  
 
//*****************************************************************************
// AnalyseGeometry
//
// analyses the geometrie of the blending ramps
//
// INPUT:  Distances with applied threshold
// OUTPUT: Distances completed
//         PixelTypes 
//         Directions
//         BorderDirections
// 
//*****************************************************************************
void imgproc::KeyGeometricAnalyser::AnalyseGeometry(const unsigned int w, const unsigned int h){
  
  Width = w;
  Height = h;

  //the prefilled distances will be copied because the distance algorithm changes the input buffer
  //but we need to check foreground and background independently with the original threshold data
  //CalcBackgroundDistances works on the temp buffer. 
  CopyThresholdDistancesInversToTemp();
  
  //calculate the background distances from the threshold border
  //Note: 0 background is 1 foreground
  CalcBackgroundDistances();
  //TestImageResult_DistancesBackInTemp(); //####

  //calculate the foreground distances from the threshold border
  CalcForeGroundDistances();
  //TestImageResult_DistancesForeground(); //####

  //combines the distances on both side together to one map
  CombineDistanceMapsAndPrefillPixelTypes();

  //set Predessorarray to EK_PIXEL_NO_PREDECESSOR as starting point
  //also sucessors
  ResetPredecessors();

  //calculated the "gradient", the direction of each pixel where it goes to the boarder
  CalculateDirections();

  //searched the predessors based on the direction map
  //it tries to find one be variante the direction
  SetPredecessors();

  //estimates if a pixel is a hem pixel  and sets the appropriate  flag
  SearchForegroundHemByRadius();
  SearchBackgroundHemByRadius();

}


//***********************************************************
// CopyThresholdDistancesInversToTemp
//
// Copies the thresholded distance map invers to temp buffer.
//
// INPUT:  Distances - prefilled with threshold (unchanged)
// OUTPUT: TempDistances - with invers threshold values
//***********************************************************
void imgproc::KeyGeometricAnalyser::CopyThresholdDistancesInversToTemp(){
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      if (Distances[x + y * Width] == EK_PIXEL_FG_BACKGROUND){
        TempDistances[x + y * Width] = EK_PIXEL_NOT_PROCESSED;
      }
      else{
        TempDistances[x + y * Width] = EK_PIXEL_BK_FOREGROUND;
      }
    }
  }
}

//***********************************************************
// CalcBackgroundDistances
//
// Calculates the background distances in the temp buffer.
//
// INPUT:  TempDistances - prefilled with threshold 
// OUTPUT: TempDistances - with background distances
//***********************************************************
void imgproc::KeyGeometricAnalyser::CalcBackgroundDistances(){

  unsigned int x1, y1;

  //one more, because we will have one less, because 0 background is 1 foreground
  for (unsigned int r = 0; r <= Rampwidth; ++r){
    for (unsigned int y = 0; y < Height; y++){
      for (unsigned int x = 0; x < Width; x++){ 

        //Hint: at start they have the value EK_PIXEL_BK_FOREGROUND == 0 or EK_PIXEL_NOT_PROCESSED > r
        if (TempDistances[x + y * Width] == r){
          //process direct neightbours
          //-----left----
          if (x > 0){
            //upper
            if (y > 0){
              x1 = x - 1;
              y1 = y - 1;
              if (TempDistances[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
                TempDistances[x1 + y1 * Width] = r + 1;
              }
            }
            //mid
            x1 = x - 1;
            y1 = y;
            if (TempDistances[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
              TempDistances[x1 + y1 * Width] = r + 1;
            }
            //lower
            if (y < (Height - 1)){
              x1 = x - 1;
              y1 = y + 1;
              if (TempDistances[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
                TempDistances[x1 + y1 * Width] = r + 1;
              }
            }
          }
          //------mid-----
          //upper
          if (y > 0){
            x1 = x;
            y1 = y - 1;
            if (TempDistances[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
              TempDistances[x1 + y1 * Width] = r + 1;
            }
          }
          //lower
          if (y < (Height - 1)){
            x1 = x;
            y1 = y + 1;
            if (TempDistances[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
              TempDistances[x1 + y1 * Width] = r + 1;
            }
          }   
          //------right------
          if (x < (Width - 1)){
            //upper
            if (y > 0){
              x1 = x + 1;
              y1 = y - 1;
              if (TempDistances[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
                TempDistances[x1 + y1 * Width] = r + 1;
              }
            }
            //mid
            x1 = x + 1;
            y1 = y;
            if (TempDistances[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
              TempDistances[x1 + y1 * Width] = r + 1;
            }
            //lower
            if (y < (Height - 1)){
              x1 = x + 1;
              y1 = y + 1;
              if (TempDistances[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
                TempDistances[x1 + y1 * Width] = r + 1;
              }
            }
          }
        }
      }
    }
  }
}

//***********************************************************
// CalcForeGroundDistances
//
// Calculates the foreground distances.
//
// INPUT:  Distances - prefilled with threshold
// OUTPUT: Distances - with foreground distances
// TEMPORARELY USED: none
//***********************************************************
void imgproc::KeyGeometricAnalyser::CalcForeGroundDistances(){
  unsigned int x1, y1;

  //double ramp for further analysis
  for (unsigned int r = 0; r < (Rampwidth * 2); ++r){
    for (unsigned int y = 0; y < Height; y++){
      for (unsigned int x = 0; x < Width; x++){ 

        //Hint: at start they have the value EK_PIXEL_BK_FOREGROUND == 0 or EK_PIXEL_NOT_PROCESSED > r
        if (Distances[x + y * Width] == r){
          //process direct neightbours
          //-----left----
          if (x > 0){
            //upper
            if (y > 0){
              x1 = x - 1;
              y1 = y - 1;
              if (Distances[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
                Distances[x1 + y1 * Width] = r + 1;
              }
            }
            //mid
            x1 = x - 1;
            y1 = y;
            if (Distances[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
              Distances[x1 + y1 * Width] = r + 1;
            }
            //lower
            if (y < (Height - 1)){
              x1 = x - 1;
              y1 = y + 1;
              if (Distances[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
                Distances[x1 + y1 * Width] = r + 1;
              }
            }
          }
          //------mid-----
          //upper
          if (y > 0){
            x1 = x;
            y1 = y - 1;
            if (Distances[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
              Distances[x1 + y1 * Width] = r + 1;
            }
          }
          //lower
          if (y < (Height - 1)){
            x1 = x;
            y1 = y + 1;
            if (Distances[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
              Distances[x1 + y1 * Width] = r + 1;
            }
          }   
          //------right------
          if (x < (Width - 1)){
            //upper
            if (y > 0){
              x1 = x + 1;
              y1 = y - 1;
              if (Distances[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
                Distances[x1 + y1 * Width] = r + 1;
              }
            }
            //mid
            x1 = x + 1;
            y1 = y;
            if (Distances[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
              Distances[x1 + y1 * Width] = r + 1;
            }
            //lower
            if (y < (Height - 1)){
              x1 = x + 1;
              y1 = y + 1;
              if (Distances[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
                Distances[x1 + y1 * Width] = r + 1;
              }
            }
          }
        }
      }
    }
  }
}

//*****************************************************
// CombineDistanceMapsAndPrefillPixelTypes
//
// Combines both distances maps into Distance buffer
// and prefills the PixelTypes. 
//
// INPUT:  Distances - with foreground distances
//         TempDistances - with background distances (unchanged)
// OUTPUT: Distances - completed
//         PixelTypes - initial
//*****************************************************
void imgproc::KeyGeometricAnalyser::CombineDistanceMapsAndPrefillPixelTypes(){

  //NOTE: foreground == 0 is background == 1 
  //we want 3 2 1 0 1* 2* 3* 
  //so we take background >= 2 and subtract 1
  //
  //this is the last time we can different foreground and background
  //by distances. So we have to prefill the PixelType Infos here.
  unsigned char pixelTypeInfo = 0;
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){

      pixelTypeInfo = 0;//EK_PIXELTYPE_ALGOPROC; //initalize

      const unsigned int TempDistancesValue = TempDistances[x + y * Width];
      const int distanceValue = Distances[x + y * Width];

      //background
      if (distanceValue == EK_PIXEL_FG_BACKGROUND){ //== 0
        if (TempDistancesValue == EK_PIXEL_NOT_PROCESSED){
          pixelTypeInfo += EK_PIXELTYPE_UNIQUE; //unique background
          Distances[x + y * Width] = EK_PIXEL_NOT_PROCESSED;
        }
        else if (TempDistancesValue > EK_PIXEL_BK_FOREGROUND){
          if (TempDistancesValue >= 2){
            Distances[x + y * Width] = 1 - static_cast<int>(TempDistancesValue);
          }
          else if (TempDistancesValue == 1){
            pixelTypeInfo += EK_PIXELTYPE_BORDER; 
          }
          if (TempDistancesValue == Rampwidth + 1){
            pixelTypeInfo += EK_PIXELTYPE_MAXEND; 
          }
        }
      }
      //foreground
      else{
        pixelTypeInfo += EK_PIXELTYPE_FOREGROUND;
        if (distanceValue == EK_PIXEL_NOT_PROCESSED){
          pixelTypeInfo += EK_PIXELTYPE_UNIQUE; //unique foreground
        }
        else if (distanceValue > static_cast<int>(Rampwidth)){
          pixelTypeInfo += EK_PIXELTYPE_LONGERRAMP; 
        }
        else if (distanceValue == Rampwidth){
          pixelTypeInfo += EK_PIXELTYPE_MAXEND; 
        }
        else if (distanceValue == 1){
          pixelTypeInfo += EK_PIXELTYPE_BORDER; 
        }
      }

      PixelTypes[x + y * Width] = pixelTypeInfo;
    }
  }
}

//*****************
// ResetPredecessor
//*****************
void imgproc::KeyGeometricAnalyser::ResetPredecessors(){
  for (unsigned int i = 0; i < Width * Height; i++){
    Predecessors[i * (EK_PIXEL_MAXPREDESSORS + 1)] = EK_PIXEL_NO_PREDECESSOR;
    Successors[i * (EK_PIXEL_MAXSUCCESSORS + 1)] = 0; //first is number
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
void imgproc::KeyGeometricAnalyser::CalculateDirections(){

  int directionX;
  int directionY;
  
  //get the directions for each ramppixel
  for (unsigned int y = 0; y < Height; y++){
    for (unsigned int x = 0; x < Width; x++){
      if ((PixelTypes[x + y * Width] & EK_PIXELTYPE_FOREGROUND) && (PixelTypes[x + y * Width] & EK_PIXELTYPE_UNIQUE) == 0){
        CalcDirectionFromBoth(x, y, directionX, directionY);
        const unsigned char directionFromBorder = GetDirectionNumber(directionX, directionY);
        Directions[x + y * Width] = directionFromBorder;
      }
      if (((PixelTypes[x + y * Width] & EK_PIXELTYPE_FOREGROUND) == 0) && (PixelTypes[x + y * Width] & EK_PIXELTYPE_UNIQUE) == 0){
        CalcDirectionFromBoth(x, y, directionX, directionY);
        const unsigned int directionFromBorder = GetDirectionNumber(directionX, directionY);
        Directions[x + y * Width] = directionFromBorder;
      }
    }
  }

  //there may be pixel which direction couldn't be detected
  //NOTE: there are some pixels left in local minima which directions cannot be detected this way
  //TODO: check it's ok and if not add sucessesor-logic too. At the moment we look only at the predecessors.
  for (unsigned int y = 0; y < Height; y++){
    for (unsigned int x = 0; x < Width; x++){
      if ((PixelTypes[x + y * Width] & EK_PIXELTYPE_UNIQUE) == 0 && Directions[x + y * Width] == EK_PIXEL_NO_DIRECTION){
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
void imgproc::KeyGeometricAnalyser::CalcDirectionFromBoth(const unsigned int x, const unsigned int y, int& directionX, int& directionY){

  const int valuePredessor = Distances[x + y * Width] - 1;
  const int valueSuccessor = Distances[x + y * Width] + 1;

  directionX = 0;
  directionY = 0;
  int rn;
  if (x > 0){
    //upper
    if (y > 0){
      rn = Distances[(x-1) + (y-1) * Width];
      if (rn == valuePredessor){
        directionX += 7070;
        directionY += 7070;
      }
      else if (rn == valueSuccessor){
        directionX -= 7070;
        directionY -= 7070;
      }
    }
    //mid
    rn = Distances[(x-1) + y * Width];
    if (rn == valuePredessor){
      directionX += 10000;
    }
    else if (rn == valueSuccessor){
      directionX -= 10000;
    }
    //lower
    if (y < (Height - 1)){
      rn = Distances[(x-1) + (y+1) * Width];
      if (rn == valuePredessor){
        directionX += 7070;
        directionY -= 7070;
      }
      else if (rn == valueSuccessor){
        directionX -= 7070;
        directionY += 7070;
      }
    }
  }
  //------mid-----
  //upper
  if (y > 0){
    rn = Distances[x + (y-1) * Width];
    if (rn == valuePredessor){
      directionY += 10000;
    }
    else if (rn == valueSuccessor){
      directionY -= 10000;
    }
  }
  //lower
  if (y < (Height - 1)){
    rn = Distances[x + (y+1) * Width];
    if (rn == valuePredessor){
      directionY -= 10000;
    }
    else if (rn == valueSuccessor){
      directionY += 10000;
    }  
  }
  //------right------
  if (x < (Width - 1)){
    //upper
    if (y > 0){
      rn = Distances[(x+1) + (y-1) * Width];
      if (rn == valuePredessor){
        directionX -= 7070;
        directionY += 7070;
      }
      else if (rn == valueSuccessor){
        directionX += 7070;
        directionY -= 7070;
      }
    }
    //mid
    rn = Distances[(x+1) + y * Width];
    if (rn == valuePredessor){
      directionX -= 10000;
    }
    else if (rn == valueSuccessor){
      directionX += 10000;
    }
    //lower
    if (y < (Height - 1)){
      rn = Distances[(x+1) + (y+1) * Width];
      if (rn == valuePredessor){
        directionX -= 7070;
        directionY -= 7070;
      }
      else if (rn == valueSuccessor){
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
void imgproc::KeyGeometricAnalyser::FindDirectionsOfUndefDirPixel(const unsigned int x, const unsigned int y){

  if (x == 1088 && y == 134){
    std::cout << "dsiughdlh" << std::endl;
  }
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
// But it can be this is not the best direction. E.g. on a hem.
//*************************************************************
unsigned int imgproc::KeyGeometricAnalyser::GetAverageDirectionOfSurrounding(const unsigned int x, const unsigned int y, const int rPre){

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
//
// sets sucessors as well 
//*****************************************************
unsigned int imgproc::KeyGeometricAnalyser::SearchPredecessorsInDirection(const unsigned int x, 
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
        AddSucessor(x1, y1, x, y);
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
        AddSucessor(x1, y1, x, y);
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
        AddSucessor(x1, y1, x, y);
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
        AddSucessor(x1, y1, x, y);
        ++numberOfPredessors;
      }
    }
  }
  //lower mid
  if (averageDirection == 1 || averageDirection == 2|| averageDirection == 3){
    if (y < (Height - 1)){
      x1 = x;
      y1 = y + 1;
      if (Distances[x1 + y1 * Width] == rPre){
        Predecessors[(x + y * Width) * (EK_PIXEL_MAXPREDESSORS + 1) + numberOfPredessors] = (x1 + y1 * Width);
        AddSucessor(x1, y1, x, y);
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
        AddSucessor(x1, y1, x, y);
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
        AddSucessor(x1, y1, x, y);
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
        AddSucessor(x1, y1, x, y);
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
void imgproc::KeyGeometricAnalyser::SearchBestPointingPredessorAndTakeThisDirection(const unsigned int x, const unsigned int y, const int rPre){
  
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
      const int sp = ScalarProductOfDirections(direction, 7);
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
        const int sp = ScalarProductOfDirections(direction, 5);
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
      const int sp = ScalarProductOfDirections(direction, 11);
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
      const int sp = ScalarProductOfDirections(direction, 3);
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
        const int sp = ScalarProductOfDirections(direction, 13);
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
      const int sp = ScalarProductOfDirections(direction, 15);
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
        const int sp = ScalarProductOfDirections(direction, 1);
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
    AddSucessor(bestX, bestY, x, y);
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
//
// TEMPORARELY USED: none
//***********************************************************
void imgproc::KeyGeometricAnalyser::SetPredecessors(){

  //NOTE: direction show from lower r to higher r from predessor to sucessor 
  for (unsigned int y = 0; y < Height; y++){
    for (unsigned int x = 0; x < Width; x++){
      //in ramp?
      if ((PixelTypes[x + y * Width] & EK_PIXELTYPE_UNIQUE) == 0){
        //no predecessors yet? 
        if (Predecessors[(x + y * Width) * (EK_PIXEL_MAXPREDESSORS + 1)] == EK_PIXEL_NO_PREDECESSOR){

          const unsigned int direction =  Directions[x + y * Width];
          const int r =  Distances[x + y * Width];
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
unsigned int imgproc::KeyGeometricAnalyser::SetPredecessorsByDirectionForOnePixel(const unsigned int x,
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
        AddSucessor(x1, y1, x, y);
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
        AddSucessor(x1, y1, x, y);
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
        AddSucessor(x1, y1, x, y);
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
        AddSucessor(x1, y1, x, y);
        ++numberOfPredessors;
      }
    }
  }
  //lower mid
  if (direction == 0 || direction == 1|| direction == 2 || direction == 3 || direction == 4){
    if (y < (Height - 1)){
      x1 = x;
      y1 = y + 1;
      if (Distances[x1 + y1 * Width] == rPre){
        Predecessors[(x + y * Width) * (EK_PIXEL_MAXPREDESSORS + 1) + numberOfPredessors] = (x1 + y1 * Width);
        AddSucessor(x1, y1, x, y);
        ++numberOfPredessors;
      }
    }
  }
  //upper right
  if (direction == 10 || direction == 11 || direction == 12|| direction == 13 || direction == 14){
    if (x < (Width - 1) && y > 0){
      x1 = x + 1;
      y1 = y - 1;
      if (Distances[x1 + y1 * Width] == rPre){
        Predecessors[(x + y * Width) * (EK_PIXEL_MAXPREDESSORS + 1) + numberOfPredessors] = (x1 + y1 * Width);
        AddSucessor(x1, y1, x, y);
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
        AddSucessor(x1, y1, x, y);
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
        AddSucessor(x1, y1, x, y);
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


//********************************************************
// SearchForegroundHemByRadius
//
// fills BorderDirections
//
// searches for hems by looking around in radius distances
//********************************************************
void imgproc::KeyGeometricAnalyser::SearchForegroundHemByRadius(){
  for (unsigned int y = 0; y < Height; y++){
    for (unsigned int x = 0; x < Width; x++){
      //foreground pixel in ramp?
      if ((PixelTypes[x + y * Width] & EK_PIXELTYPE_FOREGROUND) && (PixelTypes[x + y * Width] & EK_PIXELTYPE_UNIQUE) == 0){
        SearchHemByRadius(x, y);
      }
    }
  }
}


//*********************************************************
// SearchBackgroundHemByRadius
//
// fills orderDirections
//
// searches for hems by looking around in radius distances
//********************************************************
void imgproc::KeyGeometricAnalyser::SearchBackgroundHemByRadius(){
  for (unsigned int y = 0; y < Height; y++){
    for (unsigned int x = 0; x < Width; x++){
      //background pixel in ramp?
      if (((PixelTypes[x + y * Width] & EK_PIXELTYPE_FOREGROUND) == 0) && (PixelTypes[x + y * Width] & EK_PIXELTYPE_UNIQUE) == 0){
        SearchHemByRadius(x, y);
      }
    }
  }
}


//********************************************************
// SearchHemByRadius
//
// searches for hems by looking around in radius distances
//********************************************************
void imgproc::KeyGeometricAnalyser::SearchHemByRadius(const unsigned int x, const unsigned int y){

  //background pixels have negative distance
  const int distance = Distances[x + y * Width];
  const unsigned int R = distance > 0 ? distance : -distance;
  const unsigned int R1 = R + 1;

  if (x == 1099 && y == 104){
    std::cout << " sgh" << std::endl;
  }

  //only those in the ramp (at the moment) 
  if (R <= Rampwidth && R > 0){

    float dMinBySec[8]; 
    unsigned int xMinBySec[8];
    unsigned int yMinBySec[8];

    std::fill_n(dMinBySec, 8, 0.0f);
    std::fill_n(xMinBySec, 8, -1);
    std::fill_n(yMinBySec, 8, -1);

    float dMin = 0.0;
    unsigned int xMin = -1;
    unsigned int yMin = -1;
    unsigned int nearestSector = -1;

    const unsigned int x0 = R >= x ? 0 : x - R;
    const unsigned int x1 = (R + x) >= Width ? Width - 1 : R + x;
    const unsigned int y0 = R >= y ? 0 : y - R;
    const unsigned int y1 = (R + y) >= Height ? Height - 1 : R + y;

    const unsigned int s = (R * 2 + 2) / 3; //sector width
    const unsigned int sb = R - s;          //sector border (from ix)

    const unsigned int x10 = R1 >= x ? 0 : x - R1;
    const unsigned int x11 = (R1 + x) >= Width ? Width - 1 : R1 + x;
    const unsigned int y10 = R1 >= y ? 0 : y - R1;
    const unsigned int y11 = (R1 + y) >= Height ? Height - 1 : R1 + y;

    const unsigned int s1 = (R1 * 2 + 2) / 3;
    const unsigned int sb1 = R1 - s1;

    //upper horizontal line at y0
    if (R < y){
      for (unsigned int xi = x0; xi <= x1; ++xi){
        if (Distances[xi + y0 * Width] == 0){
          const int dx = static_cast<int>(xi) - static_cast<int>(x);
          const int dy = static_cast<int>(y0) - static_cast<int>(y);
          const float d = sqrt(static_cast<float>(dx * dx + dy * dy));
          //global
          bool isGlobalMin = false;
          if (dMin == 0 || d < dMin){
            dMin = d;
            xMin = xi;
            yMin = y0;
            isGlobalMin = true;
          }
          //in sector 0 (upper left)
          if (xi > sb && xi < (x - sb)){
            if (dMinBySec[0] == 0 || d < dMinBySec[0]){
              dMinBySec[0] = d;
              xMinBySec[0] = xi;
              yMinBySec[0] = y0;
              if (isGlobalMin) nearestSector = 0;
            }
          }
          //in sector 2 (upper right)
          else if ((x + sb + 1) < Width && xi > (x + sb)) {
            if (dMinBySec[2] == 0 || d < dMinBySec[2]){
              dMinBySec[2] = d;
              xMinBySec[2] = xi;
              yMinBySec[2] = y0;
              if (isGlobalMin) nearestSector = 2;
            }
          }
          //in sector 1 (upper mid)
          else{
            if (dMinBySec[1] == 0 || d < dMinBySec[1]){
              dMinBySec[1] = d;
              xMinBySec[1] = xi;
              yMinBySec[1] = y0;
              if (isGlobalMin) nearestSector = 1;
            }
          }
        }
      }
    }
    //upper horizontal line at y10
    if (R1 < y){
      for (unsigned int xi = x10; xi <= x11; ++xi){
        if (Distances[xi + y10 * Width] == 0){
          const int dx = static_cast<int>(xi) - static_cast<int>(x);
          const int dy = static_cast<int>(y10) - static_cast<int>(y);
          const float d = sqrt(static_cast<float>(dx * dx + dy * dy));
          //global
          bool isGlobalMin = false;
          if (dMin == 0 || d < dMin){
            dMin = d;
            xMin = xi;
            yMin = y10;
            isGlobalMin = true;
          }
          //in sector 0 (upper left)
          if (xi > sb1 && xi < (x - sb1)){
            if (dMinBySec[0] == 0 || d < dMinBySec[0]){
              dMinBySec[0] = d;
              xMinBySec[0] = xi;
              yMinBySec[0] = y10;
              if (isGlobalMin) nearestSector = 0;
            }
          }
          //in sector 2 (upper right)
          else if ((x + sb1 + 1) < Width && xi > (x + sb1)) {
            if (dMinBySec[2] == 0 || d < dMinBySec[2]){
              dMinBySec[2] = d;
              xMinBySec[2] = xi;
              yMinBySec[2] = y10;
              if (isGlobalMin) nearestSector = 2;
            }
          }
          //in sector 1 (upper mid)
          else{
            if (dMinBySec[1] == 0 || d < dMinBySec[1]){
              dMinBySec[1] = d;
              xMinBySec[1] = xi;
              yMinBySec[1] = y10;
              if (isGlobalMin) nearestSector = 1;
            }
          }
        }
      }
    }
    //lower horizontal line at y1
    if ((R + y) < Height){
      for (unsigned int xi = x0; xi <= x1; ++xi){
        if (Distances[xi + y1 * Width] == 0){
          const int dx = static_cast<int>(xi) - static_cast<int>(x);
          const int dy = static_cast<int>(y1) - static_cast<int>(y);
          const float d = sqrt(static_cast<float>(dx * dx + dy * dy));
          //global
          bool isGlobalMin = false;
          if (dMin == 0 || d < dMin){
            dMin = d;
            xMin = xi;
            yMin = y1;
            isGlobalMin = true;
          }
          //in sector 6 (lower left)
          if (xi > sb && xi < (x - sb)){
            if (dMinBySec[6] == 0 || d < dMinBySec[6]){
              dMinBySec[6] = d;
              xMinBySec[6] = xi;
              yMinBySec[6] = y1;
              if (isGlobalMin) nearestSector = 6;
            }
          }
          //in sector 4 (lower right)
          else if ((x + sb + 1) < Width && xi > (x + sb)) {
            if (dMinBySec[4] == 0 || d < dMinBySec[4]){
              dMinBySec[4] = d;
              xMinBySec[4] = xi;
              yMinBySec[4] = y1;
              if (isGlobalMin) nearestSector = 4;
            }
          }
          //in sector 5 (lower mid)
          else{
            if (dMinBySec[5] == 0 || d < dMinBySec[5]){
              dMinBySec[5] = d;
              xMinBySec[5] = xi;
              yMinBySec[5] = y1;
              if (isGlobalMin) nearestSector = 5;
            }
          }
        }
      }
    }
    //lower horizontal line at y11
    if ((R1 + y) < Height){
      for (unsigned int xi = x10; xi <= x1; ++xi){
        if (Distances[xi + y11 * Width] == 0){
          const int dx = static_cast<int>(xi) - static_cast<int>(x);
          const int dy = static_cast<int>(y1) - static_cast<int>(y);
          const float d = sqrt(static_cast<float>(dx * dx + dy * dy));
          //global
          bool isGlobalMin = false;
          if (dMin == 0 || d < dMin){
            dMin = d;
            xMin = xi;
            yMin = y11;
            isGlobalMin = true;
          }
          //in sector 6 (lower left)
          if (xi > sb1 && xi < (x - sb1)){
            if (dMinBySec[6] == 0 || d < dMinBySec[6]){
              dMinBySec[6] = d;
              xMinBySec[6] = xi;
              yMinBySec[6] = y11;
              if (isGlobalMin) nearestSector = 6;
            }
          }
          //in sector 4 (lower right)
          else if ((x + sb1 + 1) < Width && xi > (x + sb1)) {
            if (dMinBySec[4] == 0 || d < dMinBySec[4]){
              dMinBySec[4] = d;
              xMinBySec[4] = xi;
              yMinBySec[4] = y11;
              if (isGlobalMin) nearestSector = 4;
            }
          }
          //in sector 5 (lower mid)
          else{
            if (dMinBySec[5] == 0 || d < dMinBySec[5]){
              dMinBySec[5] = d;
              xMinBySec[5] = xi;
              yMinBySec[5] = y11;
              if (isGlobalMin) nearestSector = 5;
            }
          }
        }
      }
    }
    //left vertical line at x0
    if (R < x){ 
      for (unsigned int yi = y0; yi <= y1; ++yi){
        if (Distances[x0 + yi * Width] == 0){
          const int dx = static_cast<int>(x0) - static_cast<int>(x);
          const int dy = static_cast<int>(yi) - static_cast<int>(y);
          const float d = sqrt(static_cast<float>(dx * dx + dy * dy));
          //global
          bool isGlobalMin = false;
          if (dMin == 0 || d < dMin){
            dMin = d;
            xMin = x0;
            yMin = yi;
            isGlobalMin = true;
          }
          //in sector 0 (upper left)
          if (yi > sb && yi < (y - sb)){
            if (dMinBySec[0] == 0 || d < dMinBySec[0]){
              dMinBySec[0] = d;
              xMinBySec[0] = x0;
              yMinBySec[0] = yi;
              if (isGlobalMin) nearestSector = 0;
            }
          }
          //in sector 6 (lower left)
          else if ((y + sb + 1) < Width && yi > (y + sb)) {
            if (dMinBySec[6] == 0 || d < dMinBySec[6]){
              dMinBySec[6] = d;
              xMinBySec[6] = x0;
              yMinBySec[6] = yi;
              if (isGlobalMin) nearestSector = 6;
            }
          }
          //in sector 1 (mid left)
          else{
            if (dMinBySec[7] == 0 || d < dMinBySec[7]){
              dMinBySec[7] = d;
              xMinBySec[7] = x0;
              yMinBySec[7] = yi;
              if (isGlobalMin) nearestSector = 7;
            }
          }
        }
      }
    }
    //left vertical line at x10
    if (R1 < x){ 
      for (unsigned int yi = y10; yi <= y1; ++yi){
        if (Distances[x10 + yi * Width] == 0){
          const int dx = static_cast<int>(x10) - static_cast<int>(x);
          const int dy = static_cast<int>(yi) - static_cast<int>(y);
          const float d = sqrt(static_cast<float>(dx * dx + dy * dy));
          //global
          bool isGlobalMin = false;
          if (dMin == 0 || d < dMin){
            dMin = d;
            xMin = x10;
            yMin = yi;
            isGlobalMin = true;
          }
          //in sector 0 (upper left)
          if (yi > sb && yi < (y - sb)){
            if (dMinBySec[0] == 0 || d < dMinBySec[0]){
              dMinBySec[0] = d;
              xMinBySec[0] = x10;
              yMinBySec[0] = yi;
              if (isGlobalMin) nearestSector = 0;
            }
          }
          //in sector 6 (lower left)
          else if ((y + sb + 1) < Width && yi > (y + sb)) {
            if (dMinBySec[6] == 0 || d < dMinBySec[6]){
              dMinBySec[6] = d;
              xMinBySec[6] = x10;
              yMinBySec[6] = yi;
              if (isGlobalMin) nearestSector = 6;
            }
          }
          //in sector 1 (mid left)
          else{
            if (dMinBySec[7] == 0 || d < dMinBySec[7]){
              dMinBySec[7] = d;
              xMinBySec[7] = x10;
              yMinBySec[7] = yi;
              if (isGlobalMin) nearestSector = 7;
            }
          }
        }
      }
    }
    //right vertical line at x1
    if ((R + x) < Width){
      for (unsigned int yi = y0; yi <= y1; ++yi){
        if (Distances[x1 + yi * Width] == 0){
          const int dx = static_cast<int>(x1) - static_cast<int>(x);
          const int dy = static_cast<int>(yi) - static_cast<int>(y);
          const float d = sqrt(static_cast<float>(dx * dx + dy * dy));
          //global
          bool isGlobalMin = false;
          if (dMin == 0 || d < dMin){
            dMin = d;
            xMin = x1;
            yMin = y1;
            isGlobalMin = true;
          }
          //in sector 2 (upper right)
          if (yi > sb && yi < (y - sb)){
            if (dMinBySec[2] == 0 || d < dMinBySec[2]){
              dMinBySec[2] = d;
              xMinBySec[2] = x1;
              yMinBySec[2] = yi;
              if (isGlobalMin) nearestSector = 2;
            }
          }
          //in sector 4 (lower right)
          else if ((y + sb + 1) < Width && yi > (y + sb)) {
            if (dMinBySec[4] == 0 || d < dMinBySec[4]){
              dMinBySec[4] = d;
              xMinBySec[4] = x1;
              yMinBySec[4] = yi;
              if (isGlobalMin) nearestSector = 4;
            }
          }
          //in sector 1 (mid right)
          else{
            if (dMinBySec[3] == 0 || d < dMinBySec[3]){
              dMinBySec[3] = d;
              xMinBySec[3] = x1;
              yMinBySec[3] = yi;
              if (isGlobalMin) nearestSector = 3;
            }
          }
        }
      }
    }
    //right vertical line at x11
    if ((R1 + x) < Width){
      for (unsigned int yi = y10; yi <= y11; ++yi){
        if (Distances[x11 + yi * Width] == 0){
          const int dx = static_cast<int>(x11) - static_cast<int>(x);
          const int dy = static_cast<int>(yi) - static_cast<int>(y);
          const float d = sqrt(static_cast<float>(dx * dx + dy * dy));
          //global
          bool isGlobalMin = false;
          if (dMin == 0 || d < dMin){
            dMin = d;
            xMin = x11;
            yMin = yi;
            isGlobalMin = true;
          }
          //in sector 2 (upper right)
          if (yi > sb && yi < (y - sb)){
            if (dMinBySec[2] == 0 || d < dMinBySec[2]){
              dMinBySec[2] = d;
              xMinBySec[2] = x11;
              yMinBySec[2] = yi;
              if (isGlobalMin) nearestSector = 2;
            }
          }
          //in sector 4 (lower right)
          else if ((y + sb + 1) < Width && yi > (y + sb)) {
            if (dMinBySec[4] == 0 || d < dMinBySec[4]){
              dMinBySec[4] = d;
              xMinBySec[4] = x11;
              yMinBySec[4] = yi;
              if (isGlobalMin) nearestSector = 4;
            }
          }
          //in sector 1 (mid right)
          else{
            if (dMinBySec[3] == 0 || d < dMinBySec[3]){
              dMinBySec[3] = d;
              xMinBySec[3] = x11;
              yMinBySec[3] = yi;
              if (isGlobalMin) nearestSector = 3;
            }
          }
        }
      }
    }

    //actual check
    //and set additional endpoint in BorderDirections
    BorderDirections[(x + y * Width) * 2] = xMin + yMin * Width;
    const bool isHemPixel = CheckIfHemPixel(R, x, y, nearestSector, dMinBySec, xMinBySec, yMinBySec);
    if (isHemPixel){
      PixelTypes[x + y * Width] |= EK_PIXELTYPE_HEM;
    }
 
  }

}

//*******************************************************
// HELP: CheckIfHemPixel
//
// used in: SearchForegroundHemByRadius
//
// implements the logic to decide if pixel is a hem pixel
//*******************************************************
bool imgproc::KeyGeometricAnalyser::CheckIfHemPixel(const unsigned int r,
                                                    const unsigned int x,
                                                    const unsigned int y,
                                                    const unsigned int nearestSector,
                                                    const float dMinBySec[8],
                                                    const unsigned int xMinBySec[8],
                                                    const unsigned int yMinBySec[8])
{
  
  bool isHemPixel = false;
  switch (nearestSector){
    case 0: if (dMinBySec[4] > 0.0f){ 
              BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[4] + yMinBySec[4] * Width;
              isHemPixel = true;
            }
            else if (r > 1 && (dMinBySec[3] > 0.0f) && (dMinBySec[1] == 0.0f || dMinBySec[2] == 0.0f)){
              BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[3] + yMinBySec[34] * Width;
              isHemPixel = true;
            }
            else if (r > 1 && (dMinBySec[5] > 0.0f) && (dMinBySec[7] == 0.0f || dMinBySec[6] == 0.0f)){
              BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[5] + yMinBySec[5] * Width;
              isHemPixel = true;
            }
            else if (r > 1 && (dMinBySec[2] > 0.0f) && (dMinBySec[1] == 0.0f)){
              if (CalcScalarProduct(x, y, xMinBySec[0], yMinBySec[0], xMinBySec[2], yMinBySec[2]) < 0){
                BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[2] + yMinBySec[2] * Width;
                isHemPixel = true;
              }
            }
            else if (r > 1 && (dMinBySec[6] > 0.0f) && (dMinBySec[7] == 0.0f)){
              if (CalcScalarProduct(x, y, xMinBySec[0], yMinBySec[0], xMinBySec[6], yMinBySec[6]) < 0){
                BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[6] + yMinBySec[6] * Width;
                isHemPixel = true;
              }
            }
            break;
    case 1: if (dMinBySec[5] > 0.0f){
              BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[5] + yMinBySec[5] * Width;
              isHemPixel = true;
            }
            else if (r > 1 && (dMinBySec[4] > 0.0f) && (dMinBySec[2] == 0.0f || dMinBySec[3] == 0.0f)){
              BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[4] + yMinBySec[4] * Width;
              isHemPixel = true;
            }
            else if (r > 1 && (dMinBySec[6] > 0.0f) && (dMinBySec[0] == 0.0f || dMinBySec[7] == 0.0f)){
              BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[6] + yMinBySec[6] * Width;
              isHemPixel = true;
            }
            else if (r > 1 && (dMinBySec[3] > 0.0f) && (dMinBySec[2] == 0.0f)){
              if (CalcScalarProduct(x, y, xMinBySec[1], yMinBySec[1], xMinBySec[3], yMinBySec[3]) < 0){
                BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[3] + yMinBySec[3] * Width;
                isHemPixel = true;
              }
            }
            else if (r > 1 && (dMinBySec[7] > 0.0f) && (dMinBySec[0] == 0.0f)){
              if (CalcScalarProduct(x, y, xMinBySec[1], yMinBySec[1], xMinBySec[7], yMinBySec[7]) < 0){
                BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[7] + yMinBySec[7] * Width;
                isHemPixel = true;
              }
            }
            break;

    case 2: if (dMinBySec[6] > 0.0f){
              BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[6] + yMinBySec[6] * Width;
              isHemPixel = true;
            }
            else if (r > 1 && (dMinBySec[5] > 0.0f) && (dMinBySec[3] == 0.0f || dMinBySec[4] == 0.0f)){
              BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[5] + yMinBySec[5] * Width;
              isHemPixel = true;
            }
            else if (r > 1 && (dMinBySec[7] > 0.0f) && (dMinBySec[1] == 0.0f || dMinBySec[0] == 0.0f)){
              BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[7] + yMinBySec[7] * Width;
              isHemPixel = true;
            }
            else if (r > 1 && (dMinBySec[4] > 0.0f) && (dMinBySec[3] == 0.0f)){
              if (CalcScalarProduct(x, y, xMinBySec[2], yMinBySec[2], xMinBySec[4], yMinBySec[4]) < 0){
                BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[4] + yMinBySec[4] * Width;
                isHemPixel = true;
              }
            }
            else if (r > 1 && (dMinBySec[0] > 0.0f) && (dMinBySec[1] == 0.0f)){
              if (CalcScalarProduct(x, y, xMinBySec[2], yMinBySec[2], xMinBySec[0], yMinBySec[0]) < 0){
                BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[0] + yMinBySec[0] * Width;
                isHemPixel = true;
              }
            }
            break;
    case 3: if (dMinBySec[7] > 0.0f ){
              BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[7] + yMinBySec[7] * Width;
              isHemPixel = true;
            }
            else if (r > 1 && (dMinBySec[6] > 0.0f) && (dMinBySec[4] == 0.0f || dMinBySec[5] == 0.0f)){
              BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[6] + yMinBySec[6] * Width;
              isHemPixel = true;
            }
            else if (r > 1 && (dMinBySec[0] > 0.0f) && (dMinBySec[2] == 0.0f || dMinBySec[1] == 0.0f)){
              BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[0] + yMinBySec[0] * Width;
              isHemPixel = true;
            }
            else if (r > 1 && (dMinBySec[5] > 0.0f) && (dMinBySec[4] == 0.0f)){
              if (CalcScalarProduct(x, y, xMinBySec[3], yMinBySec[3], xMinBySec[5], yMinBySec[5]) < 0){
                BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[5] + yMinBySec[5] * Width;
                isHemPixel = true;
              }
            }
            else if (r > 1 && (dMinBySec[1] > 0.0f) && (dMinBySec[2] == 0.0f)){
              if (CalcScalarProduct(x, y, xMinBySec[3], yMinBySec[3], xMinBySec[1], yMinBySec[1]) < 0){
                BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[1] + yMinBySec[1] * Width;
                isHemPixel = true;
              }
            }
            break;
    case 4: if (dMinBySec[0] > 0.0f){
              BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[0] + yMinBySec[0] * Width;
              isHemPixel = true;
            }
            else if (r > 1 && (dMinBySec[7] > 0.0f) && (dMinBySec[5] == 0.0f || dMinBySec[6] == 0.0f)){
              BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[7] + yMinBySec[7] * Width;
              isHemPixel = true;
            }
            else if (r > 1 && (dMinBySec[1] > 0.0f) && (dMinBySec[3] == 0.0f || dMinBySec[2] == 0.0f)){
              BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[1] + yMinBySec[1] * Width;
              isHemPixel = true;
            }
            else if (r > 1 && (dMinBySec[6] > 0.0f) && (dMinBySec[5] == 0.0f)){
              if (CalcScalarProduct(x, y, xMinBySec[4], yMinBySec[4], xMinBySec[6], yMinBySec[6]) < 0){
                BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[6] + yMinBySec[6] * Width;
                isHemPixel = true;
              }
            }
            else if (r > 1 && (dMinBySec[2] > 0.0f) && (dMinBySec[3] == 0.0f)){
              if (CalcScalarProduct(x, y, xMinBySec[4], yMinBySec[4], xMinBySec[2], yMinBySec[2]) < 0){
                BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[2] + yMinBySec[2] * Width;
                isHemPixel = true;
              }
            }
            break;
    case 5: if (dMinBySec[1] > 0.0f){
              BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[1] + yMinBySec[1] * Width;
              isHemPixel = true;
            }
            else if (r > 1 && (dMinBySec[0] > 0.0f) && (dMinBySec[6] == 0.0f || dMinBySec[7] == 0.0f)){
              BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[0] + yMinBySec[0] * Width;
              isHemPixel = true;
            }
            else if (r > 1 && (dMinBySec[2] > 0.0f) && (dMinBySec[4] == 0.0f || dMinBySec[3] == 0.0f)){
              BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[2] + yMinBySec[2] * Width;
              isHemPixel = true;
            }
            else if (r > 1 && (dMinBySec[7] > 0.0f) && (dMinBySec[6] == 0.0f)){
              if (CalcScalarProduct(x, y, xMinBySec[5], yMinBySec[5], xMinBySec[7], yMinBySec[7]) < 0){
                BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[7] + yMinBySec[7] * Width;
                isHemPixel = true;
              }
            }
            else if (r > 1 && (dMinBySec[3] > 0.0f) && (dMinBySec[4] == 0.0f)){
              if (CalcScalarProduct(x, y, xMinBySec[5], yMinBySec[5], xMinBySec[3], yMinBySec[3]) < 0){
                BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[3] + yMinBySec[3] * Width;
                isHemPixel = true;
              }
            }
            break;
    case 6: if (dMinBySec[2] > 0.0f){
              BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[2] + yMinBySec[2] * Width;
              isHemPixel = true;
            }
            else if (r > 1 && (dMinBySec[1] > 0.0f) && (dMinBySec[7] == 0.0f || dMinBySec[0] == 0.0f)){
              BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[1] + yMinBySec[1] * Width;
              isHemPixel = true;
            }
            else if (r > 1 && (dMinBySec[3] > 0.0f) && (dMinBySec[5] == 0.0f || dMinBySec[4] == 0.0f)){
              BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[3] + yMinBySec[3] * Width;
              isHemPixel = true;
            }
            else if (r > 1 && (dMinBySec[0] > 0.0f) && (dMinBySec[7] == 0.0f)){
              if (CalcScalarProduct(x, y, xMinBySec[6], yMinBySec[6], xMinBySec[0], yMinBySec[0]) < 0){
                BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[0] + yMinBySec[0] * Width;
                isHemPixel = true;
              };
            }
            else if (r > 1 && (dMinBySec[4] > 0.0f) && (dMinBySec[5] == 0.0f)){
              if (CalcScalarProduct(x, y, xMinBySec[6], yMinBySec[6], xMinBySec[4], yMinBySec[4]) < 0){
                BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[4] + yMinBySec[4] * Width;
                isHemPixel = true;
              }
            }
            break;
    case 7: if (dMinBySec[3] > 0.0f){
              BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[7] + yMinBySec[7] * Width;
              isHemPixel = true;
            }
            else if (r > 1 && (dMinBySec[2] > 0.0f) && (dMinBySec[0] == 0.0f || dMinBySec[1] == 0.0f)){
              BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[2] + yMinBySec[2] * Width;
              isHemPixel = true;
            }
            else if (r > 1 && (dMinBySec[4] > 0.0f) && (dMinBySec[6] == 0.0f || dMinBySec[5] == 0.0f)){
              BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[4] + yMinBySec[4] * Width;
              isHemPixel = true;
            }
            else if (r > 1 && (dMinBySec[1] > 0.0f) && (dMinBySec[0] == 0.0f)){
              if (CalcScalarProduct(x, y, xMinBySec[7], yMinBySec[7], xMinBySec[1], yMinBySec[1]) < 0){
                BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[1] + yMinBySec[1] * Width;
                isHemPixel = true;
              }
            }
            else if (r > 1 && (dMinBySec[5] > 0.0f) && (dMinBySec[6] == 0.0f)){
              if (CalcScalarProduct(x, y, xMinBySec[7], yMinBySec[7], xMinBySec[5], yMinBySec[5]) < 0){
                BorderDirections[(x + y * Width) * 2 + 1] = xMinBySec[5] + yMinBySec[5] * Width;
                isHemPixel = true;
              }
            }
            break;
    default: std::cout << "FOUND NO NEAREST!" << std::endl;
  }
  if (!isHemPixel){
    BorderDirections[(x + y * Width) * 2 + 1] = EK_PIXEL_NO_BORDERDIRECTION;
  }

  return isHemPixel;
}

//************************
// HELP: CalcScalarProduct
//
// used in CheckIfHemPixel
//************************
int imgproc::KeyGeometricAnalyser::CalcScalarProduct(const unsigned int x0, const unsigned int y0,
                                                     const unsigned int x1, const unsigned int y1,
                                                     const unsigned int x2, const unsigned int y2)
{
  const int v1x = static_cast<int>(x1) - static_cast<int>(x0);
  const int v1y = static_cast<int>(y1) - static_cast<int>(y0);
  const int v2x = static_cast<int>(x2) - static_cast<int>(x0);
  const int v2y = static_cast<int>(y2) - static_cast<int>(y0);
  const int sp = v1x * v2x + v1y * v2y;
  return sp;
}

//*****************************
// AddSucessor
//
// help method to set sucessors
//*****************************
void imgproc::KeyGeometricAnalyser::AddSucessor(const unsigned int x, const unsigned int y, const unsigned int xs, const unsigned int ys){
  const unsigned int numSuccessors = Successors[(x + y * Width) * (EK_PIXEL_MAXSUCCESSORS + 1)];
  Successors[(x + y * Width) * (EK_PIXEL_MAXSUCCESSORS + 1) + numSuccessors + 1] = xs + ys * Width;
  Successors[(x + y * Width) * (EK_PIXEL_MAXSUCCESSORS + 1)] += 1;
}

//--------------------------------- test methods ---------------------------------


//****************************************
// SetTestOutImage
// 
// sets buffer for test between processing
//****************************************
void imgproc::KeyGeometricAnalyser::SetTestOutImage(image::TTImage* const outImage){
  TestImageOut = outImage;
}

//**********************************
// TestImageResult_Distances
//
// writes test stuff to the outimage
//**********************************
void imgproc::KeyGeometricAnalyser::TestImageResult_DistancesBackInTemp(){
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      if (TempDistances[x + y * Width] == EK_PIXEL_NOT_PROCESSED){
        TestImageOut->SetRed(x, y, image::TTColorConv::ProcFromU8(250));
        TestImageOut->SetGreen(x, y, image::TTColorConv::ProcFromU8(100));
        TestImageOut->SetBlue(x, y, image::TTColorConv::ProcFromU8(0));
      }
      else{
        TestImageOut->SetRed(x, y, image::TTColorConv::ProcFromU8(0));
        TestImageOut->SetGreen(x, y, image::TTColorConv::ProcFromU8(10 * TempDistances[x + y * Width]));
        TestImageOut->SetBlue(x, y, image::TTColorConv::ProcFromU8(25 * TempDistances[x + y * Width]));
      }
      TestImageOut->SetAlpha(x, y, image::TTColorConv::ProcAlphaOpaque());
    }
  }
}

//**********************************
// TestImageResult_Hemskelleton
//
// writes test stuff to the outimage
//**********************************
void imgproc::KeyGeometricAnalyser::TestImageResult_Hemskelleton(){
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      if (PixelTypes[x + y * Width] & EK_PIXELTYPE_ALGOPROC){
        TestImageOut->SetRed(x, y, image::TTColorConv::ProcFromU8(255));
        TestImageOut->SetGreen(x, y, image::TTColorConv::ProcFromU8(255));
        TestImageOut->SetBlue(x, y, image::TTColorConv::ProcFromU8(255));
      }
      else{
        TestImageOut->SetRed(x, y, image::TTColorConv::ProcFromU8(0));
        TestImageOut->SetGreen(x, y, image::TTColorConv::ProcFromU8(0));
        TestImageOut->SetBlue(x, y, image::TTColorConv::ProcFromU8(0));
      }
      TestImageOut->SetAlpha(x, y, image::TTColorConv::ProcAlphaOpaque());
    }
  }
}

//**********************************
// TestImageResult_Distances
//
// writes test stuff to the outimage
//**********************************
void imgproc::KeyGeometricAnalyser::TestImageResult_DistancesForeground(){
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      if (Distances[x + y * Width] == EK_PIXEL_NOT_PROCESSED){
        TestImageOut->SetRed(x, y, image::TTColorConv::ProcFromU8(0));
        TestImageOut->SetGreen(x, y, image::TTColorConv::ProcFromU8(100));
        TestImageOut->SetBlue(x, y, image::TTColorConv::ProcFromU8(250));
      }
      else if (Distances[x + y * Width] < static_cast<int>(Rampwidth) && Distances[x + y * Width] >= 0){
        TestImageOut->SetRed(x, y, image::TTColorConv::ProcFromU8(25 * Distances[x + y * Width]));
        TestImageOut->SetGreen(x, y, image::TTColorConv::ProcFromU8(10 * Distances[x + y * Width]));
        TestImageOut->SetBlue(x, y, image::TTColorConv::ProcFromU8(0));
      }
      else{
        TestImageOut->SetRed(x, y, image::TTColorConv::ProcFromU8(10 * (Distances[x + y * Width] - Rampwidth)));
        TestImageOut->SetGreen(x, y, image::TTColorConv::ProcFromU8(25 * (Distances[x + y * Width] - Rampwidth)));
        TestImageOut->SetBlue(x, y, image::TTColorConv::ProcFromU8(0));
      }
      TestImageOut->SetAlpha(x, y, image::TTColorConv::ProcAlphaOpaque());
    }
  }
}


//**********************************
// TestImageResult_Distances
//
// writes test stuff to the outimage
//**********************************
void imgproc::KeyGeometricAnalyser::TestImageResult_Distances(image::TTImage* const outImage){
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      if (Distances[x + y * Width] == EK_PIXEL_NOT_PROCESSED){
        outImage->SetRed(x, y, image::TTColorConv::ProcFromU8(30));
        outImage->SetGreen(x, y, image::TTColorConv::ProcFromU8(30));
        outImage->SetBlue(x, y, image::TTColorConv::ProcFromU8(30));
      }
      else if (Distances[x + y * Width] < 0){
        outImage->SetRed(x, y, image::TTColorConv::ProcFromU8(0));
        outImage->SetGreen(x, y, image::TTColorConv::ProcFromU8(10 * -Distances[x + y * Width]));
        outImage->SetBlue(x, y, image::TTColorConv::ProcFromU8(25 * -Distances[x + y * Width]));
      }
      else if (Distances[x + y * Width] <= static_cast<int>(Rampwidth)){
        outImage->SetRed(x, y, image::TTColorConv::ProcFromU8(25 * Distances[x + y * Width]));
        outImage->SetGreen(x, y, image::TTColorConv::ProcFromU8(10 * Distances[x + y * Width]));
        outImage->SetBlue(x, y, image::TTColorConv::ProcFromU8(0));
      }
      else{
        outImage->SetRed(x, y, image::TTColorConv::ProcFromU8(10 * (Distances[x + y * Width] - Rampwidth)));
        outImage->SetGreen(x, y, image::TTColorConv::ProcFromU8(25 * (Distances[x + y * Width] - Rampwidth)));
        outImage->SetBlue(x, y, image::TTColorConv::ProcFromU8(0));
      }
      outImage->SetAlpha(x, y, image::TTColorConv::ProcAlphaOpaque());
    }
  }
}


//**********************************
// TestImageResult_PixelTypes
// 
// writes test stuff to the outimage
//**********************************
void imgproc::KeyGeometricAnalyser::TestImageResult_PixelTypes(image::TTImage* const outImage){
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      const unsigned char pixelTypeInfo = PixelTypes[x + y * Width];
      if (pixelTypeInfo & EK_PIXELTYPE_FOREGROUND){
        if (pixelTypeInfo & EK_PIXELTYPE_HEM){
          outImage->SetRed(x, y, image::TTColorConv::ProcFromU8(255));
          outImage->SetGreen(x, y, image::TTColorConv::ProcFromU8(255));
          outImage->SetBlue(x, y, image::TTColorConv::ProcFromU8(100));
        }
        else if (pixelTypeInfo & EK_PIXELTYPE_BORDER){
          outImage->SetRed(x, y, image::TTColorConv::ProcFromU8(255));
          outImage->SetGreen(x, y, image::TTColorConv::ProcFromU8(10));
          outImage->SetBlue(x, y, image::TTColorConv::ProcFromU8(0));
        }
        else if (pixelTypeInfo & EK_PIXELTYPE_MAXEND){
          outImage->SetRed(x, y, image::TTColorConv::ProcFromU8(255));
          outImage->SetGreen(x, y, image::TTColorConv::ProcFromU8(255));
          outImage->SetBlue(x, y, image::TTColorConv::ProcFromU8(20));
        }
        else if (pixelTypeInfo & EK_PIXELTYPE_LONGERRAMP){
          outImage->SetRed(x, y, image::TTColorConv::ProcFromU8(200));
          outImage->SetGreen(x, y, image::TTColorConv::ProcFromU8(140));
          outImage->SetBlue(x, y, image::TTColorConv::ProcFromU8(30));
        }
        else if (pixelTypeInfo & EK_PIXELTYPE_UNIQUE){
          outImage->SetRed(x, y, image::TTColorConv::ProcFromU8(100));
          outImage->SetGreen(x, y, image::TTColorConv::ProcFromU8(50));
          outImage->SetBlue(x, y, image::TTColorConv::ProcFromU8(0));
        }
        else{
          outImage->SetRed(x, y, image::TTColorConv::ProcFromU8(255));
          outImage->SetGreen(x, y, image::TTColorConv::ProcFromU8(180));
          outImage->SetBlue(x, y, image::TTColorConv::ProcFromU8(20));
        }
      }
      else{
        if (pixelTypeInfo & EK_PIXELTYPE_HEM){
          outImage->SetRed(x, y, image::TTColorConv::ProcFromU8(100));
          outImage->SetGreen(x, y, image::TTColorConv::ProcFromU8(255));
          outImage->SetBlue(x, y, image::TTColorConv::ProcFromU8(255));
        }
        else if (pixelTypeInfo & EK_PIXELTYPE_BORDER){
          outImage->SetRed(x, y, image::TTColorConv::ProcFromU8(30));
          outImage->SetGreen(x, y, image::TTColorConv::ProcFromU8(60));
          outImage->SetBlue(x, y, image::TTColorConv::ProcFromU8(255));
        }
        else if (pixelTypeInfo & EK_PIXELTYPE_MAXEND){
          outImage->SetRed(x, y, image::TTColorConv::ProcFromU8(20));
          outImage->SetGreen(x, y, image::TTColorConv::ProcFromU8(255));
          outImage->SetBlue(x, y, image::TTColorConv::ProcFromU8(255));
        }
        else if (pixelTypeInfo & EK_PIXELTYPE_UNIQUE){
          outImage->SetRed(x, y, image::TTColorConv::ProcFromU8(0));
          outImage->SetGreen(x, y, image::TTColorConv::ProcFromU8(50));
          outImage->SetBlue(x, y, image::TTColorConv::ProcFromU8(100));
        }
        else{
          outImage->SetRed(x, y, image::TTColorConv::ProcFromU8(30));
          outImage->SetGreen(x, y, image::TTColorConv::ProcFromU8(160));
          outImage->SetBlue(x, y, image::TTColorConv::ProcFromU8(200));
        }
      }
      outImage->SetAlpha(x, y, image::TTColorConv::ProcAlphaOpaque());
    }
  }
}


//**********************************
// TestImageResult_Directions
// 
// writes test stuff to the outimage
//**********************************
void imgproc::KeyGeometricAnalyser::TestImageResult_Directions(image::TTImage* const outImage){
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
      outImage->SetAlpha(x, y, image::TTColorConv::ProcAlphaOpaque());
    }
  }
}

//**********************************
// TestImageResult_Predessors
// 
// writes test stuff to the outimage
//**********************************
void imgproc::KeyGeometricAnalyser::TestImageResult_Predessors(image::TTImage* const outImage){
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      unsigned int count = 0;
      for (unsigned int i = 0; i <= EK_PIXEL_MAXPREDESSORS; ++i){
        const unsigned int predecessor = Predecessors[(x + y * Width) * (EK_PIXEL_MAXPREDESSORS + 1) + i];
        if (predecessor == EK_PIXEL_NO_PREDECESSOR) break;
        ++count;
      }
      switch (count){
        case 0:
          outImage->SetRed(x, y, image::TTColorConv::ProcFromU8(0));
          outImage->SetGreen(x, y, image::TTColorConv::ProcFromU8(0));
          outImage->SetBlue(x, y, image::TTColorConv::ProcFromU8(0));
          break;
        case 1:
          outImage->SetRed(x, y, image::TTColorConv::ProcFromU8(0));
          outImage->SetGreen(x, y, image::TTColorConv::ProcFromU8(100));
          outImage->SetBlue(x, y, image::TTColorConv::ProcFromU8(200));
          break;
        case 2:
          outImage->SetRed(x, y, image::TTColorConv::ProcFromU8(0));
          outImage->SetGreen(x, y, image::TTColorConv::ProcFromU8(255));
          outImage->SetBlue(x, y, image::TTColorConv::ProcFromU8(0));
          break;
        case 3:
          outImage->SetRed(x, y, image::TTColorConv::ProcFromU8(255));
          outImage->SetGreen(x, y, image::TTColorConv::ProcFromU8(200));
          outImage->SetBlue(x, y, image::TTColorConv::ProcFromU8(0));
          break;
        default:
          outImage->SetRed(x, y, image::TTColorConv::ProcFromU8(255));
          outImage->SetGreen(x, y, image::TTColorConv::ProcFromU8(255));
          outImage->SetBlue(x, y, image::TTColorConv::ProcFromU8(255));
      }
      outImage->SetAlpha(x, y, image::TTColorConv::ProcAlphaOpaque());
    }
  }    
}


//**********************************
// TestImageResult_Predessors
// 
// writes test stuff to the outimage
//**********************************
void imgproc::KeyGeometricAnalyser::TestImageResult_Successors(image::TTImage* const outImage){
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      TempDistances[x + y * Width] = 0;
    }
  }

  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      const unsigned char pixelTypeInfo = PixelTypes[x + y * Width];
      if ((pixelTypeInfo & EK_PIXELTYPE_UNIQUE) == 0){
        for (unsigned int i = 0; i <= EK_PIXEL_MAXPREDESSORS; ++i){
          const unsigned int predecessor = Predecessors[(x + y * Width) * (EK_PIXEL_MAXPREDESSORS + 1) + i];
          if (predecessor == EK_PIXEL_NO_PREDECESSOR) break;
          const unsigned int xpre = predecessor % Width;
          const unsigned int ypre = predecessor / Width;
          ++TempDistances[xpre + ypre * Width];
        }
      }
    }
  }

  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      const unsigned char pixelTypeInfo = PixelTypes[x + y * Width];
      if ((pixelTypeInfo & EK_PIXELTYPE_UNIQUE) == 0){
        const unsigned int countTemp = TempDistances[x + y * Width];
        const unsigned int countSucc = Successors[(x + y * Width) * (EK_PIXEL_MAXSUCCESSORS + 1)];
        if (countTemp != countSucc){
          std::cerr << "Wrong sucessors at " << x << ", " << y << " : " << countTemp << " vs. " << countSucc << std::endl;
        }

        outImage->SetRed(x, y, image::TTColorConv::ProcFromU8(50 * countSucc));
        outImage->SetGreen(x, y, image::TTColorConv::ProcFromU8(40 * countSucc));
        outImage->SetBlue(x, y, image::TTColorConv::ProcFromU8(10 * countSucc));
      }
      else{
        outImage->SetRed(x, y, image::TTColorConv::ProcFromU8(0));
        outImage->SetGreen(x, y, image::TTColorConv::ProcFromU8(0));
        outImage->SetBlue(x, y, image::TTColorConv::ProcFromU8(0));
      }
    }
  }


}