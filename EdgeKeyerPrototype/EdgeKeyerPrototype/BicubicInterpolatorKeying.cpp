#include "BicubicInterpolatorKeying.h"

//************************************************************************
//*                                                                      *
//*                       BicubicInterpolatorKeying                      *
//*                                                                      *
//*                  taken from imgproc::interpolator                    *
//*                                                                      *
//*                  23th January 2014 by Thomas Thiele                  *
//*                                                                      *
//************************************************************************

//DEFINTIONS OF FUNCTIONS IS HERE IN HEADER FILE, BECAUSE OF TEMPLATE

//************
// constructor
//************
imgproc::BicubicInterpolatorKeying::BicubicInterpolatorKeying() : BiCubicLUT(NULL)
{
  CreateBicubicLUT();
}

//***********
// destructor
//***********
imgproc::BicubicInterpolatorKeying::~BicubicInterpolatorKeying(){
  delete [] BiCubicLUT;
}


//**************************************************************
// GetInterpolated
//
// actual interpolation function for images with one color layer
//**************************************************************
float imgproc::BicubicInterpolatorKeying::GetInterpolated(const float x, 
                                                          const float y, 
                                                          const float* const imagedata,
                                                          const unsigned int width,
                                                          const unsigned int height){

  const int x1 = x >= 0.0f ? static_cast<int>(x) : static_cast<int>(-x) - 1;
  const int y1 = y >= 0.0f ? static_cast<int>(y) : static_cast<int>(-y) - 1;

  const int dx = static_cast<int>((x - static_cast<float>(x1)) * EK_BICUBIC_LUT_ONE + 0.5);
  const int dy = static_cast<int>((y - static_cast<float>(y1)) * EK_BICUBIC_LUT_ONE + 0.5);

  const int x0 = x1 - 1;
  const int y0 = y1 - 1;

  float value = 0; 

  int xg, yg;    //coordinates in org image
  int xl, yl;    //indecies of LUT

  float currvalue;

  for (unsigned int i = 0; i < 4; i++){
    yg = y0 + i;
    if (yg < 0) yg = 0;
    if (yg >= static_cast<int>(height)) yg = height - 1;
    yl = (static_cast<int>(i) - 1) * EK_BICUBIC_LUT_ONE - dy + EK_BICUBIC_LUT_ZERO;
    if (yl >= 0 && yl < EK_BICUBIC_RESOLUTION_LUT_SIZE){
      for (unsigned int j = 0; j < 4; j++){
        xg = x0 + j;
        if (xg < 0) xg = 0;
        if (xg >= static_cast<int>(width)) xg = width - 1;
        xl = (j - 1) * EK_BICUBIC_LUT_ONE - dx + EK_BICUBIC_LUT_ZERO;
        if (xl >= 0 && xl < EK_BICUBIC_RESOLUTION_LUT_SIZE){
          currvalue = BiCubicLUT[xl] * BiCubicLUT[yl];
          currvalue *= imagedata[xg + yg * width];
          value += currvalue;
        }
      }
    }
  }
  return value < 0.0f ? 0.0f : value;
}


//******************************************************
// CreateBicubicLUT
//
// calculates lookup table for bicubic interpolation
//
// convolution matrix:
// (a + 2) |x|^3 - (a + 3) |x|^2 + 1 [0 <= x <= 1]
// a|x|^3 - 5a|x|^2 + 8a|x| -4a [1 < x <= 2]
// 0 [otherwise]
//
// a is usually set to -0.5 or -0.75
//*****************************************************
void imgproc::BicubicInterpolatorKeying::CreateBicubicLUT(){

  BiCubicLUT = new float[EK_BICUBIC_RESOLUTION_LUT_SIZE];
  const unsigned int center = EK_BICUBIC_LUT_ZERO;

  for (unsigned int i = 0; i < EK_BICUBIC_RESOLUTION_LUT_SIZE; i++){
    const double d = static_cast<double>(static_cast<int>(i) - static_cast<int>(EK_BICUBIC_LUT_ZERO)) / static_cast<double>(EK_BICUBIC_LUT_ONE);
    BiCubicLUT[i] = static_cast<float>(CalcBicucMatrixOneDir(d));
  }
}


//***********************************************
// CalcMatrixOneDir
//
// calculates the matrix factors in one direction
//***********************************************
inline double imgproc::BicubicInterpolatorKeying::CalcBicucMatrixOneDir(double d){
  const double a = -0.5; //-0.75
  double result;
  if (d < 0) d = -d;
  if (d > 2) result = 0; // d > 2
  else if (d <= 1) result = (a + 2) * (d * d * d) - (a + 3) * (d * d) + 1.0; // 0 <= d <= 1
  else result = a * (d * d * d) - 5.0 * a * (d * d) + 8.0 * a * d - 4.0 * a; // 1 < d <= 2
  return result;
}

