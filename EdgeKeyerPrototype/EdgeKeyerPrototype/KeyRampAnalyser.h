#ifndef IMGPROC_KEYRAMPANALYSER_H
#define IMGPROC_KEYRAMPANALYSER_H

#include <iostream>
#include <cmath>

namespace imgproc{


//******************************************************************************
//*                              KeyRampAnalyser                               *
//*                                                                            *
//* class encapsulating all edge processing, like analysing and keying itself  *
//*                                                                            *
//* created 20.02.2014 by TNT                                                  *
//******************************************************************************

  enum KeyAnalyserRampType{
KEYANALYSER_RAMP_TYPE_NONE = 0,         //nothing detected 
    KEYANALYSER_RAMP_TYPE_FIRST_FULL = 1,   //simple slope, one egde, all behind is fully foreground
    KEYANALYSER_RAMP_TYPE_BREAK = 2,        //simple slope, but no edge could be detected, set hard break
    KEYANALYSER_RAMP_TYPE_TRANSMONOTON = 3, //still not really foreground, but monotonously falling
    KEYANALYSER_RAMP_TYPE_DOUBLE_INNER_HIGHER = 10,
    KEYANALYSER_RAMP_TYPE_DOUBLE_INNER_LOWER = 11,

    KEYANALYSER_RAMP_TYPE_HEM_SIMPLE = 20,
    KEYANALYSER_RAMP_TYPE_BACKRAMP = 99};  //background ramp (no specific type her)

//struct for analysed values
class KeyAnalyserRampValues{

  public:

    KeyAnalyserRampType RampType;

    unsigned int ForegroundIndex;
    float ForegroundValue;
    float ForegroundSignificance;

    float MinAfterForegroundValue;
    unsigned int MinAfterForegroundIndex;

    unsigned int ForegroundIndexOther;
    float ForegroundValueOther;
    float ForegroundSignificanceOther;

    float BlendFactor; 

    unsigned int RampLength; 

    void Clear(){
      RampType = KEYANALYSER_RAMP_TYPE_NONE;

      ForegroundIndex = 0;
      ForegroundValue = 0.0f;
      ForegroundSignificance = 0.0f;

      MinAfterForegroundValue = 0.0f;
      MinAfterForegroundIndex = 0;

      ForegroundIndexOther = 0;
      ForegroundValueOther = 0.0f;
      ForegroundSignificanceOther = 0.0f;
    };
};

//some constants for processing

//general
const float NOISE_THRESHOLD = 0.1f;

//for slope end (foreground egde) detection
//If a slope falls below RAMP_END_SLOPE_FLATNESS_MIN compared to maximum slope it is detected as such.

const float RAMP_END_SLOPE_FLATNESS_MIN = 0.5f;   //-> minimum significance for slope end
const float RAMP_END_SLOPE_FLATNESS_MAX = 0.3f;   //-> maximum significance for slope end
const float RAMP_END_SLOPE_FLATNESS_WORST = 0.8f; //used when nothing could be detected as a bail out to recognize *something*

//to detect and handle inner transparency
//Note: the quotient is lower when more transparent. So max is lower than min
const float RAMP_INNER_TRANSPARENCY_MIN = 0.5f;
const float RAMP_INNER_TRANSPARENCY_MAX = 0.2f;

//to detect and handle second edges
//Note: the quotient is lower when second egde is darker than first
//      so even here the maximum valu is lower
const float RAMP_INNER_SECONDEDGE_MIN = 0.8f;
const float RAMP_INNER_SECONDEDGE_MAX = 0.5f;

//if higher than this value we look for a better forground anyway
const float RAMP_FOREGROUND_ACCEPTABLE_VALUE = 0.55f;

class KeyRampAnalyser{
  
  public:

    //constructor
    KeyRampAnalyser();

    //destructor
    ~KeyRampAnalyser();

    //init
    void Init(const unsigned int maxRampLength);

    //sets the params
    void SetParams(const float sharpness,
                   const float innerTransparencyThreshold,
                   const float foregroundValue);


    // analyses the ramp 
    // and build the ramp key values for keying
    //
    // NOTE: at the moment its not thread safe
    // for multithreading you need an new instance
    KeyAnalyserRampValues Analyse(const float * const rampValues, 
                                  const unsigned int rampLength);


    //analyse 
   /* EdgeAnalyserRampValues AnalyseHem(const float * const rampValues, 
                                      const unsigned int rampLength, 
                                      const float globalRampMinValue,
                                      const unsigned int globalRampMinValueIndex);*/
  private:


    //-------------------------- private methods --------------------------

    // analyses the ramp 
    // and writes extracted values into the internal buffers
    // NOTE: at the moment its not thread safe
    // for multithreading you need an new instance
    void AnalyseRamp(const float * const rampValues, const unsigned int rampLength);

    // interprets the analyse result and gets how to blend the current ramp
    // returns the result for later use
    // 
    // NOTE: at the moment its not thread safe
    // for multithreading you need an new instance
    imgproc::KeyAnalyserRampValues InterpretRamp();

    //--------------------------- util and test methods --------------------------


    //clears all buffers
    void Clear();
 
    void TestPrint_Ramp(const float * const rampKeyValues, const unsigned int length);

    //---------------------------- fields ------------------------------

    //init values
    unsigned int MaxRampLength = 0;

    //paramters
    float Sharpness = 3.0f;
    float InnerTransparencyThreshold = 0.9f;
    float ForegroundValueByDefinition = 0.5f;

    //temporare buffers and values
    unsigned int RampLength = 0;
    const float * RampValues = nullptr;

    float GlobalRampMinValue = 0.0f;
    unsigned int GlobalRampMinIndex = 0; 
    float GlobalRampMaxValue = 0.0f;
    unsigned int GlobalRampMaxIndex = 0;

    unsigned int * ForegroundIndices = nullptr;
    float * ForegroundValues = nullptr;
    float * ForegroundSignificance = nullptr;
    unsigned int ForegroundNumber = 0;

    unsigned int * MinAfterForegroundIndices = nullptr;
    float * MinAfterForegroundValues = nullptr;

    unsigned int * MaximumIndices = nullptr;
    float * MaximumValues = nullptr;
    float * MaximumSignificance = nullptr;
    unsigned int MaximumNumber = 0;

    float MinSlopeRatioAfterMaxslope = 1.0f;
    unsigned int MinSlopeRatioAfterMaxslopeIndex = 0;
    float MinSlopeRatioAfterMaxslopeValue = 0.0f;

    //ramp type statistic for development
  public:
    void Stat_TestPrint();
  private:  
    unsigned int Stat_All = 0;
    unsigned int Stat_SimpleType = 0;
    unsigned int Stat_HardBreakType = 0;
    unsigned int Stat_TransparentType = 0;
    unsigned int Stat_TwoSlopeInnerHigherType = 0;
    unsigned int Stat_TwoSlopeInnerLowerType = 0;
    unsigned int Stat_NoSlopeType = 0;
    unsigned int Stat_MultiSlopeType = 0;
    unsigned int Stat_Other = 0;

};


} //end of namespace imgproc

#endif
