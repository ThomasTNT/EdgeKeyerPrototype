#include "SimpleKeyer.h"

//******************************************************************************
//*                               SimpleKeyer                                  *
//*                                                                            *
//*                        keyer for simple color keying                       *
//*                                                                            *                                        *                     
//*                                                                            *
//* created new 06.10.2014 by TNT                                              *
//******************************************************************************

//***********************************************
// constructor
//
// does only init the member variables
// memory management is done by special functions
//***********************************************
imgproc::SimpleKeyer::SimpleKeyer() : Params()
{
}

//***************
// destructor 
//
// do we need it?  
//***************
imgproc::SimpleKeyer::~SimpleKeyer(){
}

//************************
// SetParameters
// 
// sets the config values
//************************
void imgproc::SimpleKeyer::SetParameters(const SimpleKeyerParams& params){
  Params = params;
}

//**********************************************
//KeyImage
// 
// main method to process image
// it returns corrected image and an alpha mask
// the memory must by provided from outside
//**********************************************
void imgproc::SimpleKeyer::KeyImage(const image::TTImage* inImage,
                                    image::TTImage* outImage)
{

  for (unsigned int y = 0; y < inImage->Height(); ++y){
    for (unsigned int x = 0; x < inImage->Width(); ++x){


      //RGB only at the moment
      const image::t_proc Rin = inImage->GetRed(x, y);
      const image::t_proc Gin = inImage->GetGreen(x, y);
      const image::t_proc Bin = inImage->GetBlue(x, y);

      //type radial (only distance)
      float k = GetKeyfactor(Rin, Gin, Bin);

      if (k > 1.0f) k = 1.0f;
      if (k < 0.0f) k = 0.0f;

      //remove backcolor
      const float kremove = k;

      image::t_proc R = Rin - kremove * Params.BackgroundR;
      if (R < 0.0f) R = 0.0f;
      image::t_proc G = Gin - kremove * Params.BackgroundG;
      if (G < 0.0f) G = 0.0f;
      image::t_proc B = Bin - kremove * Params.BackgroundB;
      if (B < 0.0f) B = 0.0f;

      //reconstruct color
      const float kreconst = k;
      if (kreconst > 0.0f && kreconst < 1.0f){
        R = R / (1.0f - kreconst);
        G = G / (1.0f - kreconst);
        B = B / (1.0f - kreconst);
      }


      //background combination for test
      R = k * image::TTColorConv::ProcFromU8(71) + (1.0f - k) * R;
      G = k * image::TTColorConv::ProcFromU8(89) + (1.0f - k) * G;
      B = k * image::TTColorConv::ProcFromU8(138) + (1.0f - k) * B;

      outImage->SetRed(x, y, R);
      outImage->SetGreen(x, y, G);
      outImage->SetBlue(x, y, B);
      outImage->SetAlpha(x, y, 1.0f);
    }
  }

}

//**********************************************
// GetKeyfactor
//
// calculates the transparency or the key signal
//**********************************************
float imgproc::SimpleKeyer::GetKeyfactor(const image::t_proc Rin, const image::t_proc Gin, const image::t_proc Bin){

  // type radial (only distance)
  /*const image::t_proc drf = Params.ForegroundR - Rin;
  const image::t_proc dgf = Params.ForegroundG - Gin;
  const image::t_proc dbf = Params.ForegroundB - Bin;

  const image::t_proc drb = Params.BackgroundR - Rin;
  const image::t_proc dgb = Params.BackgroundG - Gin;
  const image::t_proc dbb = Params.BackgroundB - Bin;

  const float df = sqrt(drf * drf + dgf * dgf + dbf * dbf);
  const float db = sqrt(drb * drb + dgb * dgb + dbb * dbb);
  const float d = df + db;
  
  const float k = d != 0 ? df / d : 0.0f; 
  */

  //type luminances 
  //from blue channel only

  const image::t_proc lumF = Params.ForegroundB;
  const image::t_proc lumB = Params.BackgroundB;

  const image::t_proc lumIn = Bin;

  const float k = (lumB - lumF) != 0.0f ? (lumIn - lumF) / (lumB - lumF) : 1.0f;

  return k;
}
