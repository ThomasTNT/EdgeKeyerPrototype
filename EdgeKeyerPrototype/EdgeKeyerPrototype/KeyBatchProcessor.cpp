#include "KeyBatchProcessor.h"


//************************************************************************
//*                                                                      *
//*                           KeyJobException                            *
//*                                                                      *
//*                  exception class for KeyBatchProcessor               *
//*                                                                      *
//************************************************************************

//************
// constructor
//************
imgproc::KeyJobException::KeyJobException(const std::string& errormessage) : ErrorMessage(errormessage)
{
  //std::cerr << ErrorMessage << std::endl;
}

//***********
// GetMessage
//***********
std::string imgproc::KeyJobException::GetMessage() const{
  return "KeyJobException: " + ErrorMessage;
}


//****************************************************************************
//*                                                                          *
//*                            KeyBatchProcessor                             *
//*                                                                          *
//*                                                                          *
//*                  class for batch processing the keying                   *
//****************************************************************************

//***********
// SetKeyJobs 
//***********
void imgproc::KeyBatchProcessor::SetKeyJobs(const std::vector<KeyJob>& jobs){
  Jobs = jobs;
}


//*******************
// Run
//
// Processes all Jobs
//*******************
void imgproc::KeyBatchProcessor::Run(const bool stopOnError){
  for each (KeyJob job in Jobs){

    MakeOutputDirectory(job.OutputDirectory);

    if (job.Type == KEYTYPE_EDGE_KEYER){
      RunEdgeKeyerJob(job, stopOnError);
    }

    else if (job.Type == KEYTYPE_GLOBAL_KEYER){
      RunGlobalKeyerJob(job, stopOnError);
    }

    else if (job.Type == KEYTYPE_BACK_LIGHT_PROC){
      RunBacklightJob(job, stopOnError);
    }

  }

}

//*****************
// RunEdgeKeyerJob
//*****************
void imgproc::KeyBatchProcessor::RunEdgeKeyerJob(const KeyJob& job, const bool stopOnError){

  std::vector<std::string> inFilenames = GetInputFilenames(job);
  if (inFilenames.empty()){
    std::cout << "Nothing to process!" << std::endl;
  }

  //--------------------------- get image data in advance -------------------------

  //open first image to get the parameters
  //open image and get parameters
  const std::string firstFileName = ttutil::FileBrowser::join(job.InputDirectory, inFilenames[0]);
  image::TTFileImage* const inImage = image::GetTTFileImageByEnding(firstFileName);
  inImage->Open(firstFileName);

  const unsigned int Width = inImage->Width();
  const unsigned int Height = inImage->Height();
  const unsigned int Channels = inImage->WholeChannels();

  inImage->Close();
  delete inImage;

  //-------------------------------- initializes keyer -------------------------------

  //initialize Keyer 
  imgproc::EdgeKeyer keyer;

  //sets the memory used 
  keyer.SetMaxRampLength(job.EgdeParams.Rampwidth);
  keyer.SetMaxImageDimensions(Width, Height, Channels);

  const size_t procBuffSize = keyer.GetProcessBufferSize();
  std::cout << "allocating memory " << (procBuffSize / 1024 / 1024) << " MB ... ";
  char * const procBuffer = new char[procBuffSize];
  keyer.SetProcessBuffers(procBuffer, procBuffSize);
  std::cout << "ok." << std::endl;

  keyer.SetParameters(job.EgdeParams);

  //-------------------------------- process all files  -------------------------------
  if (job.Start != KEYJOB_ALL && (inFilenames.size() < job.Start)){
     throw KeyJobException("A " + ttutil::StringUtil::int2string(job.Start) + "th element does not exist!");
  }

  for (unsigned int i = 0; i < inFilenames.size(); ++i){
    if (job.Start == KEYJOB_ALL || ((i + 1) >= job.Start)){
      if (job.Number == KEYJOB_ALL || (i + 1) < (job.Start + job.Number)){

        if (job.Number == KEYJOB_ALL && job.Testbblending == true){
          throw KeyJobException("Number is all, but Testblending is true. This is surely an error!");
        }

        const std::string filename = inFilenames[i];
        const std::string inFilename = ttutil::FileBrowser::join(job.InputDirectory, filename);
        const std::string outFilename =   job.ProcSuffix.empty() 
                                        ? ttutil::FileBrowser::join(job.OutputDirectory, filename)
                                        : ttutil::FileBrowser::join(job.OutputDirectory, ttutil::StringUtil::addSuffixAndKeepEnding(filename, job.ProcSuffix));
        //TODO add suffix later
        std::cout << "KeyBatchProcessor: process file EDGE: " << inFilename << std::endl;

        image::TTFileImage* const inImage = image::GetTTFileImageByEnding(inFilename);
        inImage->Open(inFilename);

        //create result image
        image::TTFileImage* const resultImage = image::GetTTFileImageByEnding(outFilename);
        resultImage->Create(Width, Height, image::RGBA, inImage->Datatype());

        //key file
        keyer.KeyImage(inImage, resultImage, nullptr, job.EdgeResult);

        //testblend image
        if (job.Testbblending){
          TestblendImageConstantBackground(resultImage, job.TestBack_R, job.TestBack_G, job.TestBack_B);
        }

        //write file and clean up
        resultImage->Save(outFilename);
        std::cout << "KeyBatchProcessor: saved file: " << outFilename << std::endl;

        delete resultImage;
        delete inImage;
      }
    }
  }

  delete[] procBuffer;
}

//*******************
// RunGlobalKeyerJob
//*******************
void imgproc::KeyBatchProcessor::RunGlobalKeyerJob(const KeyJob& job, const bool stopOnError){

  std::vector<std::string> inFilenames = GetInputFilenames(job);
  if (inFilenames.empty()){
    std::cout << "Nothing to process!" << std::endl;
  }

  //--------------------------- get image data in advance -------------------------

  //open first image to get the parameters
  //open image and get parameters
  const std::string firstFileName = ttutil::FileBrowser::join(job.InputDirectory, inFilenames[0]);
  image::TTFileImage* const inImage = image::GetTTFileImageByEnding(firstFileName);
  inImage->Open(firstFileName);

  const unsigned int Width = inImage->Width();
  const unsigned int Height = inImage->Height();
  const unsigned int Channels = inImage->WholeChannels();

  inImage->Close();
  delete inImage;

  //-------------------------------- initializes keyer -------------------------------

  //initialize Keyer 
  imgproc::GlobalKeyer keyer;

  //sets the memory used 
  keyer.SetMaxImageDimensions(Width, Height, Channels);

  const size_t procBuffSize = keyer.GetProcessBufferSize();
  std::cout << "allocating memory " << (procBuffSize / 1024 / 1024) << " MB ... ";
  char * const procBuffer = new char[procBuffSize];
  keyer.SetProcessBuffers(procBuffer, procBuffSize);
  std::cout << "ok." << std::endl;

  keyer.SetParameters(job.GlobalParams);

  //-------------------------------- process all files  -------------------------------
  if (job.Start != KEYJOB_INVALID_INT && (inFilenames.size() < job.Start)){
    throw KeyJobException("A " + ttutil::StringUtil::int2string(job.Start) + "th element does not exist!");
  }

  for (unsigned int i = 0; i < inFilenames.size(); ++i){
    if (job.Start == KEYJOB_INVALID_INT || ((i + 1) >= job.Start)){
      if (job.Number == KEYJOB_ALL || (i + 1) < (job.Start + job.Number)){

        if (job.Number == KEYJOB_ALL && job.Testbblending == true){
          throw KeyJobException("Number is all, but Testblending is true. This is surely an error!");
        }

        const std::string filename = inFilenames[i];
        const std::string inFilename = ttutil::FileBrowser::join(job.InputDirectory, filename);
        const std::string outFilename = job.ProcSuffix.empty()
          ? ttutil::FileBrowser::join(job.OutputDirectory, filename)
          : ttutil::FileBrowser::join(job.OutputDirectory, ttutil::StringUtil::addSuffixAndKeepEnding(filename, job.ProcSuffix));
        //TODO add suffix later
        std::cout << "KeyBatchProcessor: process file GLOBAL: " << inFilename << std::endl;

        image::TTFileImage* const inImage = image::GetTTFileImageByEnding(inFilename);
        inImage->Open(inFilename);

        //create result image
        image::TTFileImage* const resultImage = image::GetTTFileImageByEnding(outFilename);
        resultImage->Create(Width, Height, image::RGBA, inImage->Datatype());

        //key file
        keyer.KeyImage(inImage, resultImage, nullptr);

        //testblend image
        if (job.Testbblending){
          TestblendImageConstantBackground(resultImage, job.TestBack_R, job.TestBack_G, job.TestBack_B);
        }

        //write file and clean up
        resultImage->Save(outFilename);
        std::cout << "KeyBatchProcessor: saved file: " << outFilename << std::endl;

        delete resultImage;
        delete inImage;
      }
    }
  }

  delete[] procBuffer;
}

//*****************
// RunBacklightJob
//*****************
void imgproc::KeyBatchProcessor::RunBacklightJob(const KeyJob& job, const bool stopOnError){

}





//********************************************
// GetInputFilenames
//
// reads the input directory (non recursively)
//********************************************
std::vector<std::string> imgproc::KeyBatchProcessor::GetInputFilenames(const KeyJob& job){
  
  if (!ttutil::FileBrowser::isDir(job.InputDirectory)){
    throw KeyJobException(job.InputDirectory + " is not a directory!");
  }

  ttutil::FileBrowser fb;
  fb.setCurrDir(job.InputDirectory);
  std::vector<std::string> filenames = fb.filterFiles(job.InputFileMask);
  return filenames;
}

//*****************************************
// MakeOutputDirectory
//
// make output dir if it does not exist yet
//*****************************************
void imgproc::KeyBatchProcessor::MakeOutputDirectory(const std::string& outputDirectory){
  const bool success = ttutil::FileBrowser::makeDirRecursively(outputDirectory);
  if (!success){
    throw KeyJobException("Could not create directory " + outputDirectory + "!");
  }
}

//*****************************************
// TestblendImageConstantBackground
//
// blends image against test background
//*****************************************
void imgproc::KeyBatchProcessor::TestblendImageConstantBackground(image::TTImage * const image, const image::t_proc rb, const image::t_proc gb, const image::t_proc bb){
  if (image->AlphaChannels() == 0) return;
  for (unsigned int y = 0; y < image->Height(); ++y){
    for (unsigned int x = 0; x < image->Width(); ++x){

      const image::t_proc Rin = image->GetRed(x, y);
      const image::t_proc Gin = image->GetGreen(x, y);
      const image::t_proc Bin = image->GetBlue(x, y);
      const image::t_proc a = image->GetAlpha(x, y);

      const image::t_proc R = Rin * a + (1.0f - a) * rb;
      const image::t_proc G = Gin * a + (1.0f - a) * gb;
      const image::t_proc B = Bin * a + (1.0f - a) * bb;

      image->SetRed(x, y, R);
      image->SetGreen(x, y, G);
      image->SetBlue(x, y, B);
      image->SetAlpha(x, y, image::TTColorConv::ProcAlphaOpaque());

    }
  }
}
