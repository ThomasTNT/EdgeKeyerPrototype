#ifndef IMGPROC_EDGEKEYERPROCESSUTILS_H
#define IMGPROC_EDGEKEYERPROCESSUTILS_H


namespace imgproc{

//******************************************************************************
//*                 these are static help methods for EdgeKeyer                *
//*                                                                            *
//* created 9.1.2014 by TNT                                                    *
//******************************************************************************

//------------------------------ constants used --------------------------------

//predecessors

//a pixel can have up to 3 predecessors
//with the surrounding pixel around these it could be 11
//Periphery is the area around a pixel for smoothing or getting any value
const unsigned int EK_PIXEL_MAXPREDESSORS = 3; //without periphery! 11 with periphery 
const unsigned int EK_PIXEL_MAXSUCCESSORS = 8; //all around
const unsigned int EK_PIXEL_NO_PREDECESSOR = 0xffffffff; //0 is a valid value, so its maximum to indicate nothing
const unsigned char EK_PIXEL_NO_DIRECTION = 0xff; //0 is a valid value, so its maximum to indicate nothing
const unsigned int EK_PIXEL_NO_SUCCESSOR_BUT_RAMP = 0xffffffff; //0 is a valid value, so its maximum to indicate nothing


//direction logic
//numberations start north west == 0, north north west == 1, north == 2 ... west north west == 15

//gets one of the 16 direction numbers by given vector
unsigned char GetDirectionNumber(const int directionX, const int directionY);

//returns true is both directions are opposite
bool IsOppositeDirection(unsigned int direction1, unsigned int direction2);

//returns true is both directions have (nearly) the same direction
bool IsSameDirection(unsigned int direction1, unsigned int direction2);

//gets the average direction
void AverageDirectionSum(const unsigned int direction, int& directionX, int& directionY);

//just like AverageDirectionSum but the coordinates are not summend but set
void DirectionCoordinates(const unsigned int direction, int& directionX, int& directionY);

//increases or decreses the direction
unsigned int IncreaseDirection(const unsigned int direction, const int steps);

//gets the invers direction (used until background directions are inverted)
//TODO: change background directions
unsigned int InverseDirection(const unsigned int direction);

//the higher the return value, the closer the directions
int ScalarProductOfDirections(const unsigned int direction1, const unsigned direction2);

//checks if indexOtherPre is in predecessors
//NOTE: it must have EK_PIXEL_NEIGHTBOURS_NONE on the end to stop
bool IsPredessesor(const unsigned int indexOtherPre, const unsigned int * const predecessors);

//get a factor just like scalarproduct of directions
float ScalarProductLikeFactor(const unsigned int direction0, const unsigned direction);

} //end of namespace imgproc

#endif