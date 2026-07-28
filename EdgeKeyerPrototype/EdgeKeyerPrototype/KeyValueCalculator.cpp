#include "KeyValueCalculator.h"


//******************************************************************************
//*                            KeyValueCalculator                              *
//*                                                                            *
//*                     gets the abstract keyvalue from RGB                    *
//*                                                                            * 
//*                                                                            *
//*                                                                            *
//* created new 11.2.2014 by TNT                                               *
//******************************************************************************

//------------------- construction and initialisation ----------------------

//*************************************************
// constructor
//
// does only init the member variables
// memory management is done by special functions
//*************************************************
imgproc::KeyValueCalculator::KeyValueCalculator(){}

//*****************************
// destructor - do we need it?  
//***************************** 
imgproc::KeyValueCalculator::~KeyValueCalculator(){}

//****************************
// SetParameters
//
// sets the process parameters
//****************************
void imgproc::KeyValueCalculator::SetParameters(const KeyValueCalculatorParams& keyerParams){
  Params = keyerParams;
}  


//****************************
// GetParameters
//
// gets the process parameters
//****************************
imgproc::KeyValueCalculatorParams& imgproc::KeyValueCalculator::GetParameters(){
  return Params;
}

//********************************************
// CalcKeyValue
// 
// actually calculated the abstract keyvalue L
//********************************************
float imgproc::KeyValueCalculator::CalcKeyValue(const float r, const float g, const float b){
  switch (Params.KeyerType){
    case EK_ENUM_KEYTYPE_LUMHIGH:
      {
        const float lum = Params.GainR * r + Params.GainG * g + Params.GainB * b;
        return lum;
      }
    case EK_ENUM_KEYTYPE_LUMLOW: 
      {
       const float lum = Params.GainR * r + Params.GainG * g + Params.GainB * b;
        return 1.0f - lum;
      }
    case EK_ENUM_KEYTYPE_CHROMA_HUE:
      {
        const float r0 = 0.0f;
        const float g0 = 1.0f;
        const float b0 = 0.0f;
        const float dr = r - r0;
        const float dg = g - g0;
        const float db = b - b0;
        const float l = sqrt(dr * dr + dg * dg + db * db);
        return 1.0f - l;
      }
    default:
      throw image::TTImageException("keyer type " + ttutil::StringUtil::int2string(Params.KeyerType)  + " not implemented!");
  }
}


