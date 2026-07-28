#ifndef IMGPROC_EDGEKEYER_H
#define IMGPROC_EDGEKEYER_H

#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <limits>

#include "TTImage.h"
#include "EdgeKeyerConstants.h"
#include "KeyImagePreperator.h"
#include "KeyGeometricAnalyser.h"
#include "BackgroundValueCollector.h"
#include "GradientKeyRenderer.h"

namespace imgproc{

//******************************************************************************
//*                                 EdgeKeyer                                  *
//*                                                                            *
//*                 keyer for edge detection (luminance) keying                *
//*                                                                            * 
//* It would be possible to extend it to chroma key.                           *
//*                                                                            *
//* This is the main class for coordinatin. The actual work is done in         *
//* separate classes. Memory is used globally.                                 *
//* Not thread safe at the moment.                                             *                     
//*                                                                            *
//* created new 17.1.2014 by TNT                                               *
//******************************************************************************

class EdgeKeyerParams{
  public:

    //general user stuff
    KeyValueCalculatorParams KeyerParams;
    float Threshold = 0.9f; 
    bool SimpleThreshold = false;
    float AutoThresholdadjust = 0.0f;  //tweaking of automatically found threshold
    
    //fine tuning user stuff
    unsigned int MedianFilterSize = 0; //for median filter of prefilled distances
    float Sharpness = static_cast<float>(EK_PARAM_RAMPLENGTH_DEFAULT);  //used to guess egdes if nothing was found
    float InnerTransparancyThreshold = 0.5f; //for slopes, complicated egdes and inner transparency, tolerance to thread it as transparent
    float ForegroundBydefinition = 0.6f; //when nothing could be detected this value defines foreground than

    float SmallDetailsSize = 1;
    float SmallDetailsSizeTolerance = 3;
    float SmallDetailsTransparency = 0.0f;

    float DesaturationDarkerFactor = 1.0f;


    //"expert mode" user stuff, process adjustment
    unsigned int AutoThresholdDivider = 7; //tiles to determine autothreshold
    unsigned int Rampwidth = EK_PARAM_RAMPLENGTH_DEFAULT; //rampwidth
};

enum EdgeKeyResult {
  KEYRESULT_KEYED_IMAGE,
  KEYRESULT_THRESHOLD,
  KEYRESULT_KEYVALUE,
  KEYRESULT_HISTOGRAMME,
  KEYRESULT_DISTANCES,
  KEYRESULT_DIRECTIONS,
  KEYRESULT_BACKGROUNDVALUES,
  KEYRESULT_FOREGROUNDVALUES,
  KEYRESULT_FOREGROUNDVALUESDESAT
};

class EdgeKeyer{
  

  public:
  
    //------------------- construction and initialisation ----------------------

    //constructor, does only init the member variables
    //memory management is done by special functions
    EdgeKeyer();

    //destructor - do we need it?  
    ~EdgeKeyer();

    //sets the maximum ramp length
    //max is EK_PARAM_RAMPLENGTH_MAX
    //deault is EK_PARAM_RAMPLENGTH_DEFAULT
    //keep it small for fast processing and less memory usage
    void SetMaxRampLength(const unsigned int maxRampLength);

    //sets the maximum image dimensions (for memory allocation)
    //larger values than 3 for maxChannels causes crash
    void SetMaxImageDimensions(const unsigned int maxWidth, const unsigned int maxHeight, const unsigned int maxChannels);

    //sets the config values
    //IMPORTANT: after setting the parameters it may me necessary to reallocate the used memory
    //           After setting parameter call GetProcessBufferSize() and reallocate memory if size has changed.
    //           Call in any case SetProcessBuffers() again to trigger memory reorganisation if the behaviour
    //           Of underlaying process classes have changed!
    void SetParameters(const EdgeKeyerParams& params);

    //returns the size of the process buffer in bytes
    //SetMaxImageDimensions has to be called first 
    size_t GetProcessBufferSize();

    //sets internal buffers from outside
    void SetProcessBuffers(char * const procBuffer, const size_t procBufferSize);

    //-------------------------------- process ---------------------------------

    //main method to process image
    //it returns corrected image and an alpha mask
    //the memory must by provided from outside
    void KeyImage(const image::TTImage* inImage,
                  image::TTImage* outImage,
                  image::TTImage* alphaImage,  //seperately, if outImage has alpha channel, then its the same there
                  const EdgeKeyResult keyresult);

  private:

    //processing parameters
    EdgeKeyerParams Params;

    //subclasses for processing that do the work
    KeyImagePreparator Preparator;
    KeyGeometricAnalyser Analyser;
    BackgroundValueCollector BackgroundCollector;
    GradientKeyRenderer GradientRenderer;

    //maximum values needed for memory allocation
    unsigned int MaxWidth = 0;
    unsigned int MaxHeight = 0;
    unsigned int MaxChannels = 0;
    unsigned int MaxRampLength = 0;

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

    //------------------ process buffers ------------------

    //process buffers
    float         * KeyValues = nullptr;   //MaxWidth * MaxHeight
    char          * Distances = nullptr;   //MaxWidth * MaxHeight
    unsigned char * PixelTypes = nullptr;   //MaxWidth * MaxHeight
    unsigned char * Directions = nullptr;   //MaxWidth * MaxHeight
    unsigned int  * Predecessors = nullptr;   //MaxWidth * MaxHeight * (EK_PIXEL_MAXPREDESSORS + 1)
    unsigned int  * Successors = nullptr;   //MaxWidth * MaxHeight * (EK_PIXEL_MAXSUCCESSORS + 1)
    unsigned int  * BorderDirections = nullptr;   //MaxWidth * MaxHeight * 2
    image::t_proc * BackgroundValues = nullptr;   //MaxWidth * MaxHeight * ColorChannels
    float         * ForegroundValues = nullptr;   //MaxWidth * MaxHeight
    float         * ForegroundValuesDesat = nullptr;   //MaxWidth * MaxHeight
    image::t_proc * RenderImage = nullptr;
    float         * RampKeyValues = nullptr;   //MaxWidth * MaxHeight * (Params.Rampwidth * 2) 

    float         * FloatTempBuffer = nullptr;   //MaxWidth * MaxHeight * ColorChannels
    unsigned int  * IntTempBuffer = nullptr;    //MaxWidth * MaxHeight
    unsigned int  * IntTempBuffer2 = nullptr;    //MaxWidth * MaxHeight
};

} //end of namespace imgproc

#endif
