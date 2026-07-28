#include "GlobalKeyer.h"


//******************************************************************************
//*                                GaussMatrix                                 *
//*                                                                            *
//*              help class for creating a gauss filter matrix                 *
//*                                                                            *                     
//*                                                                            *
//* created new 10.10.2014 by TNT                                              *
//******************************************************************************


//******************************************************************************
// GaussCurve
//
// Creates a one dimensional dicrete gausscurve // where x = ..., -1, 0, +1, ...
// Size is set then
//
// if normize == true then the curve is normized to 1
//
// you have to delete this buffer with delete[]!
//******************************************************************************
float* imgproc::GaussMatrix::GaussCurve(const double sigma, const bool normize, unsigned int &size){

  const unsigned int maxindex = static_cast<unsigned int>(MAX_MATRIXSIZE_FACTOR * sigma);
  size = maxindex * 2 + 1;
  float* const curve = new float[size];

  if (sigma == 0.0){
    curve[0] = 1.0;
    return curve;
  }

  const double factor = normize ? 1.0 : 1.0 / (sigma * ROOT_2PI);
  double value;
  for (unsigned int i = 0; i < size; i++){
    value = static_cast<double>(static_cast<int>(i) - static_cast<int>(maxindex));
    curve[i] = static_cast<float>(factor * exp(-0.5 * value * value / (sigma * sigma)));
  }
  return curve;
}




//******************************************************************************
//*                               GlobalKeyer                                  *
//*                                                                            *
//*             keyer for simple color keying with some post processing        *
//*                                                                            *                     
//*                                                                            *
//* created new 10.10.2014 by TNT                                              *
//******************************************************************************

//***********************************************
// constructor
//
// does only init the member variables
// memory management is done by special functions
//***********************************************
imgproc::GlobalKeyer::GlobalKeyer() : Params()
{
}

//***************
// destructor 
//
// do we need it?  
//***************
imgproc::GlobalKeyer::~GlobalKeyer(){
}

//************************
// SetParameters
// 
// sets the config values
//************************
void imgproc::GlobalKeyer::SetParameters(const GlobalKeyerParams& params){
  Params = params;
}

//**********************************************************
// SetMaxImageDimensions
//
// sets the maximum image dimensions (for memory allocation)
// NOTE: we assuming maxChannels == 3
//       larger values causes crash
//**********************************************************
void imgproc::GlobalKeyer::SetMaxImageDimensions(const unsigned int maxWidth, const unsigned int maxHeight, const unsigned int maxChannels){
  MaxWidth = maxWidth;
  MaxHeight = maxHeight;
  MaxChannels = maxChannels;
}

//************************************************
// GetProcessBufferSize
//
// returns the size of the process buffer in bytes
// SetMaxImageDimensions has to be called first 
//************************************************
size_t imgproc::GlobalKeyer::GetProcessBufferSize(){

  //ask process classes for requirements memory requirements
  const size_t distancesForgroundSize = MaxWidth * MaxHeight * sizeof(unsigned char);
  const size_t distancesBackgroundSize = MaxWidth * MaxHeight * sizeof(unsigned char);
  const size_t distancesValuesSize = MaxWidth * MaxHeight * sizeof(float);
  const size_t distancesValuesSmoothSize = MaxWidth * MaxHeight * sizeof(float);
  const size_t tempImageSize = MaxWidth * MaxHeight * MaxChannels * sizeof(image::t_proc);
  const size_t gaussFilteredSize = MaxWidth * MaxHeight * MaxChannels * sizeof(image::t_proc);

  return   distancesForgroundSize + distancesBackgroundSize + distancesValuesSize + distancesValuesSmoothSize + tempImageSize + gaussFilteredSize;
}

//***********************************
// SetProcessBuffers
//
// sets internal buffers from outside
//***********************************
void imgproc::GlobalKeyer::SetProcessBuffers(char * const procBuffer, const size_t procBufferSize){

  const size_t distancesForgroundSize = MaxWidth * MaxHeight * sizeof(unsigned char);
  const size_t distancesBackgroundSize = MaxWidth * MaxHeight * sizeof(unsigned char);
  const size_t distancesValuesSize = MaxWidth * MaxHeight * sizeof(float);
  const size_t distancesValuesSmoothSize = MaxWidth * MaxHeight * sizeof(float);
  const size_t tempImageSize = MaxWidth * MaxHeight * MaxChannels * sizeof(image::t_proc);
  const size_t gaussFilteredSize = MaxWidth * MaxHeight * MaxChannels * sizeof(image::t_proc);

  char * startPointer = procBuffer;
 
  DistancesForeground = reinterpret_cast<char*>(startPointer);
  startPointer += distancesForgroundSize;

  DistancesBackground = reinterpret_cast<char*>(startPointer);
  startPointer += distancesBackgroundSize;

  DistanceValues = reinterpret_cast<float*>(startPointer);
  startPointer += distancesValuesSize;

  DistanceValuesSmooth = reinterpret_cast<float*>(startPointer);
  startPointer += distancesValuesSmoothSize;

  TempImage = reinterpret_cast<float*>(startPointer);
  startPointer += tempImageSize;

  GaussFilteredImage = reinterpret_cast<float*>(startPointer);
  startPointer += gaussFilteredSize;
}


//**********************************************
// GetKeyfactor
//
// calculates the transparency or the key signal
//**********************************************
float imgproc::GlobalKeyer::GetKeyfactor(const image::t_proc Rin, const image::t_proc Gin, const image::t_proc Bin){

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

  //const image::t_proc lumF = Params.ForegroundB;
  //const image::t_proc lumB = Params.BackgroundB;

  //const image::t_proc lumIn = Bin;

  //type channels 

  const image::t_proc lumF = -0.9f * Params.ForegroundR + 0.4f * Params.ForegroundG + 1.64f * Params.ForegroundB;
  const image::t_proc lumB = -0.9f * Params.BackgroundR + 0.4f * Params.BackgroundG + 1.64f * Params.BackgroundB;

  const image::t_proc lumIn = -0.9f * Rin + 0.4f * Gin + 1.64f * Bin;


  const float k = (lumB - lumF) != 0.0f ? (lumIn - lumF) / (lumB - lumF) : 1.0f;

  return k;
}

//**********************************************
//KeyImage
// 
// main method to process image
// it returns corrected image and an alpha mask
// the memory must by provided from outside
//**********************************************
void imgproc::GlobalKeyer::KeyImage(const image::TTImage* const inImage,
                                    image::TTImage* const outImage,
                                    image::TTImage* const alphaOut)
{
  Width = inImage->Width();
  Height = inImage->Height();
  ColorChannels = inImage->ColorChannels();

  ImageIn = inImage;
  ImageOut = outImage;
  AlphaImage = alphaOut;

  CreateGaussFilteredImage();

  PrefillDistances();

  CalcBackgroundDistances();
  CalcForeGroundDistances();
  //TestImageResult_Distances(outImage);

  BuildDistanceValues();
  //TestImageResult_DistancesValues(outImage);

  KeyImageAndCorrectColors();

}

//**********************************************
// CreateGaussFilteredImage
// 
// creates a gauss filtered variant of the image
// this is used to add some contrast into the 
// key area.
// 
// INPUT: ImageIn
//
// OUTPUT: GaussFilteredImage
//
// TEMP: TempImage
//**********************************************
void imgproc::GlobalKeyer::CreateGaussFilteredImage(){
  std::cout << "CreateGaussFilteredImage" << std::endl;

  if (Params.DetailRadius > 0.0f && Params.DetailAmount > 0.0f){
    unsigned int size;
    const float* const curve = GaussMatrix::GaussCurve(Params.DetailRadius, false, size);

    float s = 0.0f;
    for (unsigned int i = 0; i < size; ++i){
      //std::cout << curve[i] << " ";
      s += curve[i];
    }
    //std::cout << std::endl;
    //std::cout << s << std::endl;

    //first step (horizontally)
    //result in TempImage or not
    for (unsigned int y = 0; y < Height; ++y){
      for (unsigned int x = 0; x < Width; ++x){
        GaussFilterOnePixelStepHor(x, y, size, curve);
      }
    }
    //second step (vertically)
    //result GaussFilteredImage
    for (unsigned int y = 0; y < Height; ++y){
      for (unsigned int x = 0; x < Width; ++x){
        GaussFilterOnePixelStepVer(x, y, size, curve);
      }
    }
  }
}

//**************************
// HELP: GaussFilterOnePixel
//**************************
void imgproc::GlobalKeyer::GaussFilterOnePixelStepHor(const unsigned int x, const unsigned int y, const unsigned int size, const float * const curve){
  const unsigned int index = (x + y * Width) * ColorChannels;
  const int center = size / 2; //it is always odd...
  int xg;
  TempImage[index    ] = 0.0f;
  TempImage[index + 1] = 0.0f;
  TempImage[index + 2] = 0.0f;
  for (unsigned int i = 0; i < size; i++){
    xg = static_cast<int>(x + i) - center;
    if (xg < 0) xg = 0;
    if (static_cast<unsigned int>(xg) >= Width) xg = Width - 1;
    const float v = curve[i];
    TempImage[index    ] += v * ImageIn->GetRed(xg, y);
    TempImage[index + 1] += v * ImageIn->GetGreen(xg, y);
    TempImage[index + 2] += v * ImageIn->GetBlue(xg, y);
  }
}

//**************************
// HELP: GaussFilterOnePixel
//**************************
void imgproc::GlobalKeyer::GaussFilterOnePixelStepVer(const unsigned int x, const unsigned int y, const unsigned int size, const float * const curve){
  const unsigned int index = (x + y * Width) * ColorChannels;
  const int center = size / 2; //it is always odd...
  int yg;
  GaussFilteredImage[index    ] = 0.0f;
  GaussFilteredImage[index + 1] = 0.0f;
  GaussFilteredImage[index + 2] = 0.0f;
  for (unsigned int i = 0; i < size; i++){
    yg = static_cast<int>(y + i) - center;
    if (yg < 0) yg = 0;
    if (static_cast<unsigned int>(yg) >= Height) yg = Height - 1;
    const float v = curve[i];
    const unsigned int indexG = (x + yg * Width) * ColorChannels;
    GaussFilteredImage[index    ] += v * TempImage[indexG    ];
    GaussFilteredImage[index + 1] += v * TempImage[indexG + 1];
    GaussFilteredImage[index + 2] += v * TempImage[indexG + 2];
  }
  //build difference, note that works only with t_proc == float
  GaussFilteredImage[index    ] = ImageIn->GetRed(x, y) - GaussFilteredImage[index];
  GaussFilteredImage[index + 1] = ImageIn->GetGreen(x, y) - GaussFilteredImage[index + 1];
  GaussFilteredImage[index + 2] = ImageIn->GetBlue(x, y) - GaussFilteredImage[index + 2];
}
 

//**********************************************
// PrefillDistances
// 
// prefills distances
// 
// INPUT: ImageIn
//
// OUTPUT: DistancesBackground - prefilled
//         DistancesForeground - prefilled
//**********************************************
void imgproc::GlobalKeyer::PrefillDistances(){
  std::cout << "PrefillDistances" << std::endl;
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){

      //RGB only at the moment
      const image::t_proc Rin = ImageIn->GetRed(x, y);
      const image::t_proc Gin = ImageIn->GetGreen(x, y);
      const image::t_proc Bin = ImageIn->GetBlue(x, y);

      //type radial (only distance)
      float k = GetKeyfactor(Rin, Gin, Bin);

      if (k > 1.0f) k = 1.0f;
      if (k < 0.0f) k = 0.0f;

      if (k == 0.0f){
        DistancesForeground[x + y * Width] = EK_PIXEL_NOT_PROCESSED;
        DistancesBackground[x + y * Width] = EK_PIXEL_BK_FOREGROUND;
      }
      else{
        DistancesForeground[x + y * Width] = EK_PIXEL_FG_BACKGROUND;
        DistancesBackground[x + y * Width] = EK_PIXEL_NOT_PROCESSED;
      }
    }
  }
}

//***********************************************************
// CalcBackgroundDistances
//
// Calculates the background distances in the temp buffer.
//
// INPUT:  DistancesBackground - prefilled with threshold 
// OUTPUT: DistancesBackground - with background distances
//***********************************************************
void imgproc::GlobalKeyer::CalcBackgroundDistances(){
  std::cout << "CalcBackgroundDistances" << std::endl;
  unsigned int x1, y1;

  //one more, because we will have one less, because 0 background is 1 foreground
  for (unsigned int r = 0; r <= Params.BuckleDefenceWidthBackground; ++r){
    for (unsigned int y = 0; y < Height; y++){
      for (unsigned int x = 0; x < Width; x++){

        //Hint: at start they have the value EK_PIXEL_BK_FOREGROUND == 0 or EK_PIXEL_NOT_PROCESSED > r
        if (DistancesBackground[x + y * Width] == r){
          //process direct neightbours
          //-----left----
          if (x > 0){
            //upper
            if (y > 0){
              x1 = x - 1;
              y1 = y - 1;
              if (DistancesBackground[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
                DistancesBackground[x1 + y1 * Width] = r + 1;
              }
            }
            //mid
            x1 = x - 1;
            y1 = y;
            if (DistancesBackground[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
              DistancesBackground[x1 + y1 * Width] = r + 1;
            }
            //lower
            if (y < (Height - 1)){
              x1 = x - 1;
              y1 = y + 1;
              if (DistancesBackground[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
                DistancesBackground[x1 + y1 * Width] = r + 1;
              }
            }
          }
          //------mid-----
          //upper
          if (y > 0){
            x1 = x;
            y1 = y - 1;
            if (DistancesBackground[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
              DistancesBackground[x1 + y1 * Width] = r + 1;
            }
          }
          //lower
          if (y < (Height - 1)){
            x1 = x;
            y1 = y + 1;
            if (DistancesBackground[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
              DistancesBackground[x1 + y1 * Width] = r + 1;
            }
          }
          //------right------
          if (x < (Width - 1)){
            //upper
            if (y > 0){
              x1 = x + 1;
              y1 = y - 1;
              if (DistancesBackground[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
                DistancesBackground[x1 + y1 * Width] = r + 1;
              }
            }
            //mid
            x1 = x + 1;
            y1 = y;
            if (DistancesBackground[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
              DistancesBackground[x1 + y1 * Width] = r + 1;
            }
            //lower
            if (y < (Height - 1)){
              x1 = x + 1;
              y1 = y + 1;
              if (DistancesBackground[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
                DistancesBackground[x1 + y1 * Width] = r + 1;
              }
            }
          }
        }
      }
    }
  }
}

//***********************************************************
// CalcForeGroundDistances
//
// Calculates the foreground distances.
//
// INPUT:  DistancesForeground - prefilled with threshold
// OUTPUT: DistancesForeground - with foreground distances
// TEMPORARELY USED: none
//***********************************************************
void imgproc::GlobalKeyer::CalcForeGroundDistances(){
  std::cout << "CalcForeGroundDistances" << std::endl;
  unsigned int x1, y1;

  //double ramp for further analysis
  for (unsigned int r = 0; r < Params.BuckleDefenceWidthForeground; ++r){
    for (unsigned int y = 0; y < Height; y++){
      for (unsigned int x = 0; x < Width; x++){

        //Hint: at start they have the value EK_PIXEL_BK_BACKGROUND == 0 or EK_PIXEL_NOT_PROCESSED > r
        if (DistancesForeground[x + y * Width] == r){
          //process direct neightbours
          //-----left----
          if (x > 0){
            //upper
            if (y > 0){
              x1 = x - 1;
              y1 = y - 1;
              if (DistancesForeground[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
                DistancesForeground[x1 + y1 * Width] = r + 1;
              }
            }
            //mid
            x1 = x - 1;
            y1 = y;
            if (DistancesForeground[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
              DistancesForeground[x1 + y1 * Width] = r + 1;
            }
            //lower
            if (y < (Height - 1)){
              x1 = x - 1;
              y1 = y + 1;
              if (DistancesForeground[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
                DistancesForeground[x1 + y1 * Width] = r + 1;
              }
            }
          }
          //------mid-----
          //upper
          if (y > 0){
            x1 = x;
            y1 = y - 1;
            if (DistancesForeground[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
              DistancesForeground[x1 + y1 * Width] = r + 1;
            }
          }
          //lower
          if (y < (Height - 1)){
            x1 = x;
            y1 = y + 1;
            if (DistancesForeground[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
              DistancesForeground[x1 + y1 * Width] = r + 1;
            }
          }
          //------right------
          if (x < (Width - 1)){
            //upper
            if (y > 0){
              x1 = x + 1;
              y1 = y - 1;
              if (DistancesForeground[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
                DistancesForeground[x1 + y1 * Width] = r + 1;
              }
            }
            //mid
            x1 = x + 1;
            y1 = y;
            if (DistancesForeground[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
              DistancesForeground[x1 + y1 * Width] = r + 1;
            }
            //lower
            if (y < (Height - 1)){
              x1 = x + 1;
              y1 = y + 1;
              if (DistancesForeground[x1 + y1 * Width] == EK_PIXEL_NOT_PROCESSED){
                DistancesForeground[x1 + y1 * Width] = r + 1;
              }
            }
          }
        }
      }
    }
  }
}


//**************************************************
// BuildDistanceValues
//
// prepares the distance to use for bulge correction
//
// INPUT:  DistancesBackground
//         DistancesForeground
// OUTPUT: DistanceValues
//**************************************************
void imgproc::GlobalKeyer::BuildDistanceValues(){
  std::cout << "BuildDistanceValues" << std::endl;

  //get real distance
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; x++){

      const unsigned int radiusBackground = DistancesBackground[x + y * Width];

      if (radiusBackground > 0 && radiusBackground != EK_PIXEL_NOT_PROCESSED){
        float dMin = 999999999.0f; //every number large enough would be sufficient 
        for (unsigned int j = 0; j <= 2 * radiusBackground; ++j){
          const int y1 = static_cast<int>(y + j) - radiusBackground;
          if (y1 >= 0 && static_cast<unsigned int>(y1) < Height){
            for (unsigned int i = 0; i <= 2 * radiusBackground; ++i){
              const int x1 = static_cast<int>(x + i) - radiusBackground;
              if (x1 >= 0 && static_cast<unsigned int>(x1) < Width){
                if (DistancesBackground[x1 + y1 * Width] == EK_PIXEL_BK_FOREGROUND){
                  const float dx = static_cast<float>(static_cast<int>(x)-x1);
                  const float dy = static_cast<float>(static_cast<int>(y)-y1);
                  const float d = sqrt(dx * dx + dy * dy);
                  if (d < dMin) dMin = d;
                }
              }
            }
          }
        }
        DistanceValues[x + y * Width] = dMin;
      }

      const unsigned int radiusForeground = DistancesForeground[x + y * Width];

      if (radiusForeground > 0 && radiusForeground != EK_PIXEL_NOT_PROCESSED){
        float dMin = 999999999.0f; //every number large enough would be sufficient 
        for (unsigned int j = 0; j <= 2 * radiusForeground; ++j){
          const int y1 = static_cast<int>(y + j) - radiusForeground;
          if (y1 >= 0 && static_cast<unsigned int>(y1) < Height){
            for (unsigned int i = 0; i <= 2 * radiusForeground; ++i){
              const int x1 = static_cast<int>(x + i) - radiusForeground;
              if (x1 >= 0 && static_cast<unsigned int>(x1) < Width){
                if (DistancesForeground[x1 + y1 * Width] == EK_PIXEL_FG_BACKGROUND){
                  const float dx = static_cast<float>(static_cast<int>(x)-x1);
                  const float dy = static_cast<float>(static_cast<int>(y)-y1);
                  const float d = sqrt(dx * dx + dy * dy);
                  if (d < dMin) dMin = d;
                }
              }
            }
          }
        }
        DistanceValues[x + y * Width] = dMin;
      }
    }
  }

  //smearing 
  int xg, yg;
  unsigned int f, fy, sum;
  float v;
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      //in background
      if (DistancesBackground[x + y * Width] > 0 && DistancesBackground[x + y * Width] != EK_PIXEL_NOT_PROCESSED){
        v = 0.0f;
        sum = 0;
        for (unsigned int j = 0; j < 3; ++j){
          yg = static_cast<int>(y + j) - 1;
          if (yg < 0) yg = 0;
          if (static_cast<unsigned int>(yg) > (Height - 1)) yg = Height - 1;
          fy = (j == 1) ? 2 : 1;
          for (unsigned int i = 0; i < 3; ++i){
            xg = static_cast<int>(x + i) - 1;
            if (xg < 0) xg = 0;
            if (static_cast<unsigned int>(xg) > (Width - 1)) xg = Width - 1;
            f = ((i == 1) ? 2 : 1) * fy;
            if (DistancesBackground[xg + yg * Width] > 0){
              if (DistancesBackground[xg + yg * Width] == EK_PIXEL_NOT_PROCESSED || DistanceValues[xg + yg * Width] > Params.BuckleDefenceWidthBackground){
                v += f * Params.BuckleDefenceWidthBackground;
                sum += f;
              }
              else{
                v += f * DistanceValues[xg + yg * Width];
                sum += f;
              }
            }
          }
        }
        DistanceValuesSmooth[x + y * Width] = v / static_cast<float>(sum);
      }
      //in foreground
      else if (DistancesForeground[x + y * Width] > 0 && DistancesForeground[x + y * Width] != EK_PIXEL_NOT_PROCESSED){
        v = 0.0f;
        sum = 0;
        for (unsigned int j = 0; j < 3; ++j){
          yg = static_cast<int>(y + j) - 1;
          if (yg < 0) yg = 0;
          if (static_cast<unsigned int>(yg) >(Height - 1)) yg = Height - 1;
          fy = (j == 1) ? 2 : 1;
          for (unsigned int i = 0; i < 3; ++i){
            xg = static_cast<int>(x + i) - 1;
            if (xg < 0) xg = 0;
            if (static_cast<unsigned int>(xg) >(Width - 1)) xg = Width - 1;
            f = ((i == 1) ? 2 : 1) * fy;
            if (DistancesForeground[xg + yg * Width] > 0){
              if (DistancesForeground[xg + yg * Width] == EK_PIXEL_NOT_PROCESSED || DistanceValues[xg + yg * Width] > Params.BuckleDefenceWidthForeground){
                v += f * Params.BuckleDefenceWidthForeground;
                sum += f;
              }
              else{
                v += f * DistanceValues[xg + yg * Width];
                sum += f;
              }
            }
          }
        }
        DistanceValuesSmooth[x + y * Width] = v / static_cast<float>(sum);
      }
      else{
        DistanceValuesSmooth[x + y * Width] = 0;
      }
    }
  }

}

//******************************
// KeyImageAndCorrectColors
//
//
// actual keying method
// applies the bucket correction
//
// INPUT:  ImageIn
//         DistancesBackground
//         DistancesForeground
// OUTPUT: ImageOut
//         AlphaOut
//******************************
void imgproc::GlobalKeyer::KeyImageAndCorrectColors(){
  std::cout << "KeyImageAndCorrectColors" << std::endl;
  const bool writeAlphaChannel = ImageOut->AlphaChannels() > 0;
  const bool writeAlphaImage = AlphaImage != NULL;

  mathutil::Vector<double> x;
  mathutil::Vector<double> y;
  x.AddElement(0.0); y.AddElement(0.0);
  x.AddElement(0.4); y.AddElement(0.8);
  x.AddElement(0.6); y.AddElement(1.0);
  x.AddElement(0.8); y.AddElement(0.2);
  x.AddElement(1.0); y.AddElement(0.0);
  mathutil::SplineApprox factorByK(x, y);

  //for (float x = 0.0f; x <= 1.0f; x += 0.1f) std::cout << "S: " << x << " " << factorByK.GetY(x) << std::endl;
 
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){


      //RGB only at the moment
      const image::t_proc Rin = ImageIn->GetRed(x, y);
      const image::t_proc Gin = ImageIn->GetGreen(x, y);
      const image::t_proc Bin = ImageIn->GetBlue(x, y);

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

      //make it darker in the overlapping area if necessary
      float distance = 0;
      unsigned int rampWidth = 0;
      if (DistancesForeground[x + y * Width] > 0 && DistancesForeground[x + y * Width] != EK_PIXEL_NOT_PROCESSED){
        distance = DistanceValuesSmooth[x + y * Width];
        rampWidth = Params.BuckleDefenceWidthForeground;
      }
      else if (DistancesBackground[x + y * Width] > 0 && DistancesBackground[x + y * Width] != EK_PIXEL_NOT_PROCESSED){
        distance = DistanceValuesSmooth[x + y * Width];
        rampWidth = Params.BuckleDefenceWidthBackground;
      }
      else{
        distance = 0;
        rampWidth = 0;
      }
      
      //calculate darkening
      image::t_proc dr, dg, db;
      if (distance > 0 && rampWidth > 0 && Params.DarkerAdjustment > 0.0f){
        dr = R - Params.ForegroundDarkestR;
        dg = G - Params.ForegroundDarkestG;
        db = B - Params.ForegroundDarkestB;
        const float factor = Params.DarkerAdjustment * (static_cast<float>(rampWidth)-distance) / static_cast<float>(rampWidth);
        dr *= factor;
        dg *= factor;
        db *= factor;
      }
      else{
        dr = 0.0f;
        dg = 0.0f;
        db = 0.0f;
      }

      //apply lokal contrast that may have been lost due to keying
      if (Params.DetailRadius > 0.0f && Params.DetailAmount > 0.0f){
        const unsigned int index = (x + y * Width) * ColorChannels;
        const float factor = k > 0.0f && k < 1.0f ? static_cast<float>(factorByK.GetY(k)) : 0.0f;
        R += factor * (Params.DetailAmount * (R - GaussFilteredImage[index    ]) + Params.DetailOffset);
        G += factor * (Params.DetailAmount * (G - GaussFilteredImage[index + 1]) + Params.DetailOffset);
        B += factor * (Params.DetailAmount * (B - GaussFilteredImage[index + 2]) + Params.DetailOffset);
      }

      //apply anti buckle darkening
      R -= dr;
      G -= dg;
      B -= db;


      ImageOut->SetRed(x, y, R);
      ImageOut->SetGreen(x, y, G);
      ImageOut->SetBlue(x, y, B);
     
      const float alpha = 1.0f - k;

      if (writeAlphaChannel) ImageOut->SetAlpha(x, y, alpha);
      if (writeAlphaImage) AlphaImage->SetGray(x, y, alpha);
    }
  }
}

//**********************************
// TestImageResult_Distances
//
// writes test stuff to the outimage
//**********************************
void imgproc::GlobalKeyer::TestImageResult_Distances(image::TTImage* const outImage){
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      if (DistancesForeground[x + y * Width] > 0 && DistancesForeground[x + y * Width] != EK_PIXEL_NOT_PROCESSED){
        const float v = static_cast<float>(DistancesForeground[x + y * Width]) / static_cast<float>(Params.BuckleDefenceWidthForeground);
        outImage->SetRed(x, y, 1.0f * v);
        outImage->SetGreen(x, y, 0.8f * v);
        outImage->SetBlue(x, y, 0.0f * v);
      }
      else if (DistancesBackground[x + y * Width] > 0 && DistancesBackground[x + y * Width] != EK_PIXEL_NOT_PROCESSED){
        const float v = static_cast<float>(DistancesBackground[x + y * Width]) / static_cast<float>(Params.BuckleDefenceWidthBackground);
        outImage->SetRed(x, y, 0.0f * v);
        outImage->SetGreen(x, y, 0.5f * v);
        outImage->SetBlue(x, y, 1.0f * v);
      }
      else{
        outImage->SetRed(x, y, 0.0f);
        outImage->SetGreen(x, y, 0.0f);
        outImage->SetBlue(x, y, 0.0f);
      }
      outImage->SetAlpha(x, y, 1.0f);
    }
  }
}

//**********************************
// TestImageResult_Distances
//
// writes test stuff to the outimage
//**********************************
void imgproc::GlobalKeyer::TestImageResult_DistancesValues(image::TTImage* const outImage){
  const float scale = static_cast<float>((Params.BuckleDefenceWidthForeground > Params.BuckleDefenceWidthBackground) ? Params.BuckleDefenceWidthForeground: Params.BuckleDefenceWidthBackground);
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      const float v = DistanceValues[x + y * Width] / scale;
      outImage->SetRed(x, y, 1.0f * v);
      outImage->SetGreen(x, y, 0.5f * v);
      outImage->SetBlue(x, y, 0.0f * v);
      outImage->SetAlpha(x, y, 1.0f);
    }
  }
}
