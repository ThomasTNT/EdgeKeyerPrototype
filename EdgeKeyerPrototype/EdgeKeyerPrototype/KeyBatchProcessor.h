#ifndef IMGPROC_KEYBATCHPROCESSOR_H
#define IMGPROC_KEYBATCHPROCESSOR_H

#include <vector>
#include <string>
#include <algorithm>

#include "FileBrowser.h"

#include "TTImage.h"

#include "EdgeKeyer.h"
#include "GlobalKeyer.h"

namespace imgproc{

//************************************************************************
//*                                                                      *
//*                           KeyJobException                            *
//*                                                                      *
//*                  exception class for KeyBatchProcessor               *
//*                                                                      *
//************************************************************************
class KeyJobException{

  public:
    KeyJobException(const std::string& errormessage);
    std::string GetMessage() const;
  protected:
    std::string ErrorMessage;

};

//****************************************************************************
//*                                                                          *
//*                                 KeyJob                                   *
//*                                                                          *
//*                                                                          *
//*                         a key job representation                         *
//****************************************************************************
enum KeyJobType{ KEYTYPE_EDGE_KEYER, KEYTYPE_GLOBAL_KEYER, KEYTYPE_BACK_LIGHT_PROC };

const unsigned int KEYJOB_INVALID_INT = 0xFFFFFFFF;
const unsigned int KEYJOB_ALL = KEYJOB_INVALID_INT;

class KeyJob{

  public:

    KeyJobType Type = KEYTYPE_EDGE_KEYER;

    std::string InputDirectory = "";
    std::string InputFileMask = "*";
    std::string OutputDirectory = "";
    
    std::string ProcSuffix = "";

    unsigned int Start = KEYJOB_INVALID_INT;
    unsigned int Number = KEYJOB_INVALID_INT;

    imgproc::EdgeKeyerParams EgdeParams;
    imgproc::EdgeKeyResult EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;

    imgproc::GlobalKeyerParams GlobalParams;

    

    bool Testbblending = false;
    image::t_proc TestBack_R = 0;
    image::t_proc TestBack_G = 0;
    image::t_proc TestBack_B = 0;

};

//****************************************************************************
//*                                                                          *
//*                            KeyBatchProcessor                             *
//*                                                                          *
//*                                                                          *
//*                  class for batch processing the keying                   *
//****************************************************************************
class KeyBatchProcessor{
  
  public:

    //setter for jobs
    void SetKeyJobs(const std::vector<KeyJob>& jobs);

    //guess what is does ...
    void Run(const bool stopOnError);

  private:
  
    //actual methods to run a key job
    void RunEdgeKeyerJob(const KeyJob& job, const bool stopOnError);
    void RunGlobalKeyerJob(const KeyJob& job, const bool stopOnError);
    void RunBacklightJob(const KeyJob& job, const bool stopOnError);

    //reads the input directory(non recursively)
    std::vector<std::string> GetInputFilenames(const KeyJob& job);

    void MakeOutputDirectory(const std::string& outputDirectory);

    // blends image against test background
    void TestblendImageConstantBackground(image::TTImage * const image, const image::t_proc rb, const image::t_proc gb, const image::t_proc bb);

    std::vector<KeyJob> Jobs;

    std::vector<std::string> errorMessages; 

};




}

#endif
