#ifndef IMGPROC_BICUBICINTERPOLATORKEYING_H
#define IMGPROC_BICUBICINTERPOLATORKEYING_H

#include <iostream>
#include <cmath>

namespace imgproc{

//****************************************************************************
//*                                                                          *
//*                         BicubicInterpolatorKeying                        *
//*                                                                          *
//*                    taken from imgproc::interpolator                      *
//*                                                                          *
//*                   23th January 2014 by Thomas Thiele                     *
//*                                                                          *
//***************************************************************************

const unsigned int EK_BICUBIC_RESOLUTION_LUT_SIZE = 1024; //-2.0 ... 2.0
const unsigned int EK_BICUBIC_LUT_ZERO = EK_BICUBIC_RESOLUTION_LUT_SIZE / 2; //0.0
const unsigned int EK_BICUBIC_LUT_ONE = EK_BICUBIC_RESOLUTION_LUT_SIZE / 4; //1.0


class BicubicInterpolatorKeying{

  public:

    //constructor
    BicubicInterpolatorKeying();

    //destructor
    ~BicubicInterpolatorKeying();

    //interpolation
    float GetInterpolated(const float x, 
                          const float y, 
                          const float* const imagedata,
                          const unsigned int width,
                          const unsigned int height);

  private:

    //creates the lookup table for bicubic interpolation
    void CreateBicubicLUT();

    //calculates the matrix factors in one direction
    inline double CalcBicucMatrixOneDir(double d);

    //look up table
    float* BiCubicLUT;

};


} // end of namespace imgproc


#endif