#ifndef IMGPROC_KEYIMAGEPREPARATOR_H
#define IMGPROC_KEYIMAGEPREPARATOR_H

#include <vector>

#include "EdgeKeyerConstants.h"
#include "TTImage.h"
#include "Histogramm.h"
#include "BicubicInterpolatorKeying.h"
#include "KeyValueCalculator.h"

namespace imgproc{

//******************************************************************************
//*                             KeyImagePreparator                             *
//*                                                                            *
//*                          preparetes image for keying                       *
//*                                                                            * 
//* Converts image pixel value to abstract keyvalue L                          *                     
//*                                                                            *
//*                                                                            *
//* created new 18.1.2014 by TNT                                               *
//******************************************************************************

//this constants may be configured values later
const unsigned int HISTOGRAMM_ANALYSE_RESOLUTION = 127; 
const unsigned int HISTOGRAMM_ANALYSE_SMOOTHFACTOR = 3;
const float HISTOGRAMM_ANALYSE_AUTO_THRESHOLD_ALLOWED_DIFFERENCE = 0.2f; 
const float HISTOGRAMM_ANALYSE_THRESHOLD_LOWER_TOLERANCE = 0.2f;

class KeyImagePreparator{
  

  public:
  
    //------------------- construction and initialisation ----------------------

    //constructor, does only init the member variables
    //memory management is done by special functions
    KeyImagePreparator();

    //destructor - do we need it?  
    ~KeyImagePreparator();

    //sets the memories
    //the setter has to make sure they are big enough. There is no check here.
    void SetImageBuffers(float * const keyValues, 
                         char * const distances,
                         unsigned int * const intTempbuffer);

    //sets the process parameters
    void SetParameters(const unsigned int divider,       // size of tiles for background value finding (== height / divider), 
                       const float threshold,            // lowest value of background. all below is foreground by definition
                       const float autoThresholdadjust,  // corrects the automatically found threshold
                       const unsigned int medianFilterRadius, // 0 means nothing
                       const bool simpleThreshold,
                       const KeyValueCalculatorParams& keyerType);   // corrects the automatically found threshold
  
    
    //pre process the image
    //keyValues will be filled
    //distances will be filled (EK_PIXEL_FG_BACKGROUND == background, EK_PIXEL_NOT_PROCESSED == foreground) 
    //
    // INPUT:  InImage - unchanged
    // OUTPUT: KeyValues, Distances with applied threshold
    void ProcessImageForKeying(const image::TTImage* const inImage);

    //--------------------------------- test methods ---------------------------------

    //sets buffer for test between processing
    void SetTestOutImage(image::TTImage* const outImage);

    //writes test stuff to the outimage
    void TestImageResult_KeyValues(image::TTImage* const outImage);

    //writes test stuff to the outimage
    void TestImageResult_Distance(image::TTImage* const outImage);

    //writes values to console
    void TestPrint_BackgroundValues(const std::string& label, float * const backgroundValues, const unsigned int tilesHor, const unsigned int tilesVer);

  private:
    
    //--------------------------- private process methods ----------------------

  
    // Creates the abstract key value from the image.
    // For a simple (high-) luminance key its a black and white image of the image.
    // TODO: make channel mixing configurable in the future!
    //
    // INPUT:  InImage   - unchanged
    // OUTPUT: KeyValues 
    // TEMPORARELY USED: none
    void CalculateKeyValueFromInput();

    // - goes in tiles through the image and build the local histogramm
    // - guesses the real threshhold by analysing the histogramm
    // - smeares the threshold values by bicubic interpolation over the image
    // - applies the threshold and fills the distances buffer for further analysis
    //
    // INPUT:  KeyValues - unchanged
    // OUTPUT: Distances - set initially 
    // TEMPORARELY USED: none
    //
    void ApplyThresholdByHistogrammAnalysis();

    // HELP (used in ApplyThresholdByHistogrammAnalysis)
    // analyses the histogramm an finds the best mathing value for background value
    // (indices in histogramm)
    // return 0 if none can be detected
    unsigned int SearchForBackgroundBorderInHistogramm(const std::vector<unsigned int>& histVector,
                                                       const unsigned int threshHoldIndexInHistogramm);
    // HELP: used in ApplyThresholdByHistogrammAnalysis
    // applies the threshold simply by unsing the given threshold value
    // this is only neccessary if it couldn't be detected from the image
    void SetDistancesInitByThreshold();

    // HELP: used in ApplyThresholdByHistogrammAnalysis
    // interpolates given tile value by sourounding neightbours
    // returns interpolated value or 0 
    float InterpolateMissingBackgroudValueInTile(const unsigned int tileH, const unsigned int tileV, float * const backgroundValues);

    // HELP: used in ApplyThresholdByHistogrammAnalysis
    // applies the threshold by interpolation of the backgroundValues
    // determinded by histogramm analysis
    void SetDistancesInitByBackgroundValues(const float * const backgroundValues);

    // removes small areas and smoothes out selection
    // INPUT:  Distances - prefilled
    // OUTPUT: Distances - smoothed  
    void SmoothSelection();

    // HELP: Medianfiltering
    void MedianFilterDistances();

    // HELP: removes enklaves of background
    //       be careful! Background can be small, e.g. between arms. 
    void HandleEnclaves();


    //TEST
    void TestDrawHistogrammToTile(const std::vector<unsigned int>& histVector, 
                                  const unsigned int h, const unsigned int v, 
                                  const unsigned int tileW, const unsigned int tileH,
                                  const unsigned int highlightLow,
                                  const unsigned int highlightHigh,
                                  const bool valid);

    //---------- fields ----------

    //inner classes
    KeyValueCalculator KeyCalculator;
    
    //parameters
    unsigned int Divider = 1; 
    float Threshold = 0.9f;
    float AutoThresholdadjust = 0.0f;
    unsigned int MedianFilterRadius = 0;
    bool SimpleThreshold = false;

    //memory buffers for processing
    float * KeyValues = nullptr;
    char * Distances = nullptr;
    unsigned int * IntTempbuffer = nullptr;

    //process values
    const image::TTImage* ImageIn = nullptr;
    unsigned int Width = 0;
    unsigned int Height = 0;
    image::TTImage* TestImageOut = nullptr;

};

} //end of namespace imgproc

#endif
