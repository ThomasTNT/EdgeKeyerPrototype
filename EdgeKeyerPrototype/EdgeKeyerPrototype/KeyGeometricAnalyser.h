#ifndef IMGPROC_KEYGEOMETRICANALYSER_H
#define IMGPROC_KEYGEOMETRICANALYSER_H

#include <vector>
#include <cmath>

#include "EdgeKeyerConstants.h"
#include "TTImage.h"
#include "Histogramm.h"
#include "BicubicInterpolatorKeying.h"
#include "EdgeKeyerProcessUtils.h"

namespace imgproc{

//******************************************************************************
//*                           KeyGeometricAnalyser                             *
//*                                                                            *
//* Does all geometric analysation as preparation for value reading.           *
//* It does not read any pixel value itself.                                   *
//* It works only on the thresholded image.                                    *                     
//*                                                                            *
//*                                                                            *
//* created new 23.1.2014 by TNT                                               *
//******************************************************************************

//this constants may be configured values later


class KeyGeometricAnalyser{
  
  public:
  
    //------------------- construction and initialisation ----------------------

    //constructor, does only init the member variables
    //memory management is done by special functions
    KeyGeometricAnalyser();

    //destructor - do we need it?  
    ~KeyGeometricAnalyser();

    //sets the memories
    //the setter has to make sure they are big enough. There is no check here.
    void SetImageBuffers(char * const distances,
                         unsigned char * const pixelTypes,
                         unsigned char * const directions,
                         unsigned int * const predecessors,
                         unsigned int * const successors,
                         unsigned int * const borderDirections,
                         unsigned int * const tempDistances);

    //sets the process parameters
    void SetParameters(const unsigned int rampwidth     // width of the stripe to analyse
                       );  
    
    // analyses the geometrie of the blending ramps
    //
    // INPUT:  Distances with applied threshold
    // OUTPUT: Distances complete
    //         PixelTypes 
    //         Directions
    //         BorderDirections
    // 
    void AnalyseGeometry(const unsigned int w, const unsigned int h);

    //--------------------------------- test methods ---------------------------------

    //sets buffer for test between processing
    void SetTestOutImage(image::TTImage* const outImage);

    //writes test stuff to the outimage
    void TestImageResult_Distances(image::TTImage* const outImage);

    //writes test stuff to the outimage
    void TestImageResult_PixelTypes(image::TTImage* const outImage);

    //writes test stuff to the outimage
    void TestImageResult_Directions(image::TTImage* const outImage);

    //writes test stuff to the outimage
    void TestImageResult_Predessors(image::TTImage* const outImage);

    //writes test stuff to the outimage
    void TestImageResult_Successors(image::TTImage* const ImageOut);

  private:
    
    //--------------------------- private process methods ----------------------

    // Copies the thresholded distance map invers to temp buffer.
    //
    // INPUT:  Distances - prefilled with threshold (unchanged)
    // OUTPUT: TempDistances - with invers threshold values
    void CopyThresholdDistancesInversToTemp();

    // Calculates the background distances in the temp buffer.
    //
    // INPUT:  TempDistances - prefilled with threshold 
    // OUTPUT: TempDistances - with background distances
    void CalcBackgroundDistances();

    // Calculates the foreground distances.
    //
    // INPUT:  Distances - prefilled with threshold
    // OUTPUT: Distances - with foreground distances
    // TEMPORARELY USED: none
    void CalcForeGroundDistances();

    // Combines both distances maps into Distance buffer and prefills the PixelTypes. 
    //
    // INPUT:  Distances - with foreground distances
    //         TempDistances - with background distances (unchanged)
    // OUTPUT: Distances - completed
    //         PixelTypes - initially filled
    void CombineDistanceMapsAndPrefillPixelTypes();

    //------------------------------------

    // ResetPredecessors
    void ResetPredecessors();

    //-------------------------------------
    // Calculates the directions
    //
    // INPUT:  Distances
    //         Predecessors - reseted
    // OUTPUT: Directions
    //         Predecessors - prefilled
    // TEMPORARELY USED: none
    void CalculateDirections();

    // looks int the 8 sourounding pixel for those with value in ArrayMap 
    void CalcDirectionFromBoth(const unsigned int x, const unsigned int y, int& directionX, int& directionY);
    
    // tries to find a direction of pixel where it could be found in normal way
    // so we have to try other strategies for those pixel.
    // We now that there must be at least on predecessor. So we can definitely
    // find a direction (from the predecessors)
    void FindDirectionsOfUndefDirPixel(const unsigned int x, const unsigned int y);

    // Gets the average direction of the surrounding neightbours.
    // The idea is to find the second best directions.
    // But it can be this is not the best direction. E.g. on a hem.
    unsigned int GetAverageDirectionOfSurrounding(const unsigned int x, const unsigned int y, const int rPre);

    // returns the numbers of predecessors in the direction
    // it should be one, two or seldom three
    // sets sucessors as well 
    unsigned int SearchPredecessorsInDirection(const unsigned int x, 
                                               const unsigned int y, 
                                               const int rPre, 
                                               const unsigned int averageDirection);

    // searches for the best predessors. Means which direction points best to us. 
    void SearchBestPointingPredessorAndTakeThisDirection(const unsigned int x, const unsigned int y, const int rPre);

    //------------------------------------

    // sets the predessors in the ramps
    //
    // INPUT:  Distances
    //         Directions
    //         Predecessors - prefilled 
    // OUTPUT: Predecessors - completed
    //
    // TEMPORARELY USED: none
    //***********************************************************
    void SetPredecessors();

    // HELP:
    //
    // sets the predessors by direction for one pixel
    unsigned int SetPredecessorsByDirectionForOnePixel(const unsigned int x,
                                                       const unsigned int y,
                                                       const int rPre,
                                                       const unsigned char direction);

    //-----------------------------------------

    // searches for hems by looking around in radius distances
    //
    // INPUT:  Distances
    //         PixelTypes
    // OUTPUT: PixelTypes completed
    void SearchForegroundHemByRadius();

    // searches for hems by looking around in radius distances
    //
    // INPUT:  Distances
    //         PixelTypes
    // OUTPUT: PixelTypes completed
    void SearchBackgroundHemByRadius();

    // searches for hems by looking around in radius distances
    void SearchHemByRadius(const unsigned int x, const unsigned int y);

    // used in: SearchForegroundHemByRadius
    // implements the logic to decide if pixel is a hem pixel
    bool CheckIfHemPixel(const unsigned int r,
                         const unsigned int x,
                         const unsigned int y,
                         const unsigned int nearestSector,
                         const float dMinBySec[8],
                         const unsigned int xMinBySec[8],
                         const unsigned int yMinBySec[8]);

    // used in CheckIfHemPixel
    int CalcScalarProduct(const unsigned int x0, const unsigned int y0,
                          const unsigned int x1, const unsigned int y1,
                          const unsigned int x2, const unsigned int y2);
   
    //help method to set sucessors
    void AddSucessor(const unsigned int x, const unsigned int y, const unsigned int xs, const unsigned int ys);
    //------------------------------------



    //TEST
    void TestImageResult_DistancesBackInTemp();
    void TestImageResult_DistancesForeground();
    void TestImageResult_Hemskelleton();

    //---------- fields ----------

    //parameters
    unsigned int Rampwidth;


    //memory buffers for processing
    char          * Distances;
    unsigned char * PixelTypes;
    unsigned char * Directions;
    unsigned int  * Predecessors;
    unsigned int  * Successors;
    unsigned int  * BorderDirections;
    unsigned int  * TempDistances;

    //process values
    unsigned int Width;
    unsigned int Height;
    image::TTImage* TestImageOut;

};

} //end of namespace imgproc

#endif
