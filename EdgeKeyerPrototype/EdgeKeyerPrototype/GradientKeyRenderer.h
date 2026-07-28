#ifndef IMGPROC_GRADIENTKEYRENDERER_H
#define IMGPROC_GRADIENTKEYRENDERER_H

#include "TTImage.h"

#include "EdgeKeyerConstants.h"
#include "EdgeKeyerProcessUtils.h"
#include "KeyValueCalculator.h"
#include "KeyRampAnalyser.h"

namespace imgproc{

//******************************************************************************
//*                            GradientKeyRenderer                             *
//*                                                                            *
//* Implementation of key image renderering where the ramps were processed     *
//* by going through the "gradient" (means distances) from outside to inside.  *
//* And additionally into the background ramp to get smoother egdes.           *
//*                                                                            *
//* created new 16.2.2014 by TNT                                               *
//******************************************************************************

//this constants may be configured values later

class GradientKeyRenderer{
  

  public:
  
    //------------------- construction and initialisation ----------------------

    //constructor, does only init the member variables
    //memory management is done by special functions
    GradientKeyRenderer();

    //destructor - do we need it?  
    ~GradientKeyRenderer();

    //sets the memories
    //the setter has to make sure they are big enough. There is no check here.
    void SetImageBuffers(const float * const keyValues,
                         const image::t_proc * const backgroundValues, 
                         float * const foregroundValues, 
                         float * const foregroundValuesDesat,
                         float * const tempBuffer, 
                         image::t_proc * const renderImage,
                         unsigned int * const procCounter, 
                         unsigned int * const roundIndex,
                         const unsigned char * const pixelTypes,
                         const char * const distances,
                         const unsigned char * const directions,
                         const unsigned int * const predecessors,
                         unsigned int * const successors,
                         const unsigned int * const borderDirections,
                         float * const rampKeyValues);

    //sets the process parameters
    void SetParameters(const unsigned int rampWidth,     // width of the stripe to analyse
                       const KeyValueCalculatorParams& keyerParams,
                       const float sharpness,
                       const float innerTransparencyThreshold,
                       const float foregroundBydefinition,
                       const float desaturationDarkerFactor,
                       const float smallDetailsSize,
                       const float smallDetailsSizeTolerance,
                       const float smallDetailsTransparency);

    // keys the image
    //
    // INPUT:  InImage - unchanged
    //         Distances - unchanged
    //         Directions - unchanged
    //         PixelTypes - unchanged
    // OUTPUT: imageOut 
    //         alphaOut
    //         
    // TEMP:   ProcCounter,
    //         RampKeyValues
    void KeyImage(const image::TTImage* const inImage,
                  image::TTImage* const imageOut,
                  image::TTImage* const alphaOut,
                  const unsigned int w, 
                  const unsigned int h, 
                  const unsigned int channels);

    //--------------------------------- test methods ---------------------------------

    //sets buffer for test between processing
    void SetTestOutImage(image::TTImage* const outImage);

    //writes test stuff to the outimage
    void TestImageResult_RampKeyValues(image::TTImage* const outImage, const unsigned int rCheck);
    void TestImageResult_ForegroundValues(image::TTImage* const outImage);
    void TestImageResult_ForegroundValuesDesat(image::TTImage* const outImage);

  private:
    
    //--------------------------- private process methods ----------------------

    // collects the key values over the ramp
    //
    // INPUT:  KeyValues - unchanged
    //         Distances - unchanged
    //         PixelTypes - unchanged
    //         Predecessors - unchanged
    //
    // OUTPUT: RampKeyValues 
    void CollectKeyValues();

    // HELP
    // reads the ramp values from the predecessor and sums them 
    void ReadRampValuesOnePixel(const unsigned int x, const unsigned int y, const unsigned int rCurr);
  
    // reads the ramp values from given position and weighted peripheriy
    // NOTE: rPre is at least 0! So its unsigned 
    void ReadKeyValuesAndAddToTemp(const unsigned int x, const unsigned int y, const unsigned int rPre, float * const tempRamp);

    //-----------------------------------------------------------------------

    // resets the render buffers
    //
    // OUTPUT: RenderImage - zeroed
    //         ProcCounter - zeroed
    void ResetRenderBuffers();

    // analyses and renders all normal foreground ramps to the renderimage
    //
    // INPUT:  KeyValues - unchanged
    //         BackgroundValues - unchanged
    //         Distances - unchanged
    //         Directions - unchanged
    //         Predecessors - unchanged
    //         PixelTypes - unchanged
    //         RampKeyValue  - unchanged
    // 
    // OUTPUT: RenderImage 
    //         ProcCounter
    void CalcForegroundValuesInForegroundRamp();

    // completes the ramp by findig new successors
    // and build a longer ramp
    unsigned int CompleteRampForPixelWithoutSucessors(const unsigned int x, const unsigned int y, const unsigned int r);

    // searches for the best successors. Means which direction points best to us. 
    // see: KeyGeometricAnalyser::SearchBestPointingPredessorAndTakeThisDirection
    bool SearchBestPointingSuccessor(const unsigned int x, const unsigned int y, const int r, unsigned int &xs, unsigned int &ys);

    // recursively build new ramp
    unsigned int  CompleteOrphanRamp(const unsigned int x, const unsigned int y,
                                     const unsigned int xs, const unsigned int ys,
                                     const unsigned int r);

    unsigned int CompleteOrphanRampRecursively(const unsigned int x, const unsigned int y,
                                               const unsigned int xs, const unsigned int ys,
                                               const unsigned int ro,
                                               const unsigned int pos,
                                               unsigned int * const sums,
                                               const unsigned int roundIndex);


    // build the ramp from this pixel
    // analyses it and creates the ramp blending informations
    KeyAnalyserRampValues AnalyseRampFromPixel(const unsigned int x, const unsigned int y, const unsigned int r);

    //gets the foregraound values for the ramp
    //they will be added and ProcCounter will be increased
    void CalculateForegroundValuesForRampRecursively(const unsigned int x, 
                                                     const unsigned int y, 
                                                     const KeyAnalyserRampValues& rampHandlingValues, 
                                                     float LvToUse,
                                                     const unsigned int roundIndex);

    //estimate the foreground value for this pixel
    //LvToUse will be updated when we are reaching the corresponding pixel
    float CalcForegroundValueOnePixelInRamp(const unsigned int x, const unsigned int y, const KeyAnalyserRampValues& rampHandlingValues, const float LvToUse);

    //makes smaller details transparent
    float ApplyCorrectionForSmallDetails(const float Lv, const float Lb, const unsigned int rampLength);

    // adds the foreground values for the background ramp
    //
    // INPUT:  ForegroundValues 
    //         ForegroundValuesDesat
    //         ProcCounter
    //
    // OUTPUT: ForegroundValues 
    //         ForegroundValuesDesat
    //         ProcCounter
    void SetForegroundValuesInBackgroundRamp();

    void GetForgroundValuesForBackgroundPixel(const unsigned int x, const unsigned int y, const int r);

    // blurs the foreground values intelligently (true) or simply sets Foreground correctly (false)
    //
    // INPUT:  ForegroundValues 
    //         ForegroundValuesDesat
    //         ProcCounter
    //
    // OUTPUT: ForegroundValues 
    //         ForegroundValuesDesat
    //
    // TEMP:   TempBuffer
    void SmoothForegroundValues(const bool smooth);

    //smoothes foreground values
    void SmoothForegroundValuesEdge();

    //smoothes foreground values for desaturation
    void SmoothForegroundValuesDesat();


    // write all to the result buffer
    // pure foreground and background directly
    // ramps with averaging of preprocessed values
    //
    // INPUT:  InImage
    // 
    // OUTPUT: OutImage
    //         AlphaOut
    void WriteResultImage();

    // actual keying of one pixel
    // blends pixel, removes background and does further corrections
    void BlendPixel(const unsigned int x, const unsigned int y, image::t_proc &r, image::t_proc &g, image::t_proc &b, image::t_proc &a);


    //---------- fields ----------

    //inner classes
    KeyValueCalculator KeyCalculator;
    KeyRampAnalyser Analyser;

    //parameters
    unsigned int RampWidth = 0;
    float DesaturationDarkerFactor = 1.0f;
    float SmallDetailsSize = 1;
    float SmallDetailsSizeTolerance = 3;
    float SmallDetailsTransparency = 0.0f;

    //memory buffers for processing
    const float * KeyValues = nullptr;
    const image::t_proc * BackgroundValues = nullptr;
    float * ForegroundValues = nullptr;
    float * ForegroundValuesDesat = nullptr;
    image::t_proc * RenderImage = nullptr;
    float * TempBuffer = nullptr;
    unsigned int * ProcCounter = nullptr;
    unsigned int * RoundIndex = nullptr;
    const unsigned char * PixelTypes = nullptr;
    const char * Distances = nullptr;
    const unsigned char * Directions = nullptr;
    const unsigned int * Predecessors = nullptr;
    unsigned int * Successors = nullptr;
    const unsigned int * BorderDirections = nullptr;
    float * RampKeyValues = nullptr;

    //process values
    const image::TTImage* ImageIn = nullptr;
    image::TTImage*       ImageOut = nullptr;
    image::TTImage*       AlphaOut = nullptr;
    unsigned int Width = 0;
    unsigned int Height = 0;
    unsigned int ColorChannels = 0;
    image::TTImage* TestImageOut = nullptr;


   

};

} //end of namespace imgproc

#endif
