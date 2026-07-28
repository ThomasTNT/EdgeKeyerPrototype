#ifndef IMGPROC_BACKLIGHTEDGEPRPCESSOR_H
#define IMGPROC_BACKLIGHTEDGEPRPCESSOR_H

#include "TTImage.h"

#include "EdgeKeyerConstants.h"
#include "EdgeKeyerProcessUtils.h"

namespace imgproc{

//******************************************************************************
//*                          BacklightEdgeProcessor                            *
//*                                                                            *
//*     handles the simulated backlight (or shadow if dark) for keying         
//*                                                                            *
//*     creates an alpha mask for further processing e.g. in After Effects     *
//*                                                                            *
//* created new 30.10.2014 by TNT                                              *
//******************************************************************************

class BacklightRampParams{
  public:
    //constructor
    BacklightRampParams(){};

};


class BacklightEdgeProcessorParams{

  public:

    //constructor for initialisation
    //maybe for gui later
    BacklightEdgeProcessorParams()
    {};

    //general user stuff
    BacklightRampParams BacklightParams;

    //fine tuning user stuff


    //"expert mode" user stuff, process adjustment

    //boaders between alpha ramp is defined
    float LowerAlpha = 0.01f;
    float HigherAlpha = 0.99f;

};


class BacklightRampBuilder{
  public:

    //constructor
    BacklightRampBuilder();

    //destructor
    ~BacklightRampBuilder();

    //sets the current parameters
    void SetParameters(const BacklightRampParams& params);

    //actual calculation metheod
    float GetBacklightIntensity(const float halfWidth, const int position);

  private:

    BacklightRampParams Params;

};

//some flags for flag map
const unsigned int BACKLIGHTPROC_NOFLAGS = 0;
const unsigned int BACKLIGHTPROC_FLAG_INSIDE = 0x01;
const unsigned int BACKLIGHTPROC_FLAG_HASHIGHERNEIGHTBOURS = 0x02;
const unsigned int BACKLIGHTPROC_FLAG_PROCESSED = 0x80;


class BacklightEdgeProcessor{

  public:

    //------------------- construction and initialisation ----------------------

    //constructor, does only init the member variables
    //memory management is done by special functions
    BacklightEdgeProcessor();

    //destructor - do we need it?  
    ~BacklightEdgeProcessor();

    //sets the maximum ramp length
    //more than EK_PARAM_RAMPLENGTH_MAX does not make any sense 
    void SetMaxRampLength(const unsigned int maxRampLength);

    //sets the maximum image dimensions (for memory allocation)
    //larger values than 3 for maxChannels causes crash
    void SetMaxImageDimensions(const unsigned int maxWidth, const unsigned int maxHeight, const unsigned int maxChannels);

    //sets the config values
    //IMPORTANT: after setting the parameters it may me necessary to reallocate the used memory
    //           After setting parameter call GetProcessBufferSize() and reallocate memory if size has changed.
    //           Call in any case SetProcessBuffers() again to trigger memory reorganisation if the behaviour
    //           Of underlaying process classes have changed!
    void SetParameters(const BacklightEdgeProcessorParams& params);

    //returns the size of the process buffer in bytes
    //SetMaxImageDimensions has to be called first 
    size_t GetProcessBufferSize();

    //sets internal buffers from outside
    void SetProcessBuffers(char * const procBuffer, const size_t procBufferSize);

    //-------------------------------- process ---------------------------------

    //main method to process image
    //it returns an alpha mask
    //the memory must by provided from outside
    void CalcBacklightMask(const image::TTImage* inImage, image::TTImage* outImage);


    //--------------------------------- test methods ---------------------------------

    //writes test stuff to the outimage
    void TestImageResult_Distance(image::TTImage* const outImage);
    void TestImageResult_MaxPoints(image::TTImage* const outImage);
    void TestImageResult_Directions(image::TTImage* const outImage);
    void TestImageResult_RampWidths(image::TTImage* const outImage);

  private:

    //private methods

    
    // INPUT:  InImage
    // OUTPUT: Distances - prefilled 
    //         Flags - prefilled
    // TEMPORARELY USED: none
    void SetDistancesInitially();


    // INPUT:  Distances - prefilled with threshold
    // OUTPUT: Distances - with foreground distances
    //         lags - with inside flag and neightbour flag
    // TEMPORARELY USED: none
    void CalcDistances();

    void ResetPredecessors();

    // INPUT:  Distances
    //         Predecessors - reseted
    // OUTPUT: Directions
    //         Predecessors - prefilled
    // TEMPORARELY USED: none
    void CalculateDirections();
    void CalcDirectionFromBoth(const unsigned int x, const unsigned int y, int& directionX, int& directionY);
    void FindDirectionsOfUndefDirPixel(const unsigned int x, const unsigned int y);
    unsigned int GetAverageDirectionOfSurrounding(const unsigned int x, const unsigned int y, const int rPre);
    unsigned int SearchPredecessorsInDirection(const unsigned int x,
                                               const unsigned int y,
                                               const int rPre,
                                               const unsigned int averageDirection);
    void SearchBestPointingPredessorAndTakeThisDirection(const unsigned int x, const unsigned int y, const int rPre);

    // INPUT:  Distances
    //         Directions
    //         Predecessors - prefilled 
    // OUTPUT: Predecessors - completed
    void SetPredecessors();
    unsigned int SetPredecessorsByDirectionForOnePixel(const unsigned int x,
                                                       const unsigned int y,
                                                       const int rPre,
                                                       const unsigned char direction);
    void ResetRampWidthsAndCounter();

    //INPUT:  Distances
    //        Directions
    //        Predecessors ???
    //OUTPUT: RampWidths
    //        Counters
    void SetRampWidths();
    void SetRampWidthsOnePixelRecursively(const unsigned int x, const unsigned int y, const unsigned r, const unsigned int roundId);


    // INPUT:  Distances
    //         Flags
    // OUTPUT: ImageOut
    void RenderBacklights();


    //-------------------------------------------------- fields ---------------------------------

    //inner class for ramp rendering
    BacklightRampBuilder BacklightRamp;

    //processing parameters
    BacklightEdgeProcessorParams Params;

    

    //subclasses for processing that do the work
   

    //maximum values needed for memory allocation
    unsigned int MaxWidth;
    unsigned int MaxHeight;
    unsigned int MaxChannels;
    unsigned int MaxRampLength;

    //actual image values
    unsigned int Width;
    unsigned int Height;
    unsigned int ColorChannels;

    //------------- image buffers from outside ----------

    //reference to the image input buffer
    const image::TTImage* ImageIn;

    //reference to the image out buffer
    image::TTImage* ImageOut;

    //------------------ process buffers ------------------

    //process buffers
    unsigned char * Distances;
    unsigned char * Directions;
    unsigned int  * Predecessors;
    unsigned int  * RampWidths;
    unsigned char * Flags;
    unsigned int  * Counters;
    unsigned int  * RoundItentifier;


    //process values
    unsigned int MaxDistance;

  };

} //end of namespace imgproc

#endif
