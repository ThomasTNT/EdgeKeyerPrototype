#include <cstdlib>
#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>

#include "TTImage.h"

#include "EdgeKeyer.h"
#include "BacklightEdgeProcessor.h"
#include "SimpleKeyer.h"
#include "GlobalKeyer.h"


  //*********************
// TestKeyerChromaSingle
//
//
// Test single image
//***********************
void TestKeyerChromaSingle(){

  /*const std::string backgroundfilename = "P:\\testbilder\\himmel-wolken.bmp";

  //open background image
  image::TTBitmap backImage;
  backImage.Open(backgroundfilename);


  const std::string infilename = "P:\\testbilder\\greenscreentest\\Bmpcc_1_2014-02-13_2233_C0000_002635.bmp";
  const std::string outfilename = "P:\\testbilder\\greenscreentest_result.bmp";

 
  //open image and get parameters
  image::TTBitmap inImage;
  if (!inImage.Open(infilename)){
    std::cerr << "Could not open " << infilename << "!" << std::endl;
    return;
  }

  const unsigned int Width = inImage.Width();
  const unsigned int Height = inImage.Height();
  const unsigned int Channels = inImage.Channels();

  //create temp buffers
  U8* const imageOut = new U8[Width * Height * Channels];
  float * const alpha = new float[Width * Height];

  //---- loop ---- ???

  //create result image
  image::TTBitmap resultImage;
  resultImage.Create(Width, Height); //always RGB

  //create keyer 
  imgproc::EdgeKeyer keyer;

  //sets the memory used 
  keyer.SetMaxRampLength(10);
  keyer.SetMaxImageDimensions(Width, Height, Channels);

  const size_t procBuffSize = keyer.GetProcessBufferSize();
  std::cout << "allocating memory " << (procBuffSize / 1024 / 1024) << " MB ... ";
  char * const procBuffer = new char[procBuffSize];
  keyer.SetProcessBuffers(procBuffer, procBuffSize);
  std::cout << "ok." << std::endl;

  //sets the keying parameters
  imgproc::EdgeKeyerParams params;
  params.KeyType = imgproc::EK_ENUM_KEYTYPE_CHROMA_HUE; 
  params.Threshold = 70.0f / 255.0f; 
  params.AutoThresholdadjust = 0.0f; 
  params.AutoThresholdDivider = 7;
  params.Rampwidth = 10; 
  params.Sharpness = 3.0f;
  params.InnerTransparancyThreshold = 0.5f;

  keyer.SetParameters(params);

  //key image
  keyer.KeyImage(static_cast<U8*>(inImage.ImageData()), imageOut, alpha, Width, Height, Channels);

  keyer.CopyOutImageToResult(imageOut, static_cast<U8*>(resultImage.ImageData()), Width, Height); // to get the test image

  /*keyer.CombineImage(imageOut, alpha, static_cast<U8*>(backImage.ImageData()), 
                     static_cast<U8*>(resultImage.ImageData()), 
                     Width, Height, 
                     backImage.Width(), backImage.Height());*/
  /*
  //write result
  resultImage.Save(outfilename);

  //free used memory
  delete[] imageOut;
  delete[] alpha;
  delete[] procBuffer;


  */
}
//*******************
// TestKeyerSingle
//
//
// Test single image
//*******************
void TestKeyerSingle(){

  const std::string backgroundfilename = "P:\\testbilder\\himmel-wolken.bmp";

  //open background image
  image::TTFileImage* const backImage = image::GetTTFileImageByEnding(backgroundfilename);
  backImage->Open(backgroundfilename);

  //const std::string infilename = "P:\\testbilder\\janamosh00002.bmp";
  //const std::string outfilename = "P:\\testbilder\\janamosh00002_result.bmp";

  //const std::string infilename = "P:\\video\\ASGAIA\\videotests\\janamosh\\janamosh00134.bmp";
  //const std::string outfilename = "P:\\testbilder\\janamosh00134_result.bmp";

  //const std::string infilename = "P:\\C++\\Imagestuff\\tiffs\\draus_3taktmel_1542C12_00091373.tif";
  //const std::string outfilename = "P:\\C++\\Imagestuff\\tiffs\\resultkeytest.tif";

  //const std::string infilename = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_3taktmel_1542C12_denoise\\draus_3taktmel_1542C12_00091381.tif";
  const std::string infilename = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_thieleanf_1357C7_denoise\\draus_thieleanf_1357C7_00090028.tif";
  const std::string outfilename = "P:\\testbilder\\keyertestdr.tif";

  //open image and get parameters
  image::TTFileImage* inImage = image::GetTTFileImageByEnding(infilename);
  inImage->Open(infilename);

  const unsigned int Width = inImage->Width();
  const unsigned int Height = inImage->Height();
  const unsigned int Channels = inImage->WholeChannels();

  //create temp buffers
  image::TTSimpleMemoryImage* const imageOut = new image::TTSimpleMemoryImage;
  imageOut->Create(Width, Height, image::RGB, image::FLOAT32);

  image::TTSimpleMemoryImage* const alpha = new image::TTSimpleMemoryImage;
  alpha->Create(Width, Height, image::GRAYSCALE, image::FLOAT32);

  //---- loop ---- ???

  //create result image
  image::TTFileImage* resultImage = image::GetTTFileImageByEnding(outfilename);
  resultImage->Create(Width, Height, image::RGBA, inImage->Datatype());

  //create keyer 
  imgproc::EdgeKeyer keyer;

  //sets the memory used 
  keyer.SetMaxRampLength(10);
  keyer.SetMaxImageDimensions(Width, Height, Channels);

  const size_t procBuffSize = keyer.GetProcessBufferSize();
  std::cout << "allocating memory " << (procBuffSize / 1024 / 1024) << " MB ... ";
  char * const procBuffer = new char[procBuffSize];
  keyer.SetProcessBuffers(procBuffer, procBuffSize);
  std::cout << "ok." << std::endl;

  //sets the keying parameters
  imgproc::EdgeKeyerParams params;
  params.KeyerParams.KeyerType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH; 
  params.KeyerParams.GainR = 0.0f;
  params.KeyerParams.GainG = 0.0f;
  params.KeyerParams.GainB = 1.0f;

  params.Threshold = 0.8f; 
  params.AutoThresholdadjust = -0.04f;// +0.018f;  //0.0f
  params.MedianFilterSize = 1; //2
  params.AutoThresholdDivider = 7;
  params.Rampwidth = 10; 
  params.ForegroundBydefinition = 0.75;
  params.InnerTransparancyThreshold = 0.5;
  params.DesaturationDarkerFactor = 1.0f;

  params.Sharpness = 2; //define hard egdes! 

  keyer.SetParameters(params);

  //key image
  keyer.KeyImage(inImage, imageOut, alpha, imgproc::KEYRESULT_KEYED_IMAGE);//KEYRESULT_KEYED_IMAGE, KEYRESULT_FOREGROUNDVALUES


  /*for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      float r = imageOut->GetRed(x, y);
      float g = imageOut->GetGreen(x, y);
      float b = imageOut->GetBlue(x, y);
      if (r < 0 || g < 0 || b < 0){
        //std::cout << "Kleiner als 0: " << x << ", " << y << ": " << r << ", " << g << ", " << b << std::endl;
        imageOut->SetRed(x, y, 1.0);
      }
      if (r == 0 || g == 0 || b == 0){
        //std::cout << "Kleiner als 0: " << x << ", " << y << ": " << r << ", " << g << ", " << b << std::endl;
        imageOut->SetGreen(x, y, 1.0);
      }
    }
  }

  std::cout << "imageOut: " << imageOut->GetRed(740, 401) << " " << imageOut->GetGreen(740, 401) << " " << imageOut->GetBlue(740, 401) << " " << std::endl;

  image::TTFileImage* resultImage1 = GetTTFileImageByEnding(outfilename);
  resultImage1->Create(Width, Height, image::RGBA, inImage->Datatype());

 
  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      float v = alpha->GetGray(x, y);
      if (v < 0){
        //std::cout << "Kleiner als 0: " << x << " " << y << ": " << v << std::endl;
      }
    }
  }

  for (unsigned int y = 0; y < Height; ++y){
    for (unsigned int x = 0; x < Width; ++x){
      if (x == 740 && y == 410){
        std::cout << "copy: " << x << ", " << y << ": " << std::endl;
      }
      float r = imageOut->GetRed(x, y);
      float g = imageOut->GetGreen(x, y);
      float b = imageOut->GetBlue(x, y);

      resultImage1->SetRed(x, y, r);
      resultImage1->SetGreen(x, y, g);
      resultImage1->SetBlue(x, y, b);
      
      if (x == 740 && y == 410){
        std::cout << "copy: " << x << ", " << y << ": " << r << ", " << g << ", " << b << std::endl;
      }
      if (r < 0 || g < 0 || b < 0){
        //std::cout << "Kleiner als 0: " << x << ", " << y << ": " << r << ", " << g << ", " << b << std::endl;
        resultImage1->SetRed(x, y, 1.0);
      }
      if (r == 0 || g == 0 || b == 0){
        //std::cout << "Kleiner als 0: " << x << ", " << y << ": " << r << ", " << g << ", " << b << std::endl;
        resultImage1->SetGreen(x, y, 1.0);
      }
    }
  }
  */
  resultImage->CopyImage(*imageOut);
  resultImage->CopyAlphaFromGray(*alpha);

  //std::cout << "resultImage: " << resultImage1->GetRed(740, 410) << " " << resultImage1->GetGreen(740, 410) << " " << resultImage1->GetBlue(740, 410) << " " << std::endl;

  /*keyer.CombineImage(imageOut, alpha, static_cast<U8*>(backImage.ImageData()), 
                     static_cast<U8*>(resultImage.ImageData()), 
                     Width, Height, 
                     backImage.Width(), backImage.Height());*/

  //write result
  resultImage->Save(outfilename);

  //delete objects and used memory
  delete resultImage;
  delete inImage;
  delete backImage;
  delete imageOut;
  delete alpha;
  delete[] procBuffer;
}

//*******************
// KeySequence
//
//
// Test single image
//*******************
 void KeySequence(const std::string infilenamePrefix,
                  const std::string infilenameSuffix,
                  const unsigned int from,
                  const unsigned int to,
                  const unsigned int inDigits,
                  const std::string outfilenamePrefix,
                  const std::string outfilenameSuffix,
                  const unsigned int outDigits)
{
  const std::string backgroundfilename = "P:\\testbilder\\himmel-wolken.bmp";

  //open background image
  image::TTFileImage* const backImage = image::GetTTFileImageByEnding(backgroundfilename);
  backImage->Open(backgroundfilename);

  //open first image to get the dimensions
  std::stringstream ss;
  ss << std::setw(inDigits) << std::setfill('0') << from;
  const std::string numberstr = ss.str();
  const std::string firstImageName = infilenamePrefix + numberstr + infilenameSuffix;

  //open image and get parameters
  image::TTFileImage* inImage1 = image::GetTTFileImageByEnding(firstImageName);
  if (!inImage1->Open(firstImageName)){
    std::cerr << "Could not open " << firstImageName << "!" << std::endl;
    return;
  }

  const unsigned int Width = inImage1->Width();
  const unsigned int Height = inImage1->Height();
  const unsigned int Channels = inImage1->WholeChannels();
  inImage1->Close();
  delete inImage1;


  //create temp buffers
  /*U8* const imageOut = new U8[Width * Height * Channels];
  float * const alpha = new float[Width * Height];

  //create keyer 
  imgproc::EdgeKeyer keyer;

  //sets the memory used 
  keyer.SetMaxRampLength(10);
  keyer.SetMaxImageDimensions(Width, Height, Channels);

  const size_t procBuffSize = keyer.GetProcessBufferSize();
  std::cout << "allocating memory " << (procBuffSize / 1024 / 1024) << " MB ... ";
  char * const procBuffer = new char[procBuffSize];
  keyer.SetProcessBuffers(procBuffer, procBuffSize);
  std::cout << "ok." << std::endl;

  //sets the keying parameters
  imgproc::EdgeKeyerParams params;
  params.KeyType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH; 
  params.Threshold = 177.0f / 255.0f; 
  params.AutoThresholdadjust = 0.0f; 
  params.AutoThresholdDivider = 7;
  params.Rampwidth = 10; 
  keyer.SetParameters(params);

  //LOOP 
  for (unsigned int imageNo = from; imageNo <= to; ++imageNo){

    std::stringstream ssIn;
    ssIn << std::setw(inDigits) << std::setfill('0') << imageNo;
    const std::string numberstrIn = ssIn.str();
    const std::string infilename = infilenamePrefix + numberstrIn + infilenameSuffix;

    std::stringstream ssOut;
    ssOut << std::setw(inDigits) << std::setfill('0') << imageNo;
    const std::string numberstrOut = ssOut.str();
    const std::string outfilename = outfilenamePrefix + numberstrOut + outfilenameSuffix;

    std::cout << "process: " << infilename << std::endl;

    image::TTBitmap inImage;
    if (!inImage.Open(infilename)){
      std::cerr << "Could not open " << infilename << "!" << std::endl;
      return;
    }

    //create result image
    image::TTBitmap resultImage;
    resultImage.Create(Width, Height); //always RGB

    //key image
    keyer.KeyImage(inImage, imageOut, alpha, Width, Height, Channels);

    keyer.CopyOutImageToResult(imageOut, static_cast<U8*>(resultImage.ImageData()), Width, Height); // to get the test image
    */
    /*keyer.CombineImage(imageOut, alpha, static_cast<U8*>(backImage.ImageData()), 
                       static_cast<U8*>(resultImage.ImageData()), 
                       Width, Height, 
                       backImage.Width(), backImage.Height());

    //write result
    //resultImage.Save(outfilename);
  }*/
 /*
  delete backImage;

  //free used memory
  delete[] imageOut;
  delete[] alpha;
  delete[] procBuffer;

  */

 }

 //***********************
 // TestBacklightHandling
 //
 //
 // Test single image
 //***********************
 void TestBacklightHandling(){
   //open image and get parameters
   const std::string infilename = "P:\\C++\\Imagestuff\\tiffs\\alphamask_for_edge.tif"; 
   image::TTFileImage* inImage = image::GetTTFileImageByEnding(infilename);
   inImage->Open(infilename);

   const unsigned int Width = inImage->Width();
   const unsigned int Height = inImage->Height();
   const unsigned int Channels = inImage->WholeChannels();

   //create result image
   const std::string resultfilename = "P:\\C++\\Imagestuff\\tiffs\\resultalpha.tif";
   image::TTFileImage* resultImage = image::GetTTFileImageByEnding(resultfilename);
   resultImage->Create(Width, Height, image::RGB, inImage->Datatype());

   imgproc::BacklightEdgeProcessor proc;

   //sets the memory used 
   proc.SetMaxRampLength(20); //more than doubled max ramp length of edgekeyer
   proc.SetMaxImageDimensions(Width, Height, Channels);

   //sets memory
   const size_t procBuffSize = proc.GetProcessBufferSize();
   std::cout << "allocating memory " << (procBuffSize / 1024 / 1024) << " MB ... ";
   char * const procBuffer = new char[procBuffSize];
   proc.SetProcessBuffers(procBuffer, procBuffSize);
   std::cout << "ok." << std::endl;

   proc.CalcBacklightMask(inImage, resultImage);

   //write result
   resultImage->Save(resultfilename);

   //free resources
   delete resultImage;
   delete inImage;
 }


 //***********************
 // TestSimpleKeyer
 //
 //
 // Test single image
 //***********************
 void TestSimpleKeyer(){

   //const std::string infilename = "P:\\C++\\Imagestuff\\tiffs\\draus_3taktmel_1542C12_00091373.tif";

   //const std::string infilename = "P:\\C++\\Imagestuff\\tiffs\\haaregross.tif";
   //const std::string infilename = "P:\\C++\\Imagestuff\\tiffs\\vongimp.tif";
   //const std::string outfilename = "P:\\C++\\Imagestuff\\tiffs\\resultsimpekeytest.tif";
   //const std::string outfilename = "P:\\C++\\Imagestuff\\tiffs\\vonmir.tif";

   //const std::string infilename = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_3taktmel_1542C12_denoise\\draus_3taktmel_1542C12_00091381.tif";
   const std::string infilename = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_thieleanf_1357C7_denoise\\draus_thieleanf_1357C7_00090028.tif";
   const std::string outfilename = "P:\\testbilder\\keyertestsdr.tif";

   //open image and get parameters
   image::TTFileImage* inImage = image::GetTTFileImageByEnding(infilename);
   inImage->Open(infilename);

   const unsigned int Width = inImage->Width();
   const unsigned int Height = inImage->Height();
   const unsigned int Channels = inImage->WholeChannels();

   //---- loop ---- ???

   //create result image
   image::TTFileImage* resultImage = image::GetTTFileImageByEnding(outfilename);
   resultImage->Create(Width, Height, image::RGBA, image::INT8);// inImage->Datatype());

   //create keyer 
   //imgproc::SimpleKeyer keyer;
   //imgproc::SimpleKeyerParams params;
   imgproc::GlobalKeyer keyer;
   imgproc::GlobalKeyerParams params;

   //himmel
   params.BackgroundR = image::TTColorConv::ProcFromU8(255);
   params.BackgroundG = image::TTColorConv::ProcFromU8(247);
   params.BackgroundB = image::TTColorConv::ProcFromU8(240);
   //haare (at border)
   //params.ForegroundR = image::TTColorConv::ProcFromU8(132);
   //params.ForegroundG = image::TTColorConv::ProcFromU8(119);
   //params.ForegroundB = image::TTColorConv::ProcFromU8(113);
   params.ForegroundR = image::TTColorConv::ProcFromU8(117);
   params.ForegroundG = image::TTColorConv::ProcFromU8(87);
   params.ForegroundB = image::TTColorConv::ProcFromU8(95);

   //haare (darker)
   params.ForegroundDarkestR = image::TTColorConv::ProcFromU8(71);
   params.ForegroundDarkestG = image::TTColorConv::ProcFromU8(60);
   params.ForegroundDarkestB = image::TTColorConv::ProcFromU8(51);
   params.DarkerAdjustment = 0.4f;
   params.BuckleDefenceWidthBackground = 8;
   params.BuckleDefenceWidthForeground = 6;

   params.DetailRadius = 8.0f;
   params.DetailAmount = 0.5f;
   params.DetailOffset = 0.0f;

   keyer.SetParameters(params);

   keyer.SetMaxImageDimensions(Width, Height, Channels);

   //sets memory
   const size_t procBuffSize = keyer.GetProcessBufferSize();
   std::cout << "allocating memory " << (procBuffSize / 1024 / 1024) << " MB ... ";
   char * const procBuffer = new char[procBuffSize];
   keyer.SetProcessBuffers(procBuffer, procBuffSize);
   std::cout << "ok." << std::endl;

   //key image
   keyer.KeyImage(inImage, resultImage, nullptr);
   //resultImage->CopyImage(*inImage);

   //write result
   resultImage->Save(outfilename);

   //delete objects and used memory
   delete resultImage;
   delete inImage;
  
 }



//*******************
// MAIN for testing
//*******************
int main_old(int argc, char *argv[])
{    
  std::cout << "Start " << std::endl;
  
  const unsigned int what = 1;

  if (what == 1){
    TestKeyerSingle();
  }
  else if (what == 2){
    KeySequence("P:\\video\\ASGAIA\\videotests\\janamosh\\janamosh", 
                ".bmp", 
                0, 134, 5, 
                "P:\\video\\ASGAIA\\videotests\\janamosh_keytest1\\janamosh_keytest1_",
                ".bmp",
                5);
  }
  else if (what == 3){
    TestKeyerChromaSingle();
  }
  else if (what == 4){
    TestBacklightHandling();
  }

  else if (what == 5){
    TestSimpleKeyer();
  }

  std::cout << "Ready!" << std::endl;
  char c;
  std::cin >> c;
  return EXIT_SUCCESS;
}
