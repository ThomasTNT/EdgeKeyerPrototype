#ifndef IMGPROC_KEYVALUECALCULATOR_H
#define IMGPROC_KEYVALUECALCULATOR_H

#include "TTImage.h"

#include "EdgeKeyerConstants.h"


namespace imgproc{

//******************************************************************************
//*                            KeyValueCalculator                              *
//*                                                                            *
//*                     gets the abstract keyvalue from RGB                    *
//*                                                                            * 
//*                                                                            *
//*                                                                            *
//* created new 11.2.2014 by TNT                                               *
//******************************************************************************

//parameters
class KeyValueCalculatorParams{
  public:
    EdgeKeyerType KeyerType = EK_ENUM_KEYTYPE_LUMHIGH;
    float GainR = 0.33f;
    float GainG = 0.34f;
    float GainB = 0.33f;
};


//this constants may be configured values later

class KeyValueCalculator{

  public:

    //------------------- construction and initialisation ----------------------

    //constructor, does only init the member variables
    //memory management is done by special functions
    KeyValueCalculator();

    //destructor - do we need it?  
    ~KeyValueCalculator();

    //sets the process parameters
    void SetParameters(const KeyValueCalculatorParams& keyerParams);

    //sets the process parameters
    KeyValueCalculatorParams& GetParameters();

    //actually calculated the abstract keyvalue L
    float CalcKeyValue(const float r, const float g, const float b);

  private:

    //parameters
    KeyValueCalculatorParams Params;

};

} //end of namespace imgproc

#endif
  