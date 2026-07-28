#ifndef IMGPROC_SIMPLEKEYER_H
#define IMGPROC_SIMPLEKEYER_H

#include <iostream>


#include "TTImage.h"
#include "EdgeKeyerConstants.h"


namespace imgproc{

  //******************************************************************************
  //*                               SimpleKeyer                                  *
  //*                                                                            *
  //*                        keyer for simple color keying                       *
  //*                                                                            *                                        *                     
  //*                                                                            *
  //* created new 06.10.2014 by TNT                                              *
  //******************************************************************************

  class SimpleKeyerParams{
    public:

      //general user stuff
      float BackgroundR = 1.0f;
      float BackgroundG = 1.0f;
      float BackgroundB = 1.0f;

      float ForegroundR = 0.0f;
      float ForegroundG = 0.0f;
      float ForegroundB = 0.0f;

      //fine tuning user stuff
    

      //"expert mode" user stuff, process adjustment
   
  };


  class SimpleKeyer{


  public:

    //------------------- construction and initialisation ----------------------

    //constructor, does only init the member variables
    //memory management is done by special functions
    SimpleKeyer();

    //destructor - do we need it?  
    ~SimpleKeyer();

    //sets the config values
    void SetParameters(const SimpleKeyerParams& params);

    //-------------------------------- process ---------------------------------

    //main method to process image
    //it returns corrected image and an alpha mask
    //the memory must by provided from outside
    void KeyImage(const image::TTImage* inImage,
                  image::TTImage* outImage); 


    //to copy the out image buffer to result without actual keying
    //static void CopyOutImageToResult(const U8* const inImage, U8* const imageOut, const unsigned int w, const unsigned int h);

  private:

    //calculates the transparency or the key signal
    float GetKeyfactor(const image::t_proc Rin, const image::t_proc Gin, const image::t_proc Bin);

    //processing parameters
    SimpleKeyerParams Params;

   


  };

} //end of namespace imgproc

#endif
 