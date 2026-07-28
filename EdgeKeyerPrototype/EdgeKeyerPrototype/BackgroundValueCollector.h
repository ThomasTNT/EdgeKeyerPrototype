#ifndef IMGPROC_BACKGGROUNDVALUECOLLECTOR_H
#define IMGPROC_BACKGGROUNDVALUECOLLECTOR_H

#include "TTImage.h"

#include "EdgeKeyerConstants.h"
#include "KeyValueCalculator.h"
#include "EdgeKeyerProcessUtils.h"

namespace imgproc{

//******************************************************************************
//*                          BackgroundValueCollector                          *
//*                                                                            *
//*                 looks for the actual background value to use               *
//*                                                                            * 
//*                                                                        *
//*                                                                            *
//* created new 10.2.2014 by TNT                                               *
//******************************************************************************

//this constants may be configured values later

class BackgroundValueCollector{
  

  public:
  
    //------------------- construction and initialisation ----------------------

    //constructor, does only init the member variables
    //memory management is done by special functions
    BackgroundValueCollector();

    //destructor - do we need it?  
    ~BackgroundValueCollector();

    //sets the memories
    //the setter has to make sure they are big enough. There is no check here.
    void SetImageBuffers(image::t_proc  * const backgroundValues,
                         unsigned int * const procCounter, 
                         const unsigned char * const pixelTypes,
                         const char * const distances,
                         const unsigned char * const directions,
                         const unsigned int * const predecessors);

    //sets the process parameters
    void SetParameters(const unsigned int rampWidth,     // width of the stripe to analyse
                       const KeyValueCalculatorParams& keyerParams);

    // gets the background values
    //
    // INPUT:  InImage - unchanged
    //         Distances - unchanged
    //         Directions - unchanged
    //         PixelTypes - unchanged
    // OUTPUT: BackgroundValues
    //         
    // TEMP:   ProcCounter;
    void CollectBackgroundValues(const image::TTImage* const inImage, const unsigned int w, const unsigned int h);

    //--------------------------------- test methods ---------------------------------

    //sets buffer for test between processing
    void SetTestOutImage(image::TTImage* const outImage);

    //writes test stuff to the outimage
    void TestImageResult_Background(image::TTImage* const outImage);


  private:
    
    //--------------------------- private process methods ----------------------

    // prefilles the backgoundvalus and resets the process counters
    //
    // INPUT:  PixelTypes - unchanged
    // OUTPUT: BackgroundValues - prefilled
    //         ProcCounter - set to 0
    void PrefillBackgroundValueAndZeroCounter();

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
    void CollectBackgroundFromOutsideToInside();

    // HELP:
    // read background value for one pixel in the sequence form unique background to border
    // by following the directions "gradient"
    void GetGradientBackgroundColorForOnePixel(const unsigned int x, const unsigned int y, const int rCurr);

    // HELP: 
    // reads a value by quasi gauss weighted surrounding pixels
    void ReadBackgroundColorAtOnePixelAndPeriphery(const unsigned int x, 
                                                   const unsigned int y, 
                                                   const int r, 
                                                   float& R, 
                                                   float& G, 
                                                   float& B);
    // HELP:
    // Reads the background color from predecessors.
    // Returns number of actual real predecessors. If this is 0
    // this value could not be read an you have to try an other
    // strategy.
    unsigned int ReadBackgroundColorFromPredecessors(const unsigned int x, 
                                                     const unsigned int y,
                                                     const int rPre,
                                                     float& Rbpre,
                                                     float& Gbpre,
                                                     float& Bbpre);

   

    //---------- fields ----------

    //inner classes
    KeyValueCalculator KeyCalculator;

    //parameters
    unsigned int RampWidth;

    //memory buffers for processing
    image::t_proc * BackgroundValues;
    unsigned int * ProcCounter;
    const unsigned char * PixelTypes;
    const char * Distances;
    const unsigned char * Directions;
    const unsigned int * Predecessors;

    //process values
    const image::TTImage* ImageIn;
    unsigned int Width;
    unsigned int Height;
    image::TTImage* TestImageOut;

};

} //end of namespace imgproc

#endif
