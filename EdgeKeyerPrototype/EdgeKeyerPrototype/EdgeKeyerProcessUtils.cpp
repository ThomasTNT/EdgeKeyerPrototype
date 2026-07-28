#include "EdgeKeyerProcessUtils.h"


//*************************************************
// GetDirectionNumber
//
// gets one of the 16 direction numbers
// 0 is upper left, 2 is above ... clockwise
// or EK_PIXEL_NO_DIRECTION if none can be detected
//*************************************************
unsigned char imgproc::GetDirectionNumber(const int directionX, const int directionY){

  unsigned char direction;

  if (directionX > 0){
    if (directionY > 0){
      if (directionY > directionX) {
        direction = 9;                                                                                                                          
      }
      else if (directionY < directionX){
        direction = 7;
      }
      else{
        direction = 8;
      }
    }
    else if (directionY < 0){
      if (-directionY > directionX) {
        direction = 3;                                                                                                                          
      }
      else if (-directionY < directionX){
        direction = 5;
      }
      else{
        direction = 4;
      }
    }
    else{
      direction = 6;
    }
  }
  else if (directionX < 0){
    if (directionY > 0){
      if (directionY > -directionX) {
        direction = 11;                                                                                                                          
      }
      else if (directionY < -directionX){
        direction = 13;
      }
      else{
        direction = 12;
      }
    }
    else if (directionY < 0){
      if (-directionY > -directionX) {
        direction = 1;                                                                                                                          
      }
      else if (-directionY < -directionX){
        direction = 15;
      }
      else{
        direction = 0;
      }
    }
    else{
      direction = 14;
    }
  }
  else{
    if (directionY > 0){
      direction = 10;
    }
    else if (directionY < 0){
      direction = 2;
    }
    else{
      direction = EK_PIXEL_NO_DIRECTION;
    }
  }

  return direction;
}

//********************
// IsOppositeDirection
//********************
bool imgproc::IsOppositeDirection(unsigned int direction1, unsigned int direction2){
  
  //0 means undefined, so its never a opposite direction
  if (direction1 == EK_PIXEL_NO_DIRECTION || direction2 == EK_PIXEL_NO_DIRECTION) return false;

  const unsigned int OWN_SIDE_TOLERANCE = 4;
  const unsigned int lower = ((direction1 - OWN_SIDE_TOLERANCE) & 0x0000000F); //16 directions around 
  const unsigned int upper = ((direction1 + OWN_SIDE_TOLERANCE) & 0x0000000F);

  return (upper >= lower) ? (direction2 < lower || direction2 > upper) : (direction2 < lower && direction2 > upper);
}


//******************************************
// IsSameDirection
//
// Note: it's inverse to IsOppositeDirection
// TODO: make it one method or submethod
//*******************************************
bool imgproc::IsSameDirection(unsigned int direction1, unsigned int direction2){
  
  //0 means undefined, so its never a same direction
  if (direction1 == EK_PIXEL_NO_DIRECTION || direction2 == EK_PIXEL_NO_DIRECTION) return false;

  const unsigned int OWN_SIDE_TOLERANCE = 2;
  const unsigned int lower = ((direction1 - OWN_SIDE_TOLERANCE) & 0x0000000F); //16 directions around 
  const unsigned int upper = ((direction1 + OWN_SIDE_TOLERANCE) & 0x0000000F);

  return !((upper >= lower) ? (direction2 < lower || direction2 > upper) : (direction2 < lower && direction2 > upper));
}

//*********************
// AverageDirectionSum
//*********************
void imgproc::AverageDirectionSum(const unsigned int direction, int& directionX, int& directionY){
  switch (direction){
    case  0: directionX -=  7070; directionY -=  7070; break;
    case  1: directionX -=  4226; directionY -=  9063; break;
    case  2:                       directionY -= 10000; break;
    case  3: directionX +=  4226; directionY -=  9063; break;
    case  4: directionX +=  7070; directionY -=  7070; break;
    case  5: directionX +=  9063; directionY -=  4226; break;
    case  6: directionX += 10000;                      break;
    case  7: directionX +=  9063; directionY +=  4226; break;
    case  8: directionX +=  7070; directionY +=  7070; break;
    case  9: directionX +=  4226; directionY +=  9063; break;
    case 10:                      directionY += 10000; break;
    case 11: directionX -=  4226; directionY +=  9063; break;
    case 12: directionX -=  7070; directionY +=  7070; break;
    case 13: directionX -=  7070; directionY +=  4226; break;
    case 14: directionX -=  7070;                      break;
    case 15: directionX -=  9063; directionY -=  4226; break;
  }
}

//**************************************************************************
// DirectionCoordinates
// 
// just like AverageDirectionSum but the coordinates are not summend but set
//**************************************************************************
void imgproc::DirectionCoordinates(const unsigned int direction, int& directionX, int& directionY){
  switch (direction){
    case  0: directionX = -7070; directionY =  -7070; break;
    case  1: directionX = -4226; directionY =  -9063; break;
    case  2:                      directionY = -10000; break;
    case  3: directionX =  4226; directionY =  -9063; break;
    case  4: directionX =  7070; directionY =  -7070; break;
    case  5: directionX =  9063; directionY =  -4226; break;
    case  6: directionX = 10000;                      break;
    case  7: directionX =  9063; directionY =   4226; break;
    case  8: directionX =  7070; directionY =   7070; break;
    case  9: directionX =  4226; directionY =   9063; break;
    case 10:                     directionY =  10000; break;
    case 11: directionX = -4226; directionY =   9063; break;
    case 12: directionX = -7070; directionY =   7070; break;
    case 13: directionX = -7070; directionY =   4226; break;
    case 14: directionX = -7070;                      break;
    case 15: directionX = -9063; directionY =  -4226; break;
  }
}

//*************************************
// IncreaseDirection
//
// increases or decreases the direction
//*************************************
unsigned int imgproc::IncreaseDirection(const unsigned int direction, const int steps){
  return ((direction ) + steps) & 0x0000000F;
}

//**************************************************************************
// InverseDirection
//
// gets the invers direction (used until background directions are inverted)
// TODO: change background directions
//**************************************************************************
unsigned int imgproc::InverseDirection(const unsigned int direction){
  //I think it's faster than via algorithm like in IncreaseDirection
  switch (direction){
    case  0: return  8;
    case  1: return  9;
    case  2: return 10;
    case  3: return 11;
    case  4: return 12;
    case  5: return 13;
    case  6: return 14;
    case  7: return 15;
    case  8: return  0;
    case  9: return  1;
    case 10: return  2;
    case 11: return  3;
    case 12: return  4;
    case 13: return  5;
    case 14: return  6;
    case 15: return  7;
    default: return EK_PIXEL_NO_DIRECTION;
  }
}

//*******************************************************
// ScalarProductOfDirections
// the higher the return value, the closer the directions
int imgproc::ScalarProductOfDirections(const unsigned int direction1, const unsigned direction2){
  int direction1X, direction1Y;
  int direction2X, direction2Y;
  DirectionCoordinates(direction1, direction1X, direction1Y);
  DirectionCoordinates(direction2, direction2X, direction2Y);
  const int result = direction1X * direction2X + direction1Y + direction2Y;
  return result;
}

//******************************************
// IsNotPredessesor
//*******************************************
bool imgproc::IsPredessesor(const unsigned int indexOtherPre, const unsigned int * const predecessors){
  for (unsigned int i = 0; i < EK_PIXEL_MAXPREDESSORS; ++i){
    if (predecessors[i] == EK_PIXEL_NO_PREDECESSOR){
      //no one left, so we didn't found it
      return false;
    }
    if (predecessors[i] == indexOtherPre){
      //match
      return true;
    }
  }
  //we are here only in a theoretical case, that there are really 11 predessors and none of them is (x, y)
  return false;
}

//**************** ***********************************
// ScalarProductLikeFactor
//
// get a factor just like scalarproduct of directions
//***************************************************
float imgproc::ScalarProductLikeFactor(const unsigned int direction0, const unsigned direction){
  unsigned int difference = direction > direction0 ? direction - direction0 : direction0 - direction;
  if (difference > 8) difference = 16 - difference;
  switch (difference){
    case 0: return 1.0f;
    case 1: return 0.89f;
    case 2: return 0.707f;
    case 3: return 0.44f;
    case 4: return 0.0f;
    case 5: return -0.44f;
    case 6: return -0.707f;
    case 7: return -0.89f;
    case 8: return -1.0f; 
  }
  return 0.0f;
}
