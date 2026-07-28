#ifndef IMGPROC_GLOABLKEYER_H
#define IMGPROC_GLOABLKEYER_H

#include <iostream>

#include "mathroutines.h"

#include "TTImage.h"
#include "EdgeKeyerConstants.h"


namespace imgproc{


//******************************************************************************
//*                                GaussMatrix                                 *
//*                                                                            *
//*              help class for creating a gauss filter matrix                 *
//*                                                                            *                     
//*                                                                            *
//* created new 10.10.2014 by TNT                                              *
//******************************************************************************
const double PI = 3.14159265;
const double SIGMA_PIXEL = 0.84932;  //sigma where gauss(1) = 0.5
const double FILTER_EXPSILON = 0.03; //cooeficients smaller that FILTER_EXPSILON are set to zero

//and matrix is truncanted
const double MAX_MATRIXSIZE_FACTOR = sqrt(-2.0 * log(FILTER_EXPSILON)); //will be multiplyed with sigma
const double ROOT_2PI = sqrt(2 * PI);

class GaussMatrix{

  public:

    // Creates a one dimensional dicrete gausscurve // where x = ..., -1, 0, +1, ...
    // Size is set then
    //
    // if normize == true then the curve is normized to 1
    //
    // you have to delete this buffer with delete[]!
    //******************************************************************************
    static float* GaussCurve(const double sigma, const bool normize, unsigned int &size);

};




//******************************************************************************
//*                               GlobalKeyer                                  *
//*                                                                            *
//*             keyer for simple color keying with some post processing        *
//*                                                                            *                     
//*                                                                            *
//* created new 10.10.2014 by TNT                                              *
//******************************************************************************

class GlobalKeyerParams{
  public:

    //--------------- general user stuff --------------------

    //the key color (at the moment a point)
    float BackgroundR = 1.0f;
    float BackgroundG = 1.0f;
    float BackgroundB = 1.0f;

    //the color handled as 100% forground (at the moment a point)
    float ForegroundR = 0.0f;
    float ForegroundG = 0.0f;
    float ForegroundB = 0.0f;

    //-------------- fine tuning user stuff -----------------

    //prevent the buckle by blending to a darker color on the hem
    unsigned int BuckleDefenceWidthForeground = 5;
    unsigned int BuckleDefenceWidthBackground = 3;
    float DarkerAdjustment = 0.0f;
    float ForegroundDarkestR = 0.0f;
    float ForegroundDarkestG = 0.0f;
    float ForegroundDarkestB = 0.0f;

    //detail enhancment
    float DetailRadius = 0.0f;
    float DetailAmount = 0.0f;
    float DetailOffset = 0.0f;

    //"expert mode" user stuff, process adjustment

};


class GlobalKeyer{

  public:

    //------------------- construction and initialisation ----------------------

    //constructor, does only init the member variables
    //memory management is done by special functions
    GlobalKeyer();

    //destructor - do we need it?  
    ~GlobalKeyer();

    //sets the config values
    void SetParameters(const GlobalKeyerParams& params);

    //sets the maximum image dimensions (for memory allocation)
    //larger values than 3 for maxChannels causes crash
    void SetMaxImageDimensions(const unsigned int maxWidth, const unsigned int maxHeight, const unsigned int maxChannels);

    //returns the size of the process buffer in bytes
    //SetMaxImageDimensions has to be called first 
    size_t GetProcessBufferSize();

    //sets internal buffers from outside
    void SetProcessBuffers(char * const procBuffer, const size_t procBufferSize);

    
    //-------------------------------- process ---------------------------------

    //main method to process image
    //it returns corrected image and an alpha mask
    //the memory must by provided from outside
    void KeyImage(const image::TTImage* const inImage,
                  image::TTImage* const outImage,
                  image::TTImage* const alphaOut);


    //to copy the out image buffer to result without actual keying
    //static void CopyOutImageToResult(const U8* const inImage, U8* const imageOut, const unsigned int w, const unsigned int h);


    //--------------------------------- test methods ---------------------------------

    void TestImageResult_Distances(image::TTImage* const outImage);
    void TestImageResult_DistancesValues(image::TTImage* const outImage);

  private:

    //calculates the transparency or the key signal
    float GetKeyfactor(const image::t_proc Rin, const image::t_proc Gin, const image::t_proc Bin);

    void CreateGaussFilteredImage();
    void GaussFilterOnePixelStepHor(const unsigned int x, const unsigned int y, const unsigned int size, const float * const curve);
    void GaussFilterOnePixelStepVer(const unsigned int x, const unsigned int y, const unsigned int size, const float * const curve);
    void PrefillDistances();
    void CalcBackgroundDistances();
    void CalcForeGroundDistances();
    void BuildDistanceValues();
    void KeyImageAndCorrectColors();

    //processing parameters
    GlobalKeyerParams Params;

    //maximum values needed for memory allocation
    unsigned int MaxWidth = 0;
    unsigned int MaxHeight = 0;
    unsigned int MaxChannels = 0;
    
    //actual image values
    unsigned int Width = 0;
    unsigned int Height = 0;
    unsigned int ColorChannels = 0;

    //------------- image buffers from outside ----------

    //reference to the image input buffer
    const image::TTImage* ImageIn = nullptr;

    //reference to the image out buffer
    image::TTImage* ImageOut = nullptr;

    //reference to the alpha result buffer
    //alpha means 0.0 == full transparent 1.0 == only foreground
    image::TTImage* AlphaImage = nullptr;

    //process buffers
    char * DistancesForeground = nullptr;   //MaxWidth * MaxHeight
    char * DistancesBackground = nullptr;   //MaxWidth * MaxHeight
    float * DistanceValues = nullptr;
    float * DistanceValuesSmooth = nullptr;
    
    image::t_proc * TempImage = nullptr;
    image::t_proc * GaussFilteredImage = nullptr;

  };

} //end of namespace imgproc

#endif
