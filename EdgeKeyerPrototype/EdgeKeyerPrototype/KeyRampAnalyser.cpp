#include "KeyRampAnalyser.h"

//******************************************************************************
//*                              KeyRampAnalyser                               *
//*                                                                            *
//* class encapsulating all edge processing, like analysing and keying itself  *
//*                                                                            *
//* created 20.02.2014 by TNT                                                  *
//******************************************************************************

//************
// constructor
//************
imgproc::KeyRampAnalyser::KeyRampAnalyser()                                          
{
}

//***********
// destructor
//***********
imgproc::KeyRampAnalyser::~KeyRampAnalyser(){
  Clear();
}

//*******************
// Clear
//
// clears all buffers
//*******************
void imgproc::KeyRampAnalyser::Clear(){
  delete[] ForegroundIndices;
  delete[] ForegroundValues;
  delete[] ForegroundSignificance;
  delete[] MinAfterForegroundIndices;
  delete[] MinAfterForegroundValues;
  delete[] MaximumIndices;
  delete[] MaximumSignificance;
  delete[] MaximumValues; 
  ForegroundIndices = NULL;
  ForegroundValues = NULL;
  ForegroundSignificance = NULL;
  ForegroundNumber = 0;
  MinAfterForegroundIndices = NULL;
  MinAfterForegroundValues = NULL;
  MaximumIndices = NULL;
  MaximumValues = NULL;
  MaximumSignificance = NULL;
  MaximumNumber = 0;
}

//******
// Init
//******
void imgproc::KeyRampAnalyser::Init(const unsigned int maxRampLength){
  Clear();
  MaxRampLength = maxRampLength;
  ForegroundIndices         = new unsigned int[MaxRampLength];
  ForegroundSignificance    = new float[MaxRampLength];
  ForegroundValues          = new float[MaxRampLength];
  MinAfterForegroundIndices = new unsigned int[MaxRampLength];
  MinAfterForegroundValues  = new float[MaxRampLength];
  MaximumIndices            = new unsigned int[MaxRampLength];
  MaximumValues             = new float[MaxRampLength];
  MaximumSignificance       = new float[MaxRampLength];
}

//***********
// SetParams
//***********
void imgproc::KeyRampAnalyser::SetParams(const float sharpness,
                                         const float innerTransparencyThreshold,
                                         const float foregroundValue
                                      )
{
  Sharpness = sharpness;
  InnerTransparencyThreshold = innerTransparencyThreshold;
  ForegroundValueByDefinition = foregroundValue;
}

//********************************************
// Analyse 
//
// analyses the ramp 
// and build the ramp key values for keying
//
// NOTE: at the moment its not thread safe
// for multithreading you need an new instance
//********************************************
imgproc::KeyAnalyserRampValues imgproc::KeyRampAnalyser::Analyse(const float * const rampValues, 
                                                                 const unsigned int rampLength)
{
  AnalyseRamp(rampValues, rampLength);
  const KeyAnalyserRampValues rampKeyValues = InterpretRamp();
  return rampKeyValues;
}

//******************************************************
// AnalyseRamp
// 
// analyses the ramp 
// and writes extracted values into the internal buffers
// NOTE: at the moment its not thread safe
// for multithreading you need an new instance
//******************************************************
void imgproc::KeyRampAnalyser::AnalyseRamp(const float * const rampValues, const unsigned int rampLength){

  RampLength = rampLength;
  RampValues = rampValues;

  //get global minimum and maximum
  GlobalRampMinValue = 0.0f;
  GlobalRampMinIndex = 0;
  GlobalRampMaxValue = rampValues[0];
  GlobalRampMaxIndex = 0;
  for (unsigned int i = 1; i < rampLength; ++i){
    if (GlobalRampMinValue == 0.0f || rampValues[i] < GlobalRampMinValue){
      GlobalRampMinValue = rampValues[i];
      GlobalRampMinIndex = i;
    }
    if (rampValues[i] > GlobalRampMaxValue){
      GlobalRampMaxValue = rampValues[i];
      GlobalRampMaxIndex = i;
    }
  }

  float significance = 1.0f; //not really used at the moment
  float oldSignificance;

  float oldSlope = 0.0f;
  float currMaxSlope = 0.0f;
  unsigned int foregroundIndex = 0;
  const float globalDifference = 1.0f - GlobalRampMinValue;
  unsigned int lookFor = 0; //0 == foreground, 1 == better foreground, 2 == maximum
  MinSlopeRatioAfterMaxslope = 1.0f;
  MinSlopeRatioAfterMaxslopeIndex = 0;
  MinSlopeRatioAfterMaxslopeValue = 1.0f;

  //"vector" size
  ForegroundNumber = 0;
  MaximumNumber = 0;
  for (unsigned int i = 1; i < rampLength; ++i){
    const float currSlope = rampValues[i] - rampValues[i-1];

    //look for foreground
    if (lookFor == 0){
      if (currMaxSlope == 0.0 || currSlope < currMaxSlope){
        currMaxSlope = currSlope;
        MinSlopeRatioAfterMaxslope = 1.0f; //reset 
        MinSlopeRatioAfterMaxslopeIndex = 0;
        MinSlopeRatioAfterMaxslopeValue = rampValues[i];
      }
      const float currSlopeRatio = currSlope / currMaxSlope;

      //store the minimum anyway
      if (MinSlopeRatioAfterMaxslope == 1.0f || currSlopeRatio < MinSlopeRatioAfterMaxslope){
        MinSlopeRatioAfterMaxslope = currSlopeRatio;
        MinSlopeRatioAfterMaxslopeIndex = i;
        MinSlopeRatioAfterMaxslopeValue = rampValues[i];
      }

      if (       currSlopeRatio < RAMP_END_SLOPE_FLATNESS_MIN
           && (((rampValues[i] - GlobalRampMinValue) / (GlobalRampMaxValue - GlobalRampMinValue) ) < RAMP_FOREGROUND_ACCEPTABLE_VALUE) )
      {
        //yes we found a potential foreground
        //still falling raising?
        //if raising we found foreground 
        if (currSlope < 0.0){
          //still falling?
          foregroundIndex = i;
          lookFor = 1;
        }
        else{
          //rising (or euqual)
          foregroundIndex = i - 1;
          currMaxSlope = 0.0f;
          lookFor = 2;
        }
        if (currSlopeRatio <  RAMP_END_SLOPE_FLATNESS_MAX){
          significance = 1.0f;
        }
        else{
          significance = (RAMP_END_SLOPE_FLATNESS_MIN - currSlopeRatio) / (RAMP_END_SLOPE_FLATNESS_MIN - RAMP_END_SLOPE_FLATNESS_MAX);
        }
        ForegroundIndices[ForegroundNumber] = foregroundIndex;
        ForegroundValues[ForegroundNumber] = rampValues[foregroundIndex];
        ForegroundSignificance[ForegroundNumber] = significance;
        MinAfterForegroundIndices[ForegroundNumber] = foregroundIndex;
        MinAfterForegroundValues[ForegroundNumber] = ForegroundValues[ForegroundNumber];
        //when we definitely found a foreground 
        //then we increase ForegroundNumber
        //else we're sill looking for a better one
        //Unless we are at the end. 
        if (lookFor == 2 || i == (rampLength - 1)){
          ++ForegroundNumber;
        }
      }
    }
    //look for better foreground
    else if (lookFor == 1){
      const float currSlopeRatio = currSlope / currMaxSlope;

      //store the minimum anyway
      if (MinSlopeRatioAfterMaxslope == 1.0f || currSlopeRatio < MinSlopeRatioAfterMaxslope){
        MinSlopeRatioAfterMaxslope = currSlopeRatio;
        MinSlopeRatioAfterMaxslopeIndex = i;
        MinSlopeRatioAfterMaxslopeValue = rampValues[i];
      }

      if (currSlopeRatio > 0.0f && currSlopeRatio < (oldSlope / currMaxSlope)){
        //yes, its even better
        if (currSlope < 0.0){
          //still falling?
          foregroundIndex = i;
          lookFor = 1;
        }
        else{
          //rising
          foregroundIndex = i - 1;
          currMaxSlope = 0.0f;
          //-> we found best position
          lookFor = 2;
        }
        if (currSlopeRatio <  RAMP_END_SLOPE_FLATNESS_MAX){
          significance = 1.0f;
        }
        else{
          significance = (RAMP_END_SLOPE_FLATNESS_MIN - currSlopeRatio) / (RAMP_END_SLOPE_FLATNESS_MIN - RAMP_END_SLOPE_FLATNESS_MAX);
        }
        ForegroundIndices[ForegroundNumber] = foregroundIndex;
        ForegroundValues[ForegroundNumber] = rampValues[foregroundIndex];
        ForegroundSignificance[ForegroundNumber] = significance;
        MinAfterForegroundIndices[ForegroundNumber] = foregroundIndex;
        MinAfterForegroundValues[ForegroundNumber] = ForegroundValues[ForegroundNumber];
        
        if (significance >= 1.0f){
          //-> we found not the best, but good enough position
          lookFor = 2;
        }
        //when we definitely found a foreground 
        //then we increase ForegroundNumber
        //else we're sill looking for a better one
        if (lookFor == 2){
          ++ForegroundNumber;
        }
      }
      else{
        //no its not really better
        lookFor = 2;
        ++ForegroundNumber;
      }
    }
    //look for maximum
    else{

      //store the minimum anyway
      const float currSlopeRatio = currSlope / currMaxSlope;
      if (MinSlopeRatioAfterMaxslope == 1.0f || currSlopeRatio < MinSlopeRatioAfterMaxslope){
        MinSlopeRatioAfterMaxslope = currSlopeRatio;
        MinSlopeRatioAfterMaxslopeIndex = i;
        MinSlopeRatioAfterMaxslopeValue = rampValues[i];
      }

      //minima after foreground
      if (rampValues[i] < MinAfterForegroundValues[ForegroundNumber - 1]){
         MinAfterForegroundValues[ForegroundNumber - 1] = rampValues[i];
         MinAfterForegroundIndices[ForegroundNumber - 1] = i;
      }

      //transparency point in between
      if (oldSlope > 0.0f && currSlope <= 0.0f && rampValues[(i - 1)] > (globalDifference * NOISE_THRESHOLD + ForegroundValues[ForegroundNumber - 1])){
        lookFor = 0;
        currMaxSlope = 0.0f; 
        MaximumIndices[MaximumNumber] = i - 1;
        MaximumValues[MaximumNumber] = rampValues[(i - 1)];
        ++MaximumNumber;
      }
      //transparency point at the end
      else if (i == (rampLength - 1) && currSlope > 0.0f){
        MaximumIndices[MaximumNumber] = i;
        MaximumValues[MaximumNumber] = rampValues[(i)];
        ++MaximumNumber;
      }
    }

    
    oldSignificance = significance;
    oldSlope = currSlope;
  }
}

//*********************************************************************
// InterpretRamp
// 
// interprets the analyse result and gets how to blend the current ramp
// returns the result for later use
// 
// NOTE: at the moment its not thread safe
// for multithreading you need an new instance
//*********************************************************************
imgproc::KeyAnalyserRampValues imgproc::KeyRampAnalyser::InterpretRamp(){

  KeyAnalyserRampValues result;

  result.RampLength = RampLength;

  //the simplest case - a foreground could be detected, there are no problems
  if (ForegroundNumber == 1){
    result.RampType = KEYANALYSER_RAMP_TYPE_FIRST_FULL;
    //apply sharpness
    if (Sharpness > 0 && ForegroundIndices[0] > Sharpness){
      result.ForegroundIndex = static_cast<unsigned int>(Sharpness + 0.5);
      result.ForegroundValue = RampValues[result.ForegroundIndex];
      result.ForegroundSignificance = 1.0f;
      result.MinAfterForegroundValue = MinAfterForegroundValues[0];
      result.MinAfterForegroundIndex = MinAfterForegroundIndices[0];
      ++Stat_SimpleType;
    }
    else{
      result.ForegroundIndex = ForegroundIndices[0];
      result.ForegroundValue = ForegroundValues[0];
      result.ForegroundSignificance = ForegroundSignificance[0];
      result.MinAfterForegroundValue = MinAfterForegroundValues[0];
      result.MinAfterForegroundIndex = MinAfterForegroundIndices[0];
      ++Stat_SimpleType;
    }
  }

  else if (ForegroundNumber == 2){
    //do we have really two edges?
    const float dL1 = GlobalRampMaxValue - ForegroundValues[0];
    const float dL2 = GlobalRampMaxValue - ForegroundValues[1];
    if (dL1 > dL2){
      //this means the second slope is brighter than the first one
      //if there is no transparency in between we can thread is 
      //as single slope
      //MaximumValues[MaximumNumber]
      const float trans = (GlobalRampMaxValue - MaximumValues[0]) / (GlobalRampMaxValue - GlobalRampMinValue);
      if (trans > RAMP_INNER_TRANSPARENCY_MIN){
        //the we thread it as simple type
        result.RampType = KEYANALYSER_RAMP_TYPE_FIRST_FULL;
        result.ForegroundIndex = ForegroundIndices[0];
        result.ForegroundValue = ForegroundValues[0];
        result.ForegroundSignificance = ForegroundSignificance[0];
        result.MinAfterForegroundValue = MinAfterForegroundValues[0];
        result.MinAfterForegroundIndex = MinAfterForegroundIndices[0];
        ++Stat_SimpleType;

        //apply sharpness
        if (Sharpness > 0 && result.ForegroundIndex > Sharpness){
          result.ForegroundIndex = static_cast<unsigned int>(Sharpness + 0.5);
          result.ForegroundValue = RampValues[result.ForegroundIndex];
          result.ForegroundSignificance = 1.0f;
        }
      }
      else{
        //complexer type
        const float blendFactor = (trans - RAMP_INNER_TRANSPARENCY_MIN) / (RAMP_INNER_TRANSPARENCY_MAX - RAMP_INNER_TRANSPARENCY_MIN);
        result.BlendFactor = blendFactor;
        result.ForegroundIndex = ForegroundIndices[0];
        result.ForegroundValue = ForegroundValues[0];
        result.ForegroundIndexOther = ForegroundIndices[1];
        result.ForegroundValueOther = ForegroundValues[1];
        result.MinAfterForegroundValue = MinAfterForegroundValues[1];
        result.MinAfterForegroundIndex = MinAfterForegroundIndices[1];
        result.RampType = KEYANALYSER_RAMP_TYPE_DOUBLE_INNER_HIGHER;
        ++Stat_TwoSlopeInnerHigherType;

        //apply sharpness
        if (Sharpness > 0){
          if (result.ForegroundIndex > Sharpness){
            result.ForegroundIndex = static_cast<unsigned int>(Sharpness + 0.5);
            result.ForegroundValue = RampValues[result.ForegroundIndex];
            result.ForegroundSignificance = 1.0f;
            result.MinAfterForegroundValue = MinAfterForegroundValues[0];
            result.MinAfterForegroundIndex = MinAfterForegroundIndices[0];
            result.RampType = KEYANALYSER_RAMP_TYPE_FIRST_FULL;
          }
          else if (result.ForegroundIndexOther > Sharpness){
            result.ForegroundIndexOther = static_cast<unsigned int>(Sharpness + 0.5);
            result.ForegroundValueOther = RampValues[result.ForegroundIndexOther];
          }
        }
      }     
    }

    else{  
      //dL2 > dL1
      //this means the second slope is darker than the first one
      //We have to check if we can thread it as a single slope
      const float edgeRatio = dL1 / dL2;
      if (edgeRatio >= RAMP_INNER_SECONDEDGE_MIN){
        //just a single type 
        result.RampType = KEYANALYSER_RAMP_TYPE_FIRST_FULL;
        result.ForegroundIndex = ForegroundIndices[0];
        result.ForegroundValue = ForegroundValues[0];
        result.ForegroundSignificance = 1.0f;
        result.MinAfterForegroundIndex = ForegroundIndices[1];
        result.MinAfterForegroundValue = ForegroundValues[1];
        ++Stat_SimpleType;

        //apply sharpness
        if (Sharpness > 0 && result.ForegroundIndex > Sharpness){
          result.ForegroundIndex = static_cast<unsigned int>(Sharpness + 0.5);
          result.ForegroundValue = RampValues[result.ForegroundIndex];
          result.ForegroundSignificance = 1.0f;
        }

      }
      else if (edgeRatio <= RAMP_INNER_SECONDEDGE_MAX){
        //just a single type but using the last one
        result.RampType = KEYANALYSER_RAMP_TYPE_FIRST_FULL;
        result.ForegroundIndex = ForegroundIndices[1];
        result.ForegroundValue = ForegroundValues[1];
        result.ForegroundSignificance = ForegroundSignificance[1];
        result.MinAfterForegroundValue = MinAfterForegroundValues[1];
        result.MinAfterForegroundIndex = MinAfterForegroundIndices[1];
        ++Stat_SimpleType;

        //apply sharpness
        if (Sharpness > 0 && result.ForegroundIndex > Sharpness){
          result.ForegroundIndex = static_cast<unsigned int>(Sharpness + 0.5);
          result.ForegroundValue = RampValues[result.ForegroundIndex];
          result.ForegroundSignificance = 1.0f;
        }

      }
      else{
        const float blendFactor = (edgeRatio - RAMP_INNER_SECONDEDGE_MIN) / (RAMP_INNER_SECONDEDGE_MAX - RAMP_INNER_SECONDEDGE_MIN);
        result.RampType = KEYANALYSER_RAMP_TYPE_DOUBLE_INNER_LOWER;
        result.ForegroundIndex = ForegroundIndices[0];
        result.ForegroundValue = ForegroundValues[0];
        result.ForegroundIndexOther = ForegroundIndices[1];
        result.ForegroundValueOther = ForegroundValues[1];
        result.BlendFactor = blendFactor;
        result.MinAfterForegroundValue = MinAfterForegroundValues[1];
        result.MinAfterForegroundIndex = MinAfterForegroundIndices[1];
        ++Stat_TwoSlopeInnerLowerType;

        //apply sharpness
        if (Sharpness > 0){ 
          if (result.ForegroundIndex > Sharpness){
            result.ForegroundIndex = static_cast<unsigned int>(Sharpness + 0.5);
            result.ForegroundValue = RampValues[result.ForegroundIndex];
            result.ForegroundSignificance = 1.0f;
            result.RampType = KEYANALYSER_RAMP_TYPE_FIRST_FULL;
          }
          else if (result.ForegroundIndexOther > Sharpness){
            result.ForegroundIndexOther = static_cast<unsigned int>(Sharpness + 0.5);
            result.ForegroundValueOther = RampValues[result.ForegroundIndexOther];
          }
        }
      }
    }
  }

  else if (ForegroundNumber > 2){
    //does it really have a transparent part? 
    float transmax = 1.0;
    for (unsigned int i = 0; i < MaximumNumber; ++i){
      const float trans = (GlobalRampMaxValue - MaximumValues[i]) / (GlobalRampMaxValue - GlobalRampMinValue);
      //HINT: maximum has the lowest ratio ... so its invers
      if (trans < transmax) transmax = trans;
    }
    if (transmax > RAMP_INNER_TRANSPARENCY_MIN){
      //we can thread it as a single type 
      result.RampType = KEYANALYSER_RAMP_TYPE_FIRST_FULL;
      result.ForegroundIndex = ForegroundIndices[0];
      result.ForegroundValue = ForegroundValues[0];
      result.ForegroundSignificance = 1.0f;
      result.MinAfterForegroundIndex = ForegroundIndices[1];
      result.MinAfterForegroundValue = ForegroundValues[1];
      ++Stat_SimpleType;

      //apply sharpness
      if (Sharpness > 0 && result.ForegroundIndex > Sharpness){
        result.ForegroundIndex = static_cast<unsigned int>(Sharpness + 0.5);
        result.ForegroundValue = RampValues[result.ForegroundIndex];
        result.ForegroundSignificance = 1.0f;
      }

    }
    else{
      result.RampType = KEYANALYSER_RAMP_TYPE_NONE;
      ++Stat_MultiSlopeType;
    }
  }

  else if (ForegroundNumber == 0){
    //do we see significant sloping down? 
    if (MinSlopeRatioAfterMaxslope < RAMP_END_SLOPE_FLATNESS_WORST){
      result.RampType = KEYANALYSER_RAMP_TYPE_FIRST_FULL;
      result.ForegroundIndex = MinSlopeRatioAfterMaxslopeIndex;
      result.ForegroundValue = MinSlopeRatioAfterMaxslopeValue;
      result.ForegroundSignificance = 0.1f;
      result.MinAfterForegroundValue = GlobalRampMinValue;
      result.MinAfterForegroundIndex = GlobalRampMinIndex;
      ++Stat_SimpleType;
    }
    //or at least doas it reache down below?
    //then set a hard break
    //the minimum should be on the last postion
    else if (GlobalRampMinValue < ForegroundValueByDefinition){
      result.RampType = KEYANALYSER_RAMP_TYPE_BREAK;
      result.ForegroundIndex = GlobalRampMinIndex;
      result.ForegroundValue = GlobalRampMinValue;
      result.ForegroundSignificance = 0.1f;
      result.MinAfterForegroundValue = GlobalRampMinValue;
      result.MinAfterForegroundIndex = GlobalRampMinIndex;
      ++Stat_HardBreakType;
    }
    else{
      //they are monoton, because other way we would have an egde
      result.RampType = KEYANALYSER_RAMP_TYPE_TRANSMONOTON;
      result.ForegroundIndex = GlobalRampMinIndex;
      result.ForegroundValue = GlobalRampMinValue;
      result.ForegroundSignificance = 0.1f;
      result.MinAfterForegroundValue = GlobalRampMinValue;
      result.MinAfterForegroundIndex = GlobalRampMinIndex;
      ++Stat_TransparentType;
    }

    //apply sharpness
    if (Sharpness > 0 && result.ForegroundIndex > Sharpness){
      result.ForegroundIndex = static_cast<unsigned int>(Sharpness + 0.5);
      result.ForegroundValue = RampValues[result.ForegroundIndex];
      result.ForegroundSignificance = 1.0f;
      result.MinAfterForegroundValue = GlobalRampMinValue;
      result.MinAfterForegroundIndex = GlobalRampMinIndex;
    }
  }
  else{
    //nothing could be detected
    result.RampType = KEYANALYSER_RAMP_TYPE_NONE;
    ++Stat_Other;
  }

  ++Stat_All;

 

  return result;
}


//******************************************************************
// AnalyseHem 
//
// analyses the double ramp on hems and stores the results temporaly
//******************************************************************
/*imgproc::EdgeAnalyserRampValues imgproc::EdgeAnalyser::AnalyseHem(const float * const rampValues, 
                                                                  const unsigned int rampLength, 
                                                                  const float globalRampMinValue,
                                                                  const unsigned int globalRampMinValueIndex)
{
  
  EdgeAnalyserRampValues result; 
  
  //###test
  result.RampType = EGDE_RAMP_TYPE_HEM_SIMPLE;

  
  result.ForegroundIndex = globalRampMinValueIndex;
  result.ForegroundValue = globalRampMinValue;
  result.ForegroundSignificance = 1.0f;

  result.ForegroundIndexOther = globalRampMinValueIndex;
  result.ForegroundValueOther = globalRampMinValue;
  result.ForegroundSignificanceOther = 1.0f;

  //#######
  result.ForegroundValue = 0.2;
  result.ForegroundValueOther = 0.2;

  return result;

}*/

//***************
// TestPrint_Ramp
//***************
void imgproc::KeyRampAnalyser::TestPrint_Ramp(const float * const rampKeyValues, const unsigned int length){
  std::cout << "-------------------------------------------" << std::endl;
  for (unsigned int i = 0; i < length; ++i){
    std::cout << rampKeyValues[i] << " ";
  }
  std::cout << std::endl;
}

//***************
// Stat_TestPrint
//***************
void imgproc::KeyRampAnalyser::Stat_TestPrint(){
  std::cout << "RAMPSTATISTIC: " << std::endl;
  std::cout << "        total: " << Stat_All << std::endl;
  std::cout << "       simple: " << Stat_SimpleType << " " << static_cast<double>(Stat_SimpleType) / static_cast<double>(Stat_All)* 100.0 << "%" << std::endl;
  std::cout << "         hard: " << Stat_HardBreakType << " " << static_cast<double>(Stat_HardBreakType) / static_cast<double>(Stat_All)* 100.0 << "%" << std::endl;
  std::cout << "  transparent: " << Stat_TransparentType << " " << static_cast<double>(Stat_TransparentType) / static_cast<double>(Stat_All)* 100.0 << "%" << std::endl;
  std::cout << "double higher: " << Stat_TwoSlopeInnerHigherType << " " << static_cast<double>(Stat_TwoSlopeInnerHigherType) / static_cast<double>(Stat_All)* 100.0 << "%" << std::endl;
  std::cout << " double lower: " << Stat_TwoSlopeInnerLowerType << " " << static_cast<double>(Stat_TwoSlopeInnerLowerType) / static_cast<double>(Stat_All)* 100.0 << "%" << std::endl;
  std::cout << "     no slope: " << Stat_NoSlopeType << " " << static_cast<double>(Stat_NoSlopeType) / static_cast<double>(Stat_All)* 100.0 << "%" << std::endl;
  std::cout << "  multi slope: " << Stat_MultiSlopeType << " " << static_cast<double>(Stat_MultiSlopeType) / static_cast<double>(Stat_All)* 100.0 << "%" << std::endl;
  std::cout << "        other: " << Stat_Other << " " << static_cast<double>(Stat_Other) / static_cast<double>(Stat_All)* 100.0 << "%" << std::endl;
}