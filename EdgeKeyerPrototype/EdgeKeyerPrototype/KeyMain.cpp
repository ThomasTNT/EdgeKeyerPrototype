#include <iostream>

#include "KeyBatchProcessor.h"



//*******************
// MAIN for testing
//*******************
int main(int argc, char *argv[])
{
  //manual jobdefinions

  //ANFANG

  //draus_thieleanf_1357C7_EDGE
  imgproc::KeyJob draus_thieleanf_1357C7_EDGE;
  //draus_thieleanf_1357C7_EDGE.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_thieleanf_1357C7_denoise";
  draus_thieleanf_1357C7_EDGE.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_thieleanf_1357C7_denoise";
  draus_thieleanf_1357C7_EDGE.InputFileMask = "*.tif";
  //draus_thieleanf_1357C7_EDGE.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_thieleanf_1357C7_egde\\";
  draus_thieleanf_1357C7_EDGE.OutputDirectory = "Fq:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_thieleanf_1357C7_egde\\";
  draus_thieleanf_1357C7_EDGE.ProcSuffix = "";
  draus_thieleanf_1357C7_EDGE.Start = imgproc::KEYJOB_ALL;
  draus_thieleanf_1357C7_EDGE.Number = imgproc::KEYJOB_ALL;

  draus_thieleanf_1357C7_EDGE.Type = imgproc::KEYTYPE_EDGE_KEYER; // imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_thieleanf_1357C7_EDGE.EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;

  //key signal generation  
  draus_thieleanf_1357C7_EDGE.EgdeParams.KeyerParams.KeyerType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH;
  draus_thieleanf_1357C7_EDGE.EgdeParams.KeyerParams.GainR = 0.0f;
  draus_thieleanf_1357C7_EDGE.EgdeParams.KeyerParams.GainG = 0.0f;
  draus_thieleanf_1357C7_EDGE.EgdeParams.KeyerParams.GainB = 1.0f;

  //thresholding
  draus_thieleanf_1357C7_EDGE.EgdeParams.Threshold = 0.8f; //used only for plausibility
  draus_thieleanf_1357C7_EDGE.EgdeParams.AutoThresholdDivider = 7;
  draus_thieleanf_1357C7_EDGE.EgdeParams.AutoThresholdadjust = -0.04f;// +0.018f;  //0.0f
  draus_thieleanf_1357C7_EDGE.EgdeParams.MedianFilterSize = 1; //2

  //egde detection parameters
  draus_thieleanf_1357C7_EDGE.EgdeParams.Rampwidth = 10;
  draus_thieleanf_1357C7_EDGE.EgdeParams.ForegroundBydefinition = 0.75;
  draus_thieleanf_1357C7_EDGE.EgdeParams.InnerTransparancyThreshold = 0.5;
  draus_thieleanf_1357C7_EDGE.EgdeParams.Sharpness = 2; //define hard egdes at 2!

  //rendering 
  draus_thieleanf_1357C7_EDGE.EgdeParams.DesaturationDarkerFactor = 0.7f;
  draus_thieleanf_1357C7_EDGE.EgdeParams.SmallDetailsSize = 1;
  draus_thieleanf_1357C7_EDGE.EgdeParams.SmallDetailsSizeTolerance = 3;
  draus_thieleanf_1357C7_EDGE.EgdeParams.SmallDetailsTransparency = 0.6f;

  //preview
  draus_thieleanf_1357C7_EDGE.Testbblending = false;
  draus_thieleanf_1357C7_EDGE.TestBack_R = 0.0f;
  draus_thieleanf_1357C7_EDGE.TestBack_G = 0.01f;
  draus_thieleanf_1357C7_EDGE.TestBack_B = 0.2f;


  imgproc::KeyJob draus_thieleanf_1357C7_EDGE2 = draus_thieleanf_1357C7_EDGE;
  draus_thieleanf_1357C7_EDGE2.ProcSuffix = "";
  draus_thieleanf_1357C7_EDGE2.EgdeParams.DesaturationDarkerFactor = 1.0f;
  draus_thieleanf_1357C7_EDGE2.EgdeParams.Rampwidth = 10;
  draus_thieleanf_1357C7_EDGE2.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_thieleanf_1357C7_egdedarker\\";
  draus_thieleanf_1357C7_EDGE2.EgdeParams.Sharpness = 15;
  draus_thieleanf_1357C7_EDGE2.Testbblending = false;
  draus_thieleanf_1357C7_EDGE2.Start = 1;
  draus_thieleanf_1357C7_EDGE2.Number = 300;

  imgproc::KeyJob draus_thieleanf_1357C7_Drums = draus_thieleanf_1357C7_EDGE;
  draus_thieleanf_1357C7_Drums.ProcSuffix = "_drums";
  draus_thieleanf_1357C7_Drums.EgdeParams.DesaturationDarkerFactor = 0.0f;
  draus_thieleanf_1357C7_Drums.EgdeParams.Rampwidth = 10;
  draus_thieleanf_1357C7_Drums.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_thieleanf_1357C7_drums\\";
  draus_thieleanf_1357C7_Drums.EgdeParams.Sharpness = 2;
  draus_thieleanf_1357C7_Drums.EgdeParams.Threshold = 0.8f; //used only for plausibility
  draus_thieleanf_1357C7_Drums.EgdeParams.AutoThresholdDivider = 15;
  draus_thieleanf_1357C7_Drums.EgdeParams.AutoThresholdadjust = -0.02f;// +0.018f;  //0.0f
  draus_thieleanf_1357C7_Drums.EgdeParams.MedianFilterSize = 0; //2

  draus_thieleanf_1357C7_Drums.Testbblending = false;
  draus_thieleanf_1357C7_Drums.Start = 1;
  draus_thieleanf_1357C7_Drums.Number = 300;



  imgproc::KeyJob draus_thieleanf_1357C7_Global;
  draus_thieleanf_1357C7_Global.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_thieleanf_1357C7_denoise";
  draus_thieleanf_1357C7_Global.InputFileMask = "*.tif";
  draus_thieleanf_1357C7_Global.OutputDirectory = "Fd:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_thieleanf_1357C7_hair\\";
  draus_thieleanf_1357C7_Global.ProcSuffix = "_HAIR_DARKER";
  draus_thieleanf_1357C7_Global.Start = 90;
  draus_thieleanf_1357C7_Global.Number = imgproc::KEYJOB_ALL;

  draus_thieleanf_1357C7_Global.Type = imgproc::KEYTYPE_GLOBAL_KEYER;

  //COLOR SETTINGS
  //himmel
  draus_thieleanf_1357C7_Global.GlobalParams.BackgroundR = image::TTColorConv::ProcFromU8(229);
  draus_thieleanf_1357C7_Global.GlobalParams.BackgroundG = image::TTColorConv::ProcFromU8(221);
  draus_thieleanf_1357C7_Global.GlobalParams.BackgroundB = image::TTColorConv::ProcFromU8(211);
  //haare (at border)
  draus_thieleanf_1357C7_Global.GlobalParams.ForegroundR = image::TTColorConv::ProcFromU8(139);
  draus_thieleanf_1357C7_Global.GlobalParams.ForegroundG = image::TTColorConv::ProcFromU8(113);
  draus_thieleanf_1357C7_Global.GlobalParams.ForegroundB = image::TTColorConv::ProcFromU8(87);
  //haare (darker)
  draus_thieleanf_1357C7_Global.GlobalParams.ForegroundDarkestR = image::TTColorConv::ProcFromU8(94);
  draus_thieleanf_1357C7_Global.GlobalParams.ForegroundDarkestG = image::TTColorConv::ProcFromU8(77);
  draus_thieleanf_1357C7_Global.GlobalParams.ForegroundDarkestB = image::TTColorConv::ProcFromU8(51);

  //darker
  draus_thieleanf_1357C7_Global.GlobalParams.DarkerAdjustment = 0.65f;
  draus_thieleanf_1357C7_Global.GlobalParams.BuckleDefenceWidthBackground = 8;
  draus_thieleanf_1357C7_Global.GlobalParams.BuckleDefenceWidthForeground = 8;

  //details enhancements
  draus_thieleanf_1357C7_Global.GlobalParams.DetailRadius = 5.0f;
  draus_thieleanf_1357C7_Global.GlobalParams.DetailAmount = 0.4f;
  draus_thieleanf_1357C7_Global.GlobalParams.DetailOffset = -0.1f;


  //preview
  draus_thieleanf_1357C7_Global.Testbblending = false;
  draus_thieleanf_1357C7_Global.TestBack_R = 0.0f;
  draus_thieleanf_1357C7_Global.TestBack_G = 0.01f;
  draus_thieleanf_1357C7_Global.TestBack_B = 0.2f;

  //ANFANG MELODIE
  //*******************************************************************************************************************************
  imgproc::KeyJob draus_hornfisch_1535C4_HairThiele;
  draus_hornfisch_1535C4_HairThiele.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_hornfisch_1535C4_denoise\\";
  draus_hornfisch_1535C4_HairThiele.InputFileMask = "*.tif";
  draus_hornfisch_1535C4_HairThiele.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_hornfisch_1535C4_hairthiele\\";
  draus_hornfisch_1535C4_HairThiele.ProcSuffix = "_HAIR_TH";
  draus_hornfisch_1535C4_HairThiele.Type = imgproc::KEYTYPE_GLOBAL_KEYER;

  draus_hornfisch_1535C4_HairThiele.GlobalParams.BackgroundR = image::TTColorConv::ProcFromU8(251);
  draus_hornfisch_1535C4_HairThiele.GlobalParams.BackgroundG = image::TTColorConv::ProcFromU8(244);
  draus_hornfisch_1535C4_HairThiele.GlobalParams.BackgroundB = image::TTColorConv::ProcFromU8(233);
  
  draus_hornfisch_1535C4_HairThiele.GlobalParams.ForegroundR = image::TTColorConv::ProcFromU8(127);
  draus_hornfisch_1535C4_HairThiele.GlobalParams.ForegroundG = image::TTColorConv::ProcFromU8(111);
  draus_hornfisch_1535C4_HairThiele.GlobalParams.ForegroundB = image::TTColorConv::ProcFromU8(99);
  draus_hornfisch_1535C4_HairThiele.GlobalParams.ForegroundDarkestR = image::TTColorConv::ProcFromU8(101);
  draus_hornfisch_1535C4_HairThiele.GlobalParams.ForegroundDarkestG = image::TTColorConv::ProcFromU8(96);
  draus_hornfisch_1535C4_HairThiele.GlobalParams.ForegroundDarkestB = image::TTColorConv::ProcFromU8(75);
  draus_hornfisch_1535C4_HairThiele.GlobalParams.DarkerAdjustment = 0.65f;
  draus_hornfisch_1535C4_HairThiele.GlobalParams.BuckleDefenceWidthBackground = 8;
  draus_hornfisch_1535C4_HairThiele.GlobalParams.BuckleDefenceWidthForeground = 8;

  draus_hornfisch_1535C4_HairThiele.GlobalParams.DetailRadius = 5.0f;
  draus_hornfisch_1535C4_HairThiele.GlobalParams.DetailAmount = 0.4f;
  draus_hornfisch_1535C4_HairThiele.GlobalParams.DetailOffset = -0.1f;


  draus_hornfisch_1535C4_HairThiele.Start = 1;// 406 - 244;
  draus_hornfisch_1535C4_HairThiele.Number = imgproc::KEYJOB_ALL;

  draus_hornfisch_1535C4_HairThiele.Testbblending = false;
  draus_hornfisch_1535C4_HairThiele.TestBack_R = 0.0f;
  draus_hornfisch_1535C4_HairThiele.TestBack_G = 0.01f;
  draus_hornfisch_1535C4_HairThiele.TestBack_B = 0.2f;

  imgproc::KeyJob draus_hornfisch_1535C4_HairHorn;
  draus_hornfisch_1535C4_HairHorn.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_hornfisch_1535C4_denoise\\";
  draus_hornfisch_1535C4_HairHorn.InputFileMask = "*.tif";
  draus_hornfisch_1535C4_HairHorn.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_hornfisch_1535C4_hairhorn\\";
  draus_hornfisch_1535C4_HairHorn.ProcSuffix = "_HAIR_HO";
  draus_hornfisch_1535C4_HairHorn.Type = imgproc::KEYTYPE_GLOBAL_KEYER;

  draus_hornfisch_1535C4_HairHorn.GlobalParams.BackgroundR = image::TTColorConv::ProcFromU8(239);
  draus_hornfisch_1535C4_HairHorn.GlobalParams.BackgroundG = image::TTColorConv::ProcFromU8(235);
  draus_hornfisch_1535C4_HairHorn.GlobalParams.BackgroundB = image::TTColorConv::ProcFromU8(226);

  draus_hornfisch_1535C4_HairHorn.GlobalParams.ForegroundR = image::TTColorConv::ProcFromU8(123);
  draus_hornfisch_1535C4_HairHorn.GlobalParams.ForegroundG = image::TTColorConv::ProcFromU8(108);
  draus_hornfisch_1535C4_HairHorn.GlobalParams.ForegroundB = image::TTColorConv::ProcFromU8(93);

  draus_hornfisch_1535C4_HairHorn.GlobalParams.ForegroundDarkestR = image::TTColorConv::ProcFromU8(123);
  draus_hornfisch_1535C4_HairHorn.GlobalParams.ForegroundDarkestG = image::TTColorConv::ProcFromU8(108);
  draus_hornfisch_1535C4_HairHorn.GlobalParams.ForegroundDarkestB = image::TTColorConv::ProcFromU8(93);

  draus_hornfisch_1535C4_HairHorn.GlobalParams.DarkerAdjustment = 0.65f;
  draus_hornfisch_1535C4_HairHorn.GlobalParams.BuckleDefenceWidthBackground = 8;
  draus_hornfisch_1535C4_HairHorn.GlobalParams.BuckleDefenceWidthForeground = 8;

  draus_hornfisch_1535C4_HairHorn.GlobalParams.DetailRadius = 5.0f;
  draus_hornfisch_1535C4_HairHorn.GlobalParams.DetailAmount = 0.4f;
  draus_hornfisch_1535C4_HairHorn.GlobalParams.DetailOffset = -0.32f;


  draus_hornfisch_1535C4_HairHorn.Start = 1;// 406 - 244;
  draus_hornfisch_1535C4_HairHorn.Number = imgproc::KEYJOB_ALL;

  draus_hornfisch_1535C4_HairHorn.Testbblending = false;
  draus_hornfisch_1535C4_HairHorn.TestBack_R = 0.0f;
  draus_hornfisch_1535C4_HairHorn.TestBack_G = 0.01f;
  draus_hornfisch_1535C4_HairHorn.TestBack_B = 0.2f;

  imgproc::KeyJob draus_hornfisch_1535C4_HairHorn2;
  draus_hornfisch_1535C4_HairHorn2.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_hornfisch_1535C4_denoise\\";
  draus_hornfisch_1535C4_HairHorn2.InputFileMask = "*.tif";
  draus_hornfisch_1535C4_HairHorn2.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_hornfisch_1535C4_hairhorn2\\";
  draus_hornfisch_1535C4_HairHorn2.ProcSuffix = "_HAIR_HOZ";
  draus_hornfisch_1535C4_HairHorn2.Type = imgproc::KEYTYPE_GLOBAL_KEYER;

  draus_hornfisch_1535C4_HairHorn2.GlobalParams.BackgroundR = image::TTColorConv::ProcFromU8(255);
  draus_hornfisch_1535C4_HairHorn2.GlobalParams.BackgroundG = image::TTColorConv::ProcFromU8(255);
  draus_hornfisch_1535C4_HairHorn2.GlobalParams.BackgroundB = image::TTColorConv::ProcFromU8(251);

  draus_hornfisch_1535C4_HairHorn2.GlobalParams.ForegroundR = image::TTColorConv::ProcFromU8(201);
  draus_hornfisch_1535C4_HairHorn2.GlobalParams.ForegroundG = image::TTColorConv::ProcFromU8(184);
  draus_hornfisch_1535C4_HairHorn2.GlobalParams.ForegroundB = image::TTColorConv::ProcFromU8(164);

  draus_hornfisch_1535C4_HairHorn2.GlobalParams.ForegroundDarkestR = image::TTColorConv::ProcFromU8(123);
  draus_hornfisch_1535C4_HairHorn2.GlobalParams.ForegroundDarkestG = image::TTColorConv::ProcFromU8(108);
  draus_hornfisch_1535C4_HairHorn2.GlobalParams.ForegroundDarkestB = image::TTColorConv::ProcFromU8(93);

  draus_hornfisch_1535C4_HairHorn2.GlobalParams.DarkerAdjustment = 0.65f;
  draus_hornfisch_1535C4_HairHorn2.GlobalParams.BuckleDefenceWidthBackground = 8;
  draus_hornfisch_1535C4_HairHorn2.GlobalParams.BuckleDefenceWidthForeground = 8;

  draus_hornfisch_1535C4_HairHorn2.GlobalParams.DetailRadius = 5.0f;
  draus_hornfisch_1535C4_HairHorn2.GlobalParams.DetailAmount = 0.4f;
  draus_hornfisch_1535C4_HairHorn2.GlobalParams.DetailOffset = -0.32f;


  draus_hornfisch_1535C4_HairHorn2.Start = 1;// 406 - 244;
  draus_hornfisch_1535C4_HairHorn2.Number =  imgproc::KEYJOB_ALL;

  draus_hornfisch_1535C4_HairHorn2.Testbblending = false;
  draus_hornfisch_1535C4_HairHorn2.TestBack_R = 0.0f;
  draus_hornfisch_1535C4_HairHorn2.TestBack_G = 0.01f;
  draus_hornfisch_1535C4_HairHorn2.TestBack_B = 0.2f;



  //draus_thieleanf_1357C7_EDGE
  imgproc::KeyJob draus_hornfisch_1535C4_EDGE;
  draus_hornfisch_1535C4_EDGE.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_hornfisch_1535C4_denoise";
  draus_hornfisch_1535C4_EDGE.InputFileMask = "*.tif";
  draus_hornfisch_1535C4_EDGE.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_hornfisch_1535C4_egde\\";
  draus_hornfisch_1535C4_EDGE.ProcSuffix = "_EDGE";
  draus_hornfisch_1535C4_EDGE.Start = 1;// 406 - 244;//imgproc::KEYJOB_ALL;
  draus_hornfisch_1535C4_EDGE.Number = imgproc::KEYJOB_ALL;
  draus_hornfisch_1535C4_EDGE.Type = imgproc::KEYTYPE_EDGE_KEYER; // imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_hornfisch_1535C4_EDGE.EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;
  draus_hornfisch_1535C4_EDGE.EgdeParams.KeyerParams.KeyerType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH;
  draus_hornfisch_1535C4_EDGE.EgdeParams.KeyerParams.GainR = 0.0f;
  draus_hornfisch_1535C4_EDGE.EgdeParams.KeyerParams.GainG = 0.0f;
  draus_hornfisch_1535C4_EDGE.EgdeParams.KeyerParams.GainB = 1.0f;
  draus_hornfisch_1535C4_EDGE.EgdeParams.Threshold = 0.8f; //used only for plausibility
  draus_hornfisch_1535C4_EDGE.EgdeParams.AutoThresholdDivider = 15;
  draus_hornfisch_1535C4_EDGE.EgdeParams.AutoThresholdadjust = -0.00f;// +0.018f;  //0.0f
  draus_hornfisch_1535C4_EDGE.EgdeParams.MedianFilterSize = 1; //2
  draus_hornfisch_1535C4_EDGE.EgdeParams.Rampwidth = 10;
  draus_hornfisch_1535C4_EDGE.EgdeParams.ForegroundBydefinition = 0.75;
  draus_hornfisch_1535C4_EDGE.EgdeParams.InnerTransparancyThreshold = 0.5;
  draus_hornfisch_1535C4_EDGE.EgdeParams.Sharpness = 3; //define hard egdes at 2!
  draus_hornfisch_1535C4_EDGE.EgdeParams.DesaturationDarkerFactor = 0.2f;
  draus_hornfisch_1535C4_EDGE.EgdeParams.SmallDetailsSize = 2;
  draus_hornfisch_1535C4_EDGE.EgdeParams.SmallDetailsSizeTolerance = 6;
  draus_hornfisch_1535C4_EDGE.EgdeParams.SmallDetailsTransparency = 0.8f;
  draus_hornfisch_1535C4_EDGE.Testbblending = false;
  draus_hornfisch_1535C4_EDGE.TestBack_R = 0.0f;
  draus_hornfisch_1535C4_EDGE.TestBack_G = 0.01f;
  draus_hornfisch_1535C4_EDGE.TestBack_B = 0.2f;

  //draus_thieleanf_1357C7_EDGE
  imgproc::KeyJob draus_hornfisch_1535C4_EDGEGRAS;
  draus_hornfisch_1535C4_EDGEGRAS.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_hornfisch_1535C4_denoise";
  draus_hornfisch_1535C4_EDGEGRAS.InputFileMask = "*.tif";
  draus_hornfisch_1535C4_EDGEGRAS.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_hornfisch_1535C4_egde2\\";
  draus_hornfisch_1535C4_EDGEGRAS.ProcSuffix = "_GRAS";
  draus_hornfisch_1535C4_EDGEGRAS.Start = 1;// 406 - 244;//imgproc::KEYJOB_ALL;
  draus_hornfisch_1535C4_EDGEGRAS.Number = imgproc::KEYJOB_ALL;
  draus_hornfisch_1535C4_EDGEGRAS.Type = imgproc::KEYTYPE_EDGE_KEYER; // imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_hornfisch_1535C4_EDGEGRAS.EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;
  draus_hornfisch_1535C4_EDGEGRAS.EgdeParams.KeyerParams.KeyerType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH;
  draus_hornfisch_1535C4_EDGEGRAS.EgdeParams.KeyerParams.GainR = 0.0f;
  draus_hornfisch_1535C4_EDGEGRAS.EgdeParams.KeyerParams.GainG = 0.0f;
  draus_hornfisch_1535C4_EDGEGRAS.EgdeParams.KeyerParams.GainB = 1.0f;
  draus_hornfisch_1535C4_EDGEGRAS.EgdeParams.Threshold = 0.8f; //used only for plausibility
  draus_hornfisch_1535C4_EDGEGRAS.EgdeParams.AutoThresholdDivider = 15;
  draus_hornfisch_1535C4_EDGEGRAS.EgdeParams.AutoThresholdadjust = -0.00f;// +0.018f;  //0.0f
  draus_hornfisch_1535C4_EDGEGRAS.EgdeParams.MedianFilterSize = 1; //2
  draus_hornfisch_1535C4_EDGEGRAS.EgdeParams.Rampwidth = 10;
  draus_hornfisch_1535C4_EDGEGRAS.EgdeParams.ForegroundBydefinition = 0.75;
  draus_hornfisch_1535C4_EDGEGRAS.EgdeParams.InnerTransparancyThreshold = 0.5;
  draus_hornfisch_1535C4_EDGEGRAS.EgdeParams.Sharpness = 0; //define hard egdes at 2!
  draus_hornfisch_1535C4_EDGEGRAS.EgdeParams.DesaturationDarkerFactor = 1.0f;
  draus_hornfisch_1535C4_EDGEGRAS.EgdeParams.SmallDetailsSize = 3;
  draus_hornfisch_1535C4_EDGEGRAS.EgdeParams.SmallDetailsSizeTolerance = 7;
  draus_hornfisch_1535C4_EDGEGRAS.EgdeParams.SmallDetailsTransparency = 0.8f;
  draus_hornfisch_1535C4_EDGEGRAS.Testbblending = false;
  draus_hornfisch_1535C4_EDGEGRAS.TestBack_R = 0.0f;
  draus_hornfisch_1535C4_EDGEGRAS.TestBack_G = 0.01f;
  draus_hornfisch_1535C4_EDGEGRAS.TestBack_B = 0.2f;

  //ANFANG MELODIE 2
  //*******************************************************************************************************************************
  imgproc::KeyJob draus_mel2d_1534C2_HairThiele = draus_hornfisch_1535C4_HairThiele;
  draus_mel2d_1534C2_HairThiele.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_mel2d_1534C2_denoise\\";
  draus_mel2d_1534C2_HairThiele.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_mel2d_1534C2_hairthiele\\";

  imgproc::KeyJob draus_mel2d_1534C2_HairHorn = draus_hornfisch_1535C4_HairHorn;
  draus_mel2d_1534C2_HairHorn.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_mel2d_1534C2_denoise\\";
  draus_mel2d_1534C2_HairHorn.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_mel2d_1534C2_hairhorn\\";

  imgproc::KeyJob draus_mel2d_1534C2_HairHorn2 = draus_hornfisch_1535C4_HairHorn2;
  draus_mel2d_1534C2_HairHorn2.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_mel2d_1534C2_denoise\\";
  draus_mel2d_1534C2_HairHorn2.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_mel2d_1534C2_hairhorn2\\";

  imgproc::KeyJob draus_mel2d_1534C2_Edge;
  draus_mel2d_1534C2_Edge.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_mel2d_1534C2_denoise";
  draus_mel2d_1534C2_Edge.InputFileMask = "*.tif";
  draus_mel2d_1534C2_Edge.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_mel2d_1534C2_edge\\";
  draus_mel2d_1534C2_Edge.ProcSuffix = "_EDGE";
  draus_mel2d_1534C2_Edge.Start = 1;// 406 - 244;//imgproc::KEYJOB_ALL;
  draus_mel2d_1534C2_Edge.Number = imgproc::KEYJOB_ALL;
  draus_mel2d_1534C2_Edge.Type = imgproc::KEYTYPE_EDGE_KEYER; // imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_mel2d_1534C2_Edge.EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;// imgproc::KEYRESULT_KEYED_IMAGE;
  draus_mel2d_1534C2_Edge.EgdeParams.KeyerParams.KeyerType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH;
  draus_mel2d_1534C2_Edge.EgdeParams.KeyerParams.GainR = 0.0f;
  draus_mel2d_1534C2_Edge.EgdeParams.KeyerParams.GainG = 0.0f;
  draus_mel2d_1534C2_Edge.EgdeParams.KeyerParams.GainB = 1.0f;
  draus_mel2d_1534C2_Edge.EgdeParams.Threshold = 0.8f; //used only for plausibility
  draus_mel2d_1534C2_Edge.EgdeParams.AutoThresholdDivider = 15;
  draus_mel2d_1534C2_Edge.EgdeParams.AutoThresholdadjust = -0.00f;// +0.018f;  //0.0f
  draus_mel2d_1534C2_Edge.EgdeParams.MedianFilterSize = 1; //2
  draus_mel2d_1534C2_Edge.EgdeParams.Rampwidth = 10;
  draus_mel2d_1534C2_Edge.EgdeParams.ForegroundBydefinition = 0.75;
  draus_mel2d_1534C2_Edge.EgdeParams.InnerTransparancyThreshold = 0.5;
  draus_mel2d_1534C2_Edge.EgdeParams.Sharpness = 3; //define hard egdes at 2!
  draus_mel2d_1534C2_Edge.EgdeParams.DesaturationDarkerFactor = 0.0f;
  draus_mel2d_1534C2_Edge.EgdeParams.SmallDetailsSize = 1;
  draus_mel2d_1534C2_Edge.EgdeParams.SmallDetailsSizeTolerance = 3;
  draus_mel2d_1534C2_Edge.EgdeParams.SmallDetailsTransparency = 0.8f;
  draus_mel2d_1534C2_Edge.Testbblending = false;
  draus_mel2d_1534C2_Edge.TestBack_R = 0.0f;
  draus_mel2d_1534C2_Edge.TestBack_G = 0.01f;
  draus_mel2d_1534C2_Edge.TestBack_B = 0.2f;

  imgproc::KeyJob draus_mel2d_1534C2_EdgeDark = draus_mel2d_1534C2_Edge;
  draus_mel2d_1534C2_EdgeDark.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_mel2d_1534C2_edgedark\\";
  draus_mel2d_1534C2_EdgeDark.ProcSuffix = "_EDGEDARK";
  draus_mel2d_1534C2_EdgeDark.EgdeParams.DesaturationDarkerFactor = 0.0f;
  draus_mel2d_1534C2_EdgeDark.EgdeParams.DesaturationDarkerFactor = 1.0f;


  imgproc::KeyJob draus_mel2d_1534C2_EdgeLong = draus_mel2d_1534C2_Edge;
  draus_mel2d_1534C2_EdgeLong.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_mel2d_1534C2_edgelong\\";
  draus_mel2d_1534C2_EdgeLong.ProcSuffix = "_EDGELONG";
  draus_mel2d_1534C2_EdgeLong.EgdeParams.Sharpness = 3;
  draus_mel2d_1534C2_EdgeLong.EgdeParams.DesaturationDarkerFactor = 1.0f;
  draus_mel2d_1534C2_EdgeLong.EgdeParams.SmallDetailsSize = 2;
  draus_mel2d_1534C2_EdgeLong.EgdeParams.SmallDetailsSizeTolerance = 5;
  draus_mel2d_1534C2_EdgeLong.EgdeParams.SmallDetailsTransparency = 0.9f;

  std::cout << "Start " << std::endl;

  //ABGANG
  //*************************************************************************************************************

  imgproc::KeyJob draus_abgang_1557C16_Hair;
  draus_abgang_1557C16_Hair.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_abgang_1557C16_denoise";
  draus_abgang_1557C16_Hair.InputFileMask = "*.tif";
  draus_abgang_1557C16_Hair.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_abgang_1557C16_hair\\";
  draus_abgang_1557C16_Hair.ProcSuffix = "_HAIR";
  draus_abgang_1557C16_Hair.Start = 1;
  draus_abgang_1557C16_Hair.Number = imgproc::KEYJOB_ALL;
  draus_abgang_1557C16_Hair.Type = imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_abgang_1557C16_Hair.GlobalParams.BackgroundR = image::TTColorConv::ProcFromU8(255);
  draus_abgang_1557C16_Hair.GlobalParams.BackgroundG = image::TTColorConv::ProcFromU8(250);
  draus_abgang_1557C16_Hair.GlobalParams.BackgroundB = image::TTColorConv::ProcFromU8(252);
  draus_abgang_1557C16_Hair.GlobalParams.ForegroundR = image::TTColorConv::ProcFromU8(147);
  draus_abgang_1557C16_Hair.GlobalParams.ForegroundG = image::TTColorConv::ProcFromU8(122);
  draus_abgang_1557C16_Hair.GlobalParams.ForegroundB = image::TTColorConv::ProcFromU8(117);
  draus_abgang_1557C16_Hair.GlobalParams.ForegroundDarkestR = image::TTColorConv::ProcFromU8(120);
  draus_abgang_1557C16_Hair.GlobalParams.ForegroundDarkestG = image::TTColorConv::ProcFromU8(90);
  draus_abgang_1557C16_Hair.GlobalParams.ForegroundDarkestB = image::TTColorConv::ProcFromU8(82);
  draus_abgang_1557C16_Hair.GlobalParams.DarkerAdjustment = 0.65f;
  draus_abgang_1557C16_Hair.GlobalParams.BuckleDefenceWidthBackground = 8;
  draus_abgang_1557C16_Hair.GlobalParams.BuckleDefenceWidthForeground = 8;
  draus_abgang_1557C16_Hair.GlobalParams.DetailRadius = 5.0f;
  draus_abgang_1557C16_Hair.GlobalParams.DetailAmount = 0.4f;
  draus_abgang_1557C16_Hair.GlobalParams.DetailOffset = -0.1f;
  draus_abgang_1557C16_Hair.Testbblending = false;
  draus_abgang_1557C16_Hair.TestBack_R = 0.0f;
  draus_abgang_1557C16_Hair.TestBack_G = 0.01f;
  draus_abgang_1557C16_Hair.TestBack_B = 0.2f;

  imgproc::KeyJob draus_abgang_1557C16_EdgeDarker;
  draus_abgang_1557C16_EdgeDarker.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_abgang_1557C16_denoise";
  draus_abgang_1557C16_EdgeDarker.InputFileMask = "*.tif";
  draus_abgang_1557C16_EdgeDarker.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_abgang_1557C16_edgedarker\\";
  draus_abgang_1557C16_EdgeDarker.ProcSuffix = "_EDGEDARKER";
  draus_abgang_1557C16_EdgeDarker.Start = imgproc::KEYJOB_ALL;
  draus_abgang_1557C16_EdgeDarker.Number = imgproc::KEYJOB_ALL;
  draus_abgang_1557C16_EdgeDarker.Type = imgproc::KEYTYPE_EDGE_KEYER; // imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_abgang_1557C16_EdgeDarker.EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;
  draus_abgang_1557C16_EdgeDarker.EgdeParams.KeyerParams.KeyerType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH;
  draus_abgang_1557C16_EdgeDarker.EgdeParams.KeyerParams.GainR = 0.0f;
  draus_abgang_1557C16_EdgeDarker.EgdeParams.KeyerParams.GainG = 0.0f;
  draus_abgang_1557C16_EdgeDarker.EgdeParams.KeyerParams.GainB = 1.0f;
  draus_abgang_1557C16_EdgeDarker.EgdeParams.Threshold = 0.8f; //used only for plausibility
  draus_abgang_1557C16_EdgeDarker.EgdeParams.AutoThresholdDivider = 12;
  draus_abgang_1557C16_EdgeDarker.EgdeParams.AutoThresholdadjust = -0.04f;// +0.018f;  //0.0f
  draus_abgang_1557C16_EdgeDarker.EgdeParams.MedianFilterSize = 1; //2
  draus_abgang_1557C16_EdgeDarker.EgdeParams.Rampwidth = 10;
  draus_abgang_1557C16_EdgeDarker.EgdeParams.ForegroundBydefinition = 0.75;
  draus_abgang_1557C16_EdgeDarker.EgdeParams.InnerTransparancyThreshold = 0.5;
  draus_abgang_1557C16_EdgeDarker.EgdeParams.Sharpness = 15; //define hard egdes at 2!
  draus_abgang_1557C16_EdgeDarker.EgdeParams.DesaturationDarkerFactor = 1.0f;
  draus_abgang_1557C16_EdgeDarker.EgdeParams.SmallDetailsSize = 1;
  draus_abgang_1557C16_EdgeDarker.EgdeParams.SmallDetailsSizeTolerance = 3;
  draus_abgang_1557C16_EdgeDarker.EgdeParams.SmallDetailsTransparency = 0.6f;
  draus_abgang_1557C16_EdgeDarker.Testbblending = false;
  draus_abgang_1557C16_EdgeDarker.TestBack_R = 0.0f;
  draus_abgang_1557C16_EdgeDarker.TestBack_G = 0.01f;
  draus_abgang_1557C16_EdgeDarker.TestBack_B = 0.2f;

  imgproc::KeyJob draus_abgang_1557C16_Edge = draus_abgang_1557C16_EdgeDarker;
  draus_abgang_1557C16_Edge.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_abgang_1557C16_edge\\";
  draus_abgang_1557C16_Edge.ProcSuffix = "_EDGE";
  draus_abgang_1557C16_Edge.EgdeParams.DesaturationDarkerFactor = 0.42f;
  draus_abgang_1557C16_Edge.EgdeParams.AutoThresholdadjust = 0.00f;
  draus_abgang_1557C16_Edge.EgdeParams.Sharpness = 3;

  imgproc::KeyJob draus_abgang_1557C16_Edge2 = draus_abgang_1557C16_EdgeDarker;
  draus_abgang_1557C16_Edge2.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_abgang_1557C16_edge2\\";
  draus_abgang_1557C16_Edge2.ProcSuffix = "_EDGE2";
  draus_abgang_1557C16_Edge2.EgdeParams.DesaturationDarkerFactor = 0.5f;
  draus_abgang_1557C16_Edge2.EgdeParams.AutoThresholdadjust = 0.00f;
  draus_abgang_1557C16_Edge2.EgdeParams.Sharpness = 2;


  imgproc::KeyJob draus_abgang_1557C16_EdgeNew = draus_abgang_1557C16_EdgeDarker;
  draus_abgang_1557C16_EdgeNew.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_abgang_1557C16_edgen\\";
  draus_abgang_1557C16_EdgeNew.ProcSuffix = "_EDGEN";
  draus_abgang_1557C16_EdgeNew.EgdeParams.DesaturationDarkerFactor = 0.42f;
  draus_abgang_1557C16_EdgeNew.EgdeParams.AutoThresholdadjust = 0.00f;
  draus_abgang_1557C16_EdgeNew.EgdeParams.Sharpness = 15;
  draus_abgang_1557C16_EdgeNew.Testbblending = false;
  draus_abgang_1557C16_EdgeNew.Start = imgproc::KEYJOB_ALL;
  draus_abgang_1557C16_EdgeNew.Number = imgproc::KEYJOB_ALL;
  draus_abgang_1557C16_EdgeNew.EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;
  draus_abgang_1557C16_EdgeNew.EgdeParams.Rampwidth = 13;

  imgproc::KeyJob draus_abgang_1557C16_Bass;
  draus_abgang_1557C16_Bass.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_abgang_1557C16_bass_denoise";
  draus_abgang_1557C16_Bass.InputFileMask = "*.tif";
  draus_abgang_1557C16_Bass.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_abgang_1557C16_bass_edge\\";
  draus_abgang_1557C16_Bass.ProcSuffix = "_BASS";
  draus_abgang_1557C16_Bass.Start = imgproc::KEYJOB_ALL;
  draus_abgang_1557C16_Bass.Number = imgproc::KEYJOB_ALL;
  draus_abgang_1557C16_Bass.Type = imgproc::KEYTYPE_EDGE_KEYER; // imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_abgang_1557C16_Bass.EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;
  draus_abgang_1557C16_Bass.EgdeParams.KeyerParams.KeyerType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH;
  draus_abgang_1557C16_Bass.EgdeParams.KeyerParams.GainR = 0.0f;
  draus_abgang_1557C16_Bass.EgdeParams.KeyerParams.GainG = 0.0f;
  draus_abgang_1557C16_Bass.EgdeParams.KeyerParams.GainB = 1.0f;
  draus_abgang_1557C16_Bass.EgdeParams.Threshold = 0.8f; //used only for plausibility
  draus_abgang_1557C16_Bass.EgdeParams.AutoThresholdDivider = 12;
  draus_abgang_1557C16_Bass.EgdeParams.AutoThresholdadjust = -0.00f;// +0.018f;  //0.0f
  draus_abgang_1557C16_Bass.EgdeParams.MedianFilterSize = 1; //2
  draus_abgang_1557C16_Bass.EgdeParams.Rampwidth = 10;
  draus_abgang_1557C16_Bass.EgdeParams.ForegroundBydefinition = 0.75;
  draus_abgang_1557C16_Bass.EgdeParams.InnerTransparancyThreshold = 0.5;
  draus_abgang_1557C16_Bass.EgdeParams.Sharpness = 3; //define hard egdes at 2!
  draus_abgang_1557C16_Bass.EgdeParams.DesaturationDarkerFactor = 1.0f;
  draus_abgang_1557C16_Bass.EgdeParams.SmallDetailsSize = 1;
  draus_abgang_1557C16_Bass.EgdeParams.SmallDetailsSizeTolerance = 3;
  draus_abgang_1557C16_Bass.EgdeParams.SmallDetailsTransparency = 0.3f;
  draus_abgang_1557C16_Bass.Testbblending = false;
  draus_abgang_1557C16_Bass.TestBack_R = 0.0f;
  draus_abgang_1557C16_Bass.TestBack_G = 0.01f;
  draus_abgang_1557C16_Bass.TestBack_B = 0.2f;

  




  //VOR BREAK FRONTAL VOR
  imgproc::KeyJob draus_vorbreak_1355C6_hairth;
  draus_vorbreak_1355C6_hairth.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_vorbreak_1355C6_denoise";
  draus_vorbreak_1355C6_hairth.InputFileMask = "*.tif";
  draus_vorbreak_1355C6_hairth.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_vorbreak_1355C6_hairth\\";
  draus_vorbreak_1355C6_hairth.ProcSuffix = "_HAIRTH";
  draus_vorbreak_1355C6_hairth.Start = 1;
  draus_vorbreak_1355C6_hairth.Number =  imgproc::KEYJOB_ALL;
  draus_vorbreak_1355C6_hairth.Type = imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_vorbreak_1355C6_hairth.GlobalParams.BackgroundR = image::TTColorConv::ProcFromU8(221);
  draus_vorbreak_1355C6_hairth.GlobalParams.BackgroundG = image::TTColorConv::ProcFromU8(216);
  draus_vorbreak_1355C6_hairth.GlobalParams.BackgroundB = image::TTColorConv::ProcFromU8(203);
  draus_vorbreak_1355C6_hairth.GlobalParams.ForegroundR = image::TTColorConv::ProcFromU8(138);
  draus_vorbreak_1355C6_hairth.GlobalParams.ForegroundG = image::TTColorConv::ProcFromU8(107);
  draus_vorbreak_1355C6_hairth.GlobalParams.ForegroundB = image::TTColorConv::ProcFromU8(89);
  draus_vorbreak_1355C6_hairth.GlobalParams.ForegroundDarkestR = image::TTColorConv::ProcFromU8(105);
  draus_vorbreak_1355C6_hairth.GlobalParams.ForegroundDarkestG = image::TTColorConv::ProcFromU8(87);
  draus_vorbreak_1355C6_hairth.GlobalParams.ForegroundDarkestB = image::TTColorConv::ProcFromU8(70);
  draus_vorbreak_1355C6_hairth.GlobalParams.DarkerAdjustment = 0.8f;
  draus_vorbreak_1355C6_hairth.GlobalParams.BuckleDefenceWidthBackground = 6;
  draus_vorbreak_1355C6_hairth.GlobalParams.BuckleDefenceWidthForeground = 6;
  draus_vorbreak_1355C6_hairth.GlobalParams.DetailRadius = 5.0f;
  draus_vorbreak_1355C6_hairth.GlobalParams.DetailAmount = 0.4f;
  draus_vorbreak_1355C6_hairth.GlobalParams.DetailOffset = -0.1f;
  draus_vorbreak_1355C6_hairth.Testbblending = false;
  draus_vorbreak_1355C6_hairth.TestBack_R = 0.0f;
  draus_vorbreak_1355C6_hairth.TestBack_G = 0.01f;
  draus_vorbreak_1355C6_hairth.TestBack_B = 0.2f;

  imgproc::KeyJob draus_vorbreak_1355C6_hairho = draus_vorbreak_1355C6_hairth;
  draus_vorbreak_1355C6_hairho.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_vorbreak_1355C6_hairho\\";
  draus_vorbreak_1355C6_hairho.ProcSuffix = "_HAIRHO";
  draus_vorbreak_1355C6_hairho.GlobalParams.BackgroundR = image::TTColorConv::ProcFromU8(247);
  draus_vorbreak_1355C6_hairho.GlobalParams.BackgroundG = image::TTColorConv::ProcFromU8(243);
  draus_vorbreak_1355C6_hairho.GlobalParams.BackgroundB = image::TTColorConv::ProcFromU8(233);
  draus_vorbreak_1355C6_hairho.GlobalParams.ForegroundR = image::TTColorConv::ProcFromU8(161);
  draus_vorbreak_1355C6_hairho.GlobalParams.ForegroundG = image::TTColorConv::ProcFromU8(129);
  draus_vorbreak_1355C6_hairho.GlobalParams.ForegroundB = image::TTColorConv::ProcFromU8(110);
  draus_vorbreak_1355C6_hairho.GlobalParams.ForegroundDarkestR = image::TTColorConv::ProcFromU8(135);
  draus_vorbreak_1355C6_hairho.GlobalParams.ForegroundDarkestG = image::TTColorConv::ProcFromU8(108);
  draus_vorbreak_1355C6_hairho.GlobalParams.ForegroundDarkestB = image::TTColorConv::ProcFromU8(70);
  draus_vorbreak_1355C6_hairho.GlobalParams.DarkerAdjustment = 0.65f;
  draus_vorbreak_1355C6_hairho.GlobalParams.BuckleDefenceWidthBackground = 8;
  draus_vorbreak_1355C6_hairho.GlobalParams.BuckleDefenceWidthForeground = 8;
  draus_vorbreak_1355C6_hairho.GlobalParams.DetailRadius = 5.0f;
  draus_vorbreak_1355C6_hairho.GlobalParams.DetailAmount = 0.4f;
  draus_vorbreak_1355C6_hairho.GlobalParams.DetailOffset = -0.1f;
  draus_vorbreak_1355C6_hairho.Testbblending = false;
  draus_vorbreak_1355C6_hairho.TestBack_R = 0.0f;
  draus_vorbreak_1355C6_hairho.TestBack_G = 0.01f;
  draus_vorbreak_1355C6_hairho.TestBack_B = 0.2f;

  imgproc::KeyJob draus_vorbreak_1355C6_EDGE;
  draus_vorbreak_1355C6_EDGE.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_vorbreak_1355C6_denoise";
  draus_vorbreak_1355C6_EDGE.InputFileMask = "*.tif";
  draus_vorbreak_1355C6_EDGE.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_vorbreak_1355C6_edge\\";
  draus_vorbreak_1355C6_EDGE.ProcSuffix = "_EDGEN";
  draus_vorbreak_1355C6_EDGE.Start = 1;// imgproc::KEYJOB_ALL;
  draus_vorbreak_1355C6_EDGE.Number = imgproc::KEYJOB_ALL;
  draus_vorbreak_1355C6_EDGE.Type = imgproc::KEYTYPE_EDGE_KEYER; // imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_vorbreak_1355C6_EDGE.EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;
  draus_vorbreak_1355C6_EDGE.EgdeParams.KeyerParams.KeyerType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH;
  draus_vorbreak_1355C6_EDGE.EgdeParams.KeyerParams.GainR = 0.0f;
  draus_vorbreak_1355C6_EDGE.EgdeParams.KeyerParams.GainG = 0.0f;
  draus_vorbreak_1355C6_EDGE.EgdeParams.KeyerParams.GainB = 1.0f;
  draus_vorbreak_1355C6_EDGE.EgdeParams.Threshold = 0.8f; //used only for plausibility
  draus_vorbreak_1355C6_EDGE.EgdeParams.AutoThresholdDivider = 20;
  draus_vorbreak_1355C6_EDGE.EgdeParams.AutoThresholdadjust = 0.00f;// +0.018f;  //0.0f
  draus_vorbreak_1355C6_EDGE.EgdeParams.MedianFilterSize = 1; //2
  draus_vorbreak_1355C6_EDGE.EgdeParams.Rampwidth = 10;
  draus_vorbreak_1355C6_EDGE.EgdeParams.ForegroundBydefinition = 0.75;
  draus_vorbreak_1355C6_EDGE.EgdeParams.InnerTransparancyThreshold = 0.5;
  draus_vorbreak_1355C6_EDGE.EgdeParams.Sharpness = 3; //define hard egdes at 2!
  draus_vorbreak_1355C6_EDGE.EgdeParams.DesaturationDarkerFactor = 0.7f;
  draus_vorbreak_1355C6_EDGE.EgdeParams.SmallDetailsSize = 1;
  draus_vorbreak_1355C6_EDGE.EgdeParams.SmallDetailsSizeTolerance = 3;
  draus_vorbreak_1355C6_EDGE.EgdeParams.SmallDetailsTransparency = 0.6f;
  draus_vorbreak_1355C6_EDGE.Testbblending = false;
  draus_vorbreak_1355C6_EDGE.TestBack_R = 0.0f;
  draus_vorbreak_1355C6_EDGE.TestBack_G = 0.01f;
  draus_vorbreak_1355C6_EDGE.TestBack_B = 0.2f;

  imgproc::KeyJob draus_vorbreak_1355C6_EDGE3 = draus_vorbreak_1355C6_EDGE;
  draus_vorbreak_1355C6_EDGE3.EgdeParams.AutoThresholdadjust = -0.03f;
  draus_vorbreak_1355C6_EDGE3.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_vorbreak_1355C6_edgethree\\";
  draus_vorbreak_1355C6_EDGE3.ProcSuffix = "_EDGETH";

  imgproc::KeyJob draus_vorbreak_1355C6_EDGEDARKER = draus_vorbreak_1355C6_EDGE;
  draus_vorbreak_1355C6_EDGEDARKER.EgdeParams.AutoThresholdadjust = -0.00f;
  draus_vorbreak_1355C6_EDGEDARKER.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_vorbreak_1355C6_edgedarker\\";
  draus_vorbreak_1355C6_EDGEDARKER.ProcSuffix = "_EDGEDARK";
  draus_vorbreak_1355C6_EDGEDARKER.EgdeParams.Sharpness =15; //define hard egdes at 2!
  draus_vorbreak_1355C6_EDGEDARKER.EgdeParams.DesaturationDarkerFactor = 1.0f;
  draus_vorbreak_1355C6_EDGEDARKER.EgdeParams.SmallDetailsSize = 1;
  draus_vorbreak_1355C6_EDGEDARKER.EgdeParams.SmallDetailsSizeTolerance = 4;
  draus_vorbreak_1355C6_EDGEDARKER.EgdeParams.SmallDetailsTransparency = 0.9f;

  //STROPHE "INTO HER ..."

  imgproc::KeyJob draus_intoher_1436C4l_EDGE;
  draus_intoher_1436C4l_EDGE.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_intoher_1436C4l_denoise";
  draus_intoher_1436C4l_EDGE.InputFileMask = "*.tif";
  draus_intoher_1436C4l_EDGE.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_intoher_1436C4l_edge\\";
  draus_intoher_1436C4l_EDGE.ProcSuffix = "_EDGE";
  draus_intoher_1436C4l_EDGE.Start = imgproc::KEYJOB_ALL;
  draus_intoher_1436C4l_EDGE.Number = imgproc::KEYJOB_ALL;
  draus_intoher_1436C4l_EDGE.Type = imgproc::KEYTYPE_EDGE_KEYER; // imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_intoher_1436C4l_EDGE.EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;
  draus_intoher_1436C4l_EDGE.EgdeParams.KeyerParams.KeyerType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH;
  draus_intoher_1436C4l_EDGE.EgdeParams.KeyerParams.GainR = 0.0f;
  draus_intoher_1436C4l_EDGE.EgdeParams.KeyerParams.GainG = 0.0f;
  draus_intoher_1436C4l_EDGE.EgdeParams.KeyerParams.GainB = 1.0f;
  draus_intoher_1436C4l_EDGE.EgdeParams.Threshold = 0.8f; //used only for plausibility
  draus_intoher_1436C4l_EDGE.EgdeParams.AutoThresholdDivider = 15;
  draus_intoher_1436C4l_EDGE.EgdeParams.AutoThresholdadjust = 0.0f;// +0.018f;  //0.0f
  draus_intoher_1436C4l_EDGE.EgdeParams.MedianFilterSize = 1; //2
  draus_intoher_1436C4l_EDGE.EgdeParams.Rampwidth = 10;
  draus_intoher_1436C4l_EDGE.EgdeParams.ForegroundBydefinition = 0.75;
  draus_intoher_1436C4l_EDGE.EgdeParams.InnerTransparancyThreshold = 0.5;
  draus_intoher_1436C4l_EDGE.EgdeParams.Sharpness = 3; //define hard egdes at 2!
  draus_intoher_1436C4l_EDGE.EgdeParams.DesaturationDarkerFactor = 0.5f;
  draus_intoher_1436C4l_EDGE.EgdeParams.SmallDetailsSize = 1;
  draus_intoher_1436C4l_EDGE.EgdeParams.SmallDetailsSizeTolerance = 3;
  draus_intoher_1436C4l_EDGE.EgdeParams.SmallDetailsTransparency = 0.1f;
  draus_intoher_1436C4l_EDGE.Testbblending = false;
  draus_intoher_1436C4l_EDGE.TestBack_R = 0.0f;
  draus_intoher_1436C4l_EDGE.TestBack_G = 0.01f;
  draus_intoher_1436C4l_EDGE.TestBack_B = 0.2f;

  imgproc::KeyJob draus_intoher_1436C4l_EDGEDARK = draus_intoher_1436C4l_EDGE;
  draus_intoher_1436C4l_EDGEDARK.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_intoher_1436C4l_edgedark\\";
  draus_intoher_1436C4l_EDGEDARK.ProcSuffix = "_EDGEDARK";
  draus_intoher_1436C4l_EDGEDARK.EgdeParams.Sharpness = 15;
  draus_intoher_1436C4l_EDGEDARK.EgdeParams.DesaturationDarkerFactor = 1.0f;
  draus_intoher_1436C4l_EDGEDARK.EgdeParams.AutoThresholdadjust = -0.03f;


  imgproc::KeyJob draus_intoher_1436C4l_hairth;
  draus_intoher_1436C4l_hairth.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_intoher_1436C4l_denoise";
  draus_intoher_1436C4l_hairth.InputFileMask = "*.tif";
  draus_intoher_1436C4l_hairth.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_intoher_1436C4l_hair\\";
  draus_intoher_1436C4l_hairth.ProcSuffix = "_HAIRTH";
  draus_intoher_1436C4l_hairth.Start = imgproc::KEYJOB_ALL;
  draus_intoher_1436C4l_hairth.Number = imgproc::KEYJOB_ALL;
  draus_intoher_1436C4l_hairth.Type = imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_intoher_1436C4l_hairth.GlobalParams.BackgroundR = image::TTColorConv::ProcFromU8(224);
  draus_intoher_1436C4l_hairth.GlobalParams.BackgroundG = image::TTColorConv::ProcFromU8(221);
  draus_intoher_1436C4l_hairth.GlobalParams.BackgroundB = image::TTColorConv::ProcFromU8(206);
  draus_intoher_1436C4l_hairth.GlobalParams.ForegroundR = image::TTColorConv::ProcFromU8(142);
  draus_intoher_1436C4l_hairth.GlobalParams.ForegroundG = image::TTColorConv::ProcFromU8(128);
  draus_intoher_1436C4l_hairth.GlobalParams.ForegroundB = image::TTColorConv::ProcFromU8(97);
  draus_intoher_1436C4l_hairth.GlobalParams.ForegroundDarkestR = image::TTColorConv::ProcFromU8(95);
  draus_intoher_1436C4l_hairth.GlobalParams.ForegroundDarkestG = image::TTColorConv::ProcFromU8(86);
  draus_intoher_1436C4l_hairth.GlobalParams.ForegroundDarkestB = image::TTColorConv::ProcFromU8(72);
  draus_intoher_1436C4l_hairth.GlobalParams.DarkerAdjustment = 0.8f;
  draus_intoher_1436C4l_hairth.GlobalParams.BuckleDefenceWidthBackground = 6;
  draus_intoher_1436C4l_hairth.GlobalParams.BuckleDefenceWidthForeground = 6;
  draus_intoher_1436C4l_hairth.GlobalParams.DetailRadius = 5.0f;
  draus_intoher_1436C4l_hairth.GlobalParams.DetailAmount = 0.4f;
  draus_intoher_1436C4l_hairth.GlobalParams.DetailOffset = -0.1f;       
  draus_intoher_1436C4l_hairth.Testbblending = false;
  draus_intoher_1436C4l_hairth.TestBack_R = 0.0f;
  draus_intoher_1436C4l_hairth.TestBack_G = 0.01f;
  draus_intoher_1436C4l_hairth.TestBack_B = 0.2f;

  //**************************************** draus_melanf_1510C5 *****************************************

  imgproc::KeyJob draus_melanf_1510C5_EDGE;
  draus_melanf_1510C5_EDGE.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_melanf_1510C5_denoise";
  draus_melanf_1510C5_EDGE.InputFileMask = "*.tif";
  draus_melanf_1510C5_EDGE.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_melanf_1510C5_edge\\";
  draus_melanf_1510C5_EDGE.ProcSuffix = "_EDGE";
  draus_melanf_1510C5_EDGE.Start = imgproc::KEYJOB_ALL;
  draus_melanf_1510C5_EDGE.Number = imgproc::KEYJOB_ALL;
  draus_melanf_1510C5_EDGE.Type = imgproc::KEYTYPE_EDGE_KEYER; // imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_melanf_1510C5_EDGE.EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;
  draus_melanf_1510C5_EDGE.EgdeParams.KeyerParams.KeyerType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH;
  draus_melanf_1510C5_EDGE.EgdeParams.KeyerParams.GainR = -0.9f;
  draus_melanf_1510C5_EDGE.EgdeParams.KeyerParams.GainG = 0.4f;
  draus_melanf_1510C5_EDGE.EgdeParams.KeyerParams.GainB = 1.64f;
  draus_melanf_1510C5_EDGE.EgdeParams.Threshold = 0.8f; //used only for plausibility
  draus_melanf_1510C5_EDGE.EgdeParams.AutoThresholdDivider = 15;
  draus_melanf_1510C5_EDGE.EgdeParams.AutoThresholdadjust = -0.09f;// +0.018f;  //0.0f
  draus_melanf_1510C5_EDGE.EgdeParams.MedianFilterSize = 1; //2
  draus_melanf_1510C5_EDGE.EgdeParams.Rampwidth = 10;
  draus_melanf_1510C5_EDGE.EgdeParams.ForegroundBydefinition = 0.75;
  draus_melanf_1510C5_EDGE.EgdeParams.InnerTransparancyThreshold = 0.5;
  draus_melanf_1510C5_EDGE.EgdeParams.Sharpness = 3; //define hard egdes at 2!
  draus_melanf_1510C5_EDGE.EgdeParams.DesaturationDarkerFactor = 0.0f;
  draus_melanf_1510C5_EDGE.EgdeParams.SmallDetailsSize = 1;
  draus_melanf_1510C5_EDGE.EgdeParams.SmallDetailsSizeTolerance = 3;
  draus_melanf_1510C5_EDGE.EgdeParams.SmallDetailsTransparency = 0.1f;
  draus_melanf_1510C5_EDGE.Testbblending = false;
  draus_melanf_1510C5_EDGE.TestBack_R = 0.0f;
  draus_melanf_1510C5_EDGE.TestBack_G = 0.01f;
  draus_melanf_1510C5_EDGE.TestBack_B = 0.2f;

  imgproc::KeyJob draus_melanf_1510C5_EDGE2 = draus_melanf_1510C5_EDGE;
  draus_melanf_1510C5_EDGE2.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_melanf_1510C5_edgezwei\\";
  draus_melanf_1510C5_EDGE2.ProcSuffix = "_EDGEZ";
  draus_melanf_1510C5_EDGE2.EgdeParams.Sharpness = 3;
  draus_melanf_1510C5_EDGE2.EgdeParams.DesaturationDarkerFactor = 1.0f;
  draus_melanf_1510C5_EDGE2.EgdeParams.AutoThresholdadjust = -0.00f;
  draus_melanf_1510C5_EDGE2.EgdeParams.SimpleThreshold = true;
  draus_melanf_1510C5_EDGE2.EgdeParams.Threshold = 0.75f;
  draus_melanf_1510C5_EDGE2.EgdeParams.SmallDetailsSize = 1;
  draus_melanf_1510C5_EDGE2.EgdeParams.SmallDetailsSizeTolerance = 3;
  draus_melanf_1510C5_EDGE2.EgdeParams.SmallDetailsTransparency = 0.3f;

  imgproc::KeyJob draus_melanf_1510C5_EDGEDARK = draus_melanf_1510C5_EDGE;
  draus_melanf_1510C5_EDGEDARK.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_melanf_1510C5_edgedark\\";
  draus_melanf_1510C5_EDGEDARK.ProcSuffix = "_EDGEDARK";
  draus_melanf_1510C5_EDGEDARK.EgdeParams.Sharpness = 15;
  draus_melanf_1510C5_EDGEDARK.EgdeParams.DesaturationDarkerFactor = 1.0f;
  draus_melanf_1510C5_EDGEDARK.EgdeParams.AutoThresholdadjust = -0.01f;
  draus_melanf_1510C5_EDGEDARK.EgdeParams.SmallDetailsSize = 1;
  draus_melanf_1510C5_EDGEDARK.EgdeParams.SmallDetailsSizeTolerance = 5;
  draus_melanf_1510C5_EDGEDARK.EgdeParams.SmallDetailsTransparency = 0.9f;

  imgproc::KeyJob draus_melanf_1510C5_hairth;
  draus_melanf_1510C5_hairth.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_melanf_1510C5_denoise\\";
  draus_melanf_1510C5_hairth.InputFileMask = "*.tif";
  draus_melanf_1510C5_hairth.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_melanf_1510C5_hairth\\";
  draus_melanf_1510C5_hairth.ProcSuffix = "_HAIRTH";
  draus_melanf_1510C5_hairth.Start = imgproc::KEYJOB_ALL;
  draus_melanf_1510C5_hairth.Number = imgproc::KEYJOB_ALL;
  draus_melanf_1510C5_hairth.Type = imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_melanf_1510C5_hairth.GlobalParams.BackgroundR = image::TTColorConv::ProcFromU8(225);
  draus_melanf_1510C5_hairth.GlobalParams.BackgroundG = image::TTColorConv::ProcFromU8(215);
  draus_melanf_1510C5_hairth.GlobalParams.BackgroundB = image::TTColorConv::ProcFromU8(210);
  draus_melanf_1510C5_hairth.GlobalParams.ForegroundR = image::TTColorConv::ProcFromU8(152);
  draus_melanf_1510C5_hairth.GlobalParams.ForegroundG = image::TTColorConv::ProcFromU8(125);
  draus_melanf_1510C5_hairth.GlobalParams.ForegroundB = image::TTColorConv::ProcFromU8(116);
  draus_melanf_1510C5_hairth.GlobalParams.ForegroundDarkestR = image::TTColorConv::ProcFromU8(88+16);
  draus_melanf_1510C5_hairth.GlobalParams.ForegroundDarkestG = image::TTColorConv::ProcFromU8(66+19);
  draus_melanf_1510C5_hairth.GlobalParams.ForegroundDarkestB = image::TTColorConv::ProcFromU8(55+18);
  draus_melanf_1510C5_hairth.GlobalParams.DarkerAdjustment = 0.78;
  draus_melanf_1510C5_hairth.GlobalParams.BuckleDefenceWidthBackground = 6;
  draus_melanf_1510C5_hairth.GlobalParams.BuckleDefenceWidthForeground = 7;
  draus_melanf_1510C5_hairth.GlobalParams.DetailRadius = 5.0f;
  draus_melanf_1510C5_hairth.GlobalParams.DetailAmount = 0.8f;
  draus_melanf_1510C5_hairth.GlobalParams.DetailOffset = -0.4f;
  draus_melanf_1510C5_hairth.Testbblending = false;
  draus_melanf_1510C5_hairth.TestBack_R = 0.0f;
  draus_melanf_1510C5_hairth.TestBack_G = 0.01f;
  draus_melanf_1510C5_hairth.TestBack_B = 0.2f;

  imgproc::KeyJob draus_melanf_1510C5_hairho;
  draus_melanf_1510C5_hairho.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_melanf_1510C5_denoise\\";
  draus_melanf_1510C5_hairho.InputFileMask = "*.tif";
  draus_melanf_1510C5_hairho.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_melanf_1510C5_hairho\\";
  draus_melanf_1510C5_hairho.ProcSuffix = "_HAIRHO";
  draus_melanf_1510C5_hairho.Start = imgproc::KEYJOB_ALL;
  draus_melanf_1510C5_hairho.Number = imgproc::KEYJOB_ALL;
  draus_melanf_1510C5_hairho.Type = imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_melanf_1510C5_hairho.GlobalParams.BackgroundR = image::TTColorConv::ProcFromU8(210);
  draus_melanf_1510C5_hairho.GlobalParams.BackgroundG = image::TTColorConv::ProcFromU8(204);
  draus_melanf_1510C5_hairho.GlobalParams.BackgroundB = image::TTColorConv::ProcFromU8(213);
  draus_melanf_1510C5_hairho.GlobalParams.ForegroundR = image::TTColorConv::ProcFromU8(204);
  draus_melanf_1510C5_hairho.GlobalParams.ForegroundG = image::TTColorConv::ProcFromU8(189);
  draus_melanf_1510C5_hairho.GlobalParams.ForegroundB = image::TTColorConv::ProcFromU8(172);
  draus_melanf_1510C5_hairho.GlobalParams.ForegroundDarkestR = image::TTColorConv::ProcFromU8(160);
  draus_melanf_1510C5_hairho.GlobalParams.ForegroundDarkestG = image::TTColorConv::ProcFromU8(125);
  draus_melanf_1510C5_hairho.GlobalParams.ForegroundDarkestB = image::TTColorConv::ProcFromU8(97);
  draus_melanf_1510C5_hairho.GlobalParams.DarkerAdjustment = 0.25f;
  draus_melanf_1510C5_hairho.GlobalParams.BuckleDefenceWidthBackground = 6;
  draus_melanf_1510C5_hairho.GlobalParams.BuckleDefenceWidthForeground = 6;
  draus_melanf_1510C5_hairho.GlobalParams.DetailRadius = 5.0f;
  draus_melanf_1510C5_hairho.GlobalParams.DetailAmount = 0.8f;
  draus_melanf_1510C5_hairho.GlobalParams.DetailOffset = -0.4f;
  draus_melanf_1510C5_hairho.Testbblending = false;
  draus_melanf_1510C5_hairho.TestBack_R = 0.0f;
  draus_melanf_1510C5_hairho.TestBack_G = 0.01f;
  draus_melanf_1510C5_hairho.TestBack_B = 0.2f;

  imgproc::KeyJob draus_melanf_1510C5_hairra;
  draus_melanf_1510C5_hairra.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_melanf_1510C5_denoise\\";
  draus_melanf_1510C5_hairra.InputFileMask = "*.tif";
  draus_melanf_1510C5_hairra.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_melanf_1510C5_hairra\\";
  draus_melanf_1510C5_hairra.ProcSuffix = "_HAIRRA";
  draus_melanf_1510C5_hairra.Start = imgproc::KEYJOB_ALL;
  draus_melanf_1510C5_hairra.Number = imgproc::KEYJOB_ALL;
  draus_melanf_1510C5_hairra.Type = imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_melanf_1510C5_hairra.GlobalParams.BackgroundR = image::TTColorConv::ProcFromU8(202);
  draus_melanf_1510C5_hairra.GlobalParams.BackgroundG = image::TTColorConv::ProcFromU8(197);
  draus_melanf_1510C5_hairra.GlobalParams.BackgroundB = image::TTColorConv::ProcFromU8(188);
  draus_melanf_1510C5_hairra.GlobalParams.ForegroundR = image::TTColorConv::ProcFromU8(222);
  draus_melanf_1510C5_hairra.GlobalParams.ForegroundG = image::TTColorConv::ProcFromU8(196);
  draus_melanf_1510C5_hairra.GlobalParams.ForegroundB = image::TTColorConv::ProcFromU8(175);
  draus_melanf_1510C5_hairra.GlobalParams.ForegroundDarkestR = image::TTColorConv::ProcFromU8(167);
  draus_melanf_1510C5_hairra.GlobalParams.ForegroundDarkestG = image::TTColorConv::ProcFromU8(138);
  draus_melanf_1510C5_hairra.GlobalParams.ForegroundDarkestB = image::TTColorConv::ProcFromU8(114);
  draus_melanf_1510C5_hairra.GlobalParams.DarkerAdjustment = 0.3f;
  draus_melanf_1510C5_hairra.GlobalParams.BuckleDefenceWidthBackground = 6;
  draus_melanf_1510C5_hairra.GlobalParams.BuckleDefenceWidthForeground = 6;
  draus_melanf_1510C5_hairra.GlobalParams.DetailRadius = 5.0f;
  draus_melanf_1510C5_hairra.GlobalParams.DetailAmount = 0.7f;
  draus_melanf_1510C5_hairra.GlobalParams.DetailOffset = -0.3f;
  draus_melanf_1510C5_hairra.Testbblending = false;
  draus_melanf_1510C5_hairra.TestBack_R = 0.0f;
  draus_melanf_1510C5_hairra.TestBack_G = 0.01f;
  draus_melanf_1510C5_hairra.TestBack_B = 0.2f;

  //**************************************** draus_mel2teil_1510C5 *****************************************

  imgproc::KeyJob draus_mel2teil_1510C5_EDGEW;
  draus_mel2teil_1510C5_EDGEW.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_mel2teil_1510C5_denoise";
  draus_mel2teil_1510C5_EDGEW.InputFileMask = "*.tif";
  draus_mel2teil_1510C5_EDGEW.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_mel2teil_1510C5_edgew\\";
  draus_mel2teil_1510C5_EDGEW.ProcSuffix = "_EDGEW";
  draus_mel2teil_1510C5_EDGEW.Start = imgproc::KEYJOB_ALL;
  draus_mel2teil_1510C5_EDGEW.Number = imgproc::KEYJOB_ALL;
  draus_mel2teil_1510C5_EDGEW.Type = imgproc::KEYTYPE_EDGE_KEYER; // imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_mel2teil_1510C5_EDGEW.EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;
  draus_mel2teil_1510C5_EDGEW.EgdeParams.KeyerParams.KeyerType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH;
  draus_mel2teil_1510C5_EDGEW.EgdeParams.KeyerParams.GainR = 0.0f;
  draus_mel2teil_1510C5_EDGEW.EgdeParams.KeyerParams.GainG = 0.0f;
  draus_mel2teil_1510C5_EDGEW.EgdeParams.KeyerParams.GainB = 1.0f;
  draus_mel2teil_1510C5_EDGEW.EgdeParams.Threshold = 0.6f; //used only for plausibility
  draus_mel2teil_1510C5_EDGEW.EgdeParams.SimpleThreshold = false;
  draus_mel2teil_1510C5_EDGEW.EgdeParams.AutoThresholdDivider = 20;
  draus_mel2teil_1510C5_EDGEW.EgdeParams.AutoThresholdadjust = -0.2f;// +0.018f;  //0.0f
  draus_mel2teil_1510C5_EDGEW.EgdeParams.MedianFilterSize = 1; //2
  draus_mel2teil_1510C5_EDGEW.EgdeParams.Rampwidth = 10;
  draus_mel2teil_1510C5_EDGEW.EgdeParams.ForegroundBydefinition = 0.75;
  draus_mel2teil_1510C5_EDGEW.EgdeParams.InnerTransparancyThreshold = 0.5;
  draus_mel2teil_1510C5_EDGEW.EgdeParams.Sharpness = 3; //define hard egdes at 2!
  draus_mel2teil_1510C5_EDGEW.EgdeParams.DesaturationDarkerFactor = 0.4f;
  draus_mel2teil_1510C5_EDGEW.EgdeParams.SmallDetailsSize = 1;
  draus_mel2teil_1510C5_EDGEW.EgdeParams.SmallDetailsSizeTolerance = 3;
  draus_mel2teil_1510C5_EDGEW.EgdeParams.SmallDetailsTransparency = 0.1f;
  draus_mel2teil_1510C5_EDGEW.Testbblending = false;
  draus_mel2teil_1510C5_EDGEW.TestBack_R = 0.0f;
  draus_mel2teil_1510C5_EDGEW.TestBack_G = 0.01f;
  draus_mel2teil_1510C5_EDGEW.TestBack_B = 0.2f;

  imgproc::KeyJob draus_mel2teil_1510C5_EDGE;
  draus_mel2teil_1510C5_EDGE.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_mel2teil_1510C5_denoise";
  draus_mel2teil_1510C5_EDGE.InputFileMask = "*.tif";
  draus_mel2teil_1510C5_EDGE.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_mel2teil_1510C5_edge\\";
  draus_mel2teil_1510C5_EDGE.ProcSuffix = "_EDGE";
  draus_mel2teil_1510C5_EDGE.Start = imgproc::KEYJOB_ALL;
  draus_mel2teil_1510C5_EDGE.Number = imgproc::KEYJOB_ALL;
  draus_mel2teil_1510C5_EDGE.Type = imgproc::KEYTYPE_EDGE_KEYER; // imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_mel2teil_1510C5_EDGE.EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;
  draus_mel2teil_1510C5_EDGE.EgdeParams.KeyerParams.KeyerType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH;
  draus_mel2teil_1510C5_EDGE.EgdeParams.KeyerParams.GainR = 0.0f;
  draus_mel2teil_1510C5_EDGE.EgdeParams.KeyerParams.GainG = 0.0f;
  draus_mel2teil_1510C5_EDGE.EgdeParams.KeyerParams.GainB = 1.0f;
  draus_mel2teil_1510C5_EDGE.EgdeParams.Threshold = 0.6f; //used only for plausibility
  draus_mel2teil_1510C5_EDGE.EgdeParams.SimpleThreshold = false;
  draus_mel2teil_1510C5_EDGE.EgdeParams.AutoThresholdDivider = 20;
  draus_mel2teil_1510C5_EDGE.EgdeParams.AutoThresholdadjust = -0.04f;// +0.018f;  //0.0f
  draus_mel2teil_1510C5_EDGE.EgdeParams.MedianFilterSize = 1; //2
  draus_mel2teil_1510C5_EDGE.EgdeParams.Rampwidth = 10;
  draus_mel2teil_1510C5_EDGE.EgdeParams.ForegroundBydefinition = 0.75;
  draus_mel2teil_1510C5_EDGE.EgdeParams.InnerTransparancyThreshold = 0.5;
  draus_mel2teil_1510C5_EDGE.EgdeParams.Sharpness = 3; //define hard egdes at 2!
  draus_mel2teil_1510C5_EDGE.EgdeParams.DesaturationDarkerFactor = 0.4f;
  draus_mel2teil_1510C5_EDGE.EgdeParams.SmallDetailsSize = 1;
  draus_mel2teil_1510C5_EDGE.EgdeParams.SmallDetailsSizeTolerance = 3;
  draus_mel2teil_1510C5_EDGE.EgdeParams.SmallDetailsTransparency = 0.8f;
  draus_mel2teil_1510C5_EDGE.Testbblending = false;
  draus_mel2teil_1510C5_EDGE.TestBack_R = 0.0f;
  draus_mel2teil_1510C5_EDGE.TestBack_G = 0.01f;
  draus_mel2teil_1510C5_EDGE.TestBack_B = 0.2f;


  imgproc::KeyJob draus_mel2teil_1510C5_GRAS;
  draus_mel2teil_1510C5_GRAS.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_mel2teil_1510C5_denoise";
  draus_mel2teil_1510C5_GRAS.InputFileMask = "*.tif";
  draus_mel2teil_1510C5_GRAS.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_mel2teil_1510C5_gras\\";
  draus_mel2teil_1510C5_GRAS.ProcSuffix = "_GRAS";
  draus_mel2teil_1510C5_GRAS.Start = imgproc::KEYJOB_ALL;
  draus_mel2teil_1510C5_GRAS.Number = imgproc::KEYJOB_ALL;
  draus_mel2teil_1510C5_GRAS.Type = imgproc::KEYTYPE_EDGE_KEYER; // imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_mel2teil_1510C5_GRAS.EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;
  draus_mel2teil_1510C5_GRAS.EgdeParams.KeyerParams.KeyerType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH;
  draus_mel2teil_1510C5_GRAS.EgdeParams.KeyerParams.GainR = 0.0f;
  draus_mel2teil_1510C5_GRAS.EgdeParams.KeyerParams.GainG = 0.0f;
  draus_mel2teil_1510C5_GRAS.EgdeParams.KeyerParams.GainB = 1.0f;
  draus_mel2teil_1510C5_GRAS.EgdeParams.Threshold = 0.6f; //used only for plausibility
  draus_mel2teil_1510C5_GRAS.EgdeParams.SimpleThreshold = false;
  draus_mel2teil_1510C5_GRAS.EgdeParams.AutoThresholdDivider = 10;
  draus_mel2teil_1510C5_GRAS.EgdeParams.AutoThresholdadjust = -0.00f;// +0.018f;  //0.0f
  draus_mel2teil_1510C5_GRAS.EgdeParams.MedianFilterSize = 2; //2
  draus_mel2teil_1510C5_GRAS.EgdeParams.Rampwidth = 10;
  draus_mel2teil_1510C5_GRAS.EgdeParams.ForegroundBydefinition = 0.75;
  draus_mel2teil_1510C5_GRAS.EgdeParams.InnerTransparancyThreshold = 0.5;
  draus_mel2teil_1510C5_GRAS.EgdeParams.Sharpness = 15; //define hard egdes at 2!
  draus_mel2teil_1510C5_GRAS.EgdeParams.DesaturationDarkerFactor = 0.4f;
  draus_mel2teil_1510C5_GRAS.EgdeParams.SmallDetailsSize = 1;
  draus_mel2teil_1510C5_GRAS.EgdeParams.SmallDetailsSizeTolerance = 3;
  draus_mel2teil_1510C5_GRAS.EgdeParams.SmallDetailsTransparency = 0.8f;
  draus_mel2teil_1510C5_GRAS.Testbblending = false;
  draus_mel2teil_1510C5_GRAS.TestBack_R = 0.0f;
  draus_mel2teil_1510C5_GRAS.TestBack_G = 0.01f;
  draus_mel2teil_1510C5_GRAS.TestBack_B = 0.2f;

  imgproc::KeyJob draus_mel2teil_1510C5_hairth;
  draus_mel2teil_1510C5_hairth.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_mel2teil_1510C5_denoise\\";
  draus_mel2teil_1510C5_hairth.InputFileMask = "*.tif";
  draus_mel2teil_1510C5_hairth.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_mel2teil_1510C5_hairth\\";
  draus_mel2teil_1510C5_hairth.ProcSuffix = "_HAIRTH";
  draus_mel2teil_1510C5_hairth.Start = imgproc::KEYJOB_ALL;
  draus_mel2teil_1510C5_hairth.Number = imgproc::KEYJOB_ALL;
  draus_mel2teil_1510C5_hairth.Type = imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_mel2teil_1510C5_hairth.GlobalParams.BackgroundR = image::TTColorConv::ProcFromU8(225);
  draus_mel2teil_1510C5_hairth.GlobalParams.BackgroundG = image::TTColorConv::ProcFromU8(215);
  draus_mel2teil_1510C5_hairth.GlobalParams.BackgroundB = image::TTColorConv::ProcFromU8(210);
  draus_mel2teil_1510C5_hairth.GlobalParams.ForegroundR = image::TTColorConv::ProcFromU8(151);  //164
  draus_mel2teil_1510C5_hairth.GlobalParams.ForegroundG = image::TTColorConv::ProcFromU8(143);// 145
  draus_mel2teil_1510C5_hairth.GlobalParams.ForegroundB = image::TTColorConv::ProcFromU8(120); //136
  draus_mel2teil_1510C5_hairth.GlobalParams.ForegroundDarkestR = image::TTColorConv::ProcFromU8(106);
  draus_mel2teil_1510C5_hairth.GlobalParams.ForegroundDarkestG = image::TTColorConv::ProcFromU8(87);
  draus_mel2teil_1510C5_hairth.GlobalParams.ForegroundDarkestB = image::TTColorConv::ProcFromU8(75);
  draus_mel2teil_1510C5_hairth.GlobalParams.DarkerAdjustment = 0.7;
  draus_mel2teil_1510C5_hairth.GlobalParams.BuckleDefenceWidthBackground = 6;
  draus_mel2teil_1510C5_hairth.GlobalParams.BuckleDefenceWidthForeground = 7;
  draus_mel2teil_1510C5_hairth.GlobalParams.DetailRadius = 5.0f;
  draus_mel2teil_1510C5_hairth.GlobalParams.DetailAmount = 0.8f;
  draus_mel2teil_1510C5_hairth.GlobalParams.DetailOffset = -0.4f;
  draus_mel2teil_1510C5_hairth.Testbblending = false;
  draus_mel2teil_1510C5_hairth.TestBack_R = 0.0f;
  draus_mel2teil_1510C5_hairth.TestBack_G = 0.01f;
  draus_mel2teil_1510C5_hairth.TestBack_B = 0.2f;

  imgproc::KeyJob draus_mel2teil_1510C5_hairho;
  draus_mel2teil_1510C5_hairho.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_mel2teil_1510C5_denoise\\";
  draus_mel2teil_1510C5_hairho.InputFileMask = "*.tif";
  draus_mel2teil_1510C5_hairho.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_mel2teil_1510C5_hairho\\";
  draus_mel2teil_1510C5_hairho.ProcSuffix = "_HAIRHO";
  draus_mel2teil_1510C5_hairho.Start = imgproc::KEYJOB_ALL;
  draus_mel2teil_1510C5_hairho.Number = imgproc::KEYJOB_ALL;
  draus_mel2teil_1510C5_hairho.Type = imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_mel2teil_1510C5_hairho.GlobalParams.BackgroundR = image::TTColorConv::ProcFromU8(218);
  draus_mel2teil_1510C5_hairho.GlobalParams.BackgroundG = image::TTColorConv::ProcFromU8(210);
  draus_mel2teil_1510C5_hairho.GlobalParams.BackgroundB = image::TTColorConv::ProcFromU8(202);
  draus_mel2teil_1510C5_hairho.GlobalParams.ForegroundR = image::TTColorConv::ProcFromU8(245); 
  draus_mel2teil_1510C5_hairho.GlobalParams.ForegroundG = image::TTColorConv::ProcFromU8(216);
  draus_mel2teil_1510C5_hairho.GlobalParams.ForegroundB = image::TTColorConv::ProcFromU8(192); 
  draus_mel2teil_1510C5_hairho.GlobalParams.ForegroundDarkestR = image::TTColorConv::ProcFromU8(149);
  draus_mel2teil_1510C5_hairho.GlobalParams.ForegroundDarkestG = image::TTColorConv::ProcFromU8(107);
  draus_mel2teil_1510C5_hairho.GlobalParams.ForegroundDarkestB = image::TTColorConv::ProcFromU8(77);
  draus_mel2teil_1510C5_hairho.GlobalParams.DarkerAdjustment = 0.3f;
  draus_mel2teil_1510C5_hairho.GlobalParams.BuckleDefenceWidthBackground = 6;
  draus_mel2teil_1510C5_hairho.GlobalParams.BuckleDefenceWidthForeground = 7;
  draus_mel2teil_1510C5_hairho.GlobalParams.DetailRadius = 5.0f;
  draus_mel2teil_1510C5_hairho.GlobalParams.DetailAmount = 0.9f;
  draus_mel2teil_1510C5_hairho.GlobalParams.DetailOffset = -0.6f;
  draus_mel2teil_1510C5_hairho.Testbblending = false;
  draus_mel2teil_1510C5_hairho.TestBack_R = 0.0f;
  draus_mel2teil_1510C5_hairho.TestBack_G = 0.01f;
  draus_mel2teil_1510C5_hairho.TestBack_B = 0.2f;

  imgproc::KeyJob draus_mel2teil_1510C5_hairra;
  draus_mel2teil_1510C5_hairra.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_mel2teil_1510C5_denoise\\";
  draus_mel2teil_1510C5_hairra.InputFileMask = "*.tif";
  draus_mel2teil_1510C5_hairra.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_mel2teil_1510C5_hairra\\";
  draus_mel2teil_1510C5_hairra.ProcSuffix = "_HAIRRA";
  draus_mel2teil_1510C5_hairra.Start = imgproc::KEYJOB_ALL;
  draus_mel2teil_1510C5_hairra.Number = imgproc::KEYJOB_ALL;
  draus_mel2teil_1510C5_hairra.Type = imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_mel2teil_1510C5_hairra.GlobalParams.BackgroundR = image::TTColorConv::ProcFromU8(195);
  draus_mel2teil_1510C5_hairra.GlobalParams.BackgroundG = image::TTColorConv::ProcFromU8(192);
  draus_mel2teil_1510C5_hairra.GlobalParams.BackgroundB = image::TTColorConv::ProcFromU8(184);
  draus_mel2teil_1510C5_hairra.GlobalParams.ForegroundR = image::TTColorConv::ProcFromU8(224);
  draus_mel2teil_1510C5_hairra.GlobalParams.ForegroundG = image::TTColorConv::ProcFromU8(197);
  draus_mel2teil_1510C5_hairra.GlobalParams.ForegroundB = image::TTColorConv::ProcFromU8(172);
  draus_mel2teil_1510C5_hairra.GlobalParams.ForegroundDarkestR = image::TTColorConv::ProcFromU8(152);
  draus_mel2teil_1510C5_hairra.GlobalParams.ForegroundDarkestG = image::TTColorConv::ProcFromU8(122);
  draus_mel2teil_1510C5_hairra.GlobalParams.ForegroundDarkestB = image::TTColorConv::ProcFromU8(100);
  draus_mel2teil_1510C5_hairra.GlobalParams.DarkerAdjustment = 0.6f;
  draus_mel2teil_1510C5_hairra.GlobalParams.BuckleDefenceWidthBackground = 6;
  draus_mel2teil_1510C5_hairra.GlobalParams.BuckleDefenceWidthForeground = 4;
  draus_mel2teil_1510C5_hairra.GlobalParams.DetailRadius = 5.0f;
  draus_mel2teil_1510C5_hairra.GlobalParams.DetailAmount = 0.5f;
  draus_mel2teil_1510C5_hairra.GlobalParams.DetailOffset = -0.2f;
  draus_mel2teil_1510C5_hairra.Testbblending = false;
  draus_mel2teil_1510C5_hairra.TestBack_R = 0.0f;
  draus_mel2teil_1510C5_hairra.TestBack_G = 0.01f;
  draus_mel2teil_1510C5_hairra.TestBack_B = 0.2f;

  //**************************************** draus_agvortr_1512C7 *****************************************

  imgproc::KeyJob draus_agvortr_1512C7_hairth;
  draus_agvortr_1512C7_hairth.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_agvortr_1512C7_denoise\\";
  draus_agvortr_1512C7_hairth.InputFileMask = "*.tif";
  draus_agvortr_1512C7_hairth.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_agvortr_1512C7_hairth\\";
  draus_agvortr_1512C7_hairth.ProcSuffix = "_HAIRTH";
  draus_agvortr_1512C7_hairth.Start = imgproc::KEYJOB_ALL;
  draus_agvortr_1512C7_hairth.Number = imgproc::KEYJOB_ALL;
  draus_agvortr_1512C7_hairth.Type = imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_agvortr_1512C7_hairth.GlobalParams.BackgroundR = image::TTColorConv::ProcFromU8(227);
  draus_agvortr_1512C7_hairth.GlobalParams.BackgroundG = image::TTColorConv::ProcFromU8(223);
  draus_agvortr_1512C7_hairth.GlobalParams.BackgroundB = image::TTColorConv::ProcFromU8(214);
  draus_agvortr_1512C7_hairth.GlobalParams.ForegroundR = image::TTColorConv::ProcFromU8(152);
  draus_agvortr_1512C7_hairth.GlobalParams.ForegroundG = image::TTColorConv::ProcFromU8(125);
  draus_agvortr_1512C7_hairth.GlobalParams.ForegroundB = image::TTColorConv::ProcFromU8(116);
  draus_agvortr_1512C7_hairth.GlobalParams.ForegroundDarkestR = image::TTColorConv::ProcFromU8(88 + 16);
  draus_agvortr_1512C7_hairth.GlobalParams.ForegroundDarkestG = image::TTColorConv::ProcFromU8(66 + 19);
  draus_agvortr_1512C7_hairth.GlobalParams.ForegroundDarkestB = image::TTColorConv::ProcFromU8(55 + 18);
  draus_agvortr_1512C7_hairth.GlobalParams.DarkerAdjustment = 0.78f;
  draus_agvortr_1512C7_hairth.GlobalParams.BuckleDefenceWidthBackground = 6;
  draus_agvortr_1512C7_hairth.GlobalParams.BuckleDefenceWidthForeground = 7;
  draus_agvortr_1512C7_hairth.GlobalParams.DetailRadius = 5.0f;
  draus_agvortr_1512C7_hairth.GlobalParams.DetailAmount = 0.8f;
  draus_agvortr_1512C7_hairth.GlobalParams.DetailOffset = -0.4f;
  draus_agvortr_1512C7_hairth.Testbblending = false;
  draus_agvortr_1512C7_hairth.TestBack_R = 0.0f;
  draus_agvortr_1512C7_hairth.TestBack_G = 0.01f;
  draus_agvortr_1512C7_hairth.TestBack_B = 0.2f;

  imgproc::KeyJob draus_agvortr_1512C7_hairho;
  draus_agvortr_1512C7_hairho.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_agvortr_1512C7_denoise\\";
  draus_agvortr_1512C7_hairho.InputFileMask = "*.tif";
  draus_agvortr_1512C7_hairho.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_agvortr_1512C7_hairho\\";
  draus_agvortr_1512C7_hairho.ProcSuffix = "_HAIRHO";
  draus_agvortr_1512C7_hairho.Start = imgproc::KEYJOB_ALL;
  draus_agvortr_1512C7_hairho.Number = imgproc::KEYJOB_ALL;
  draus_agvortr_1512C7_hairho.Type = imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_agvortr_1512C7_hairho.GlobalParams.BackgroundR = image::TTColorConv::ProcFromU8(215);
  draus_agvortr_1512C7_hairho.GlobalParams.BackgroundG = image::TTColorConv::ProcFromU8(212);
  draus_agvortr_1512C7_hairho.GlobalParams.BackgroundB = image::TTColorConv::ProcFromU8(201);
  draus_agvortr_1512C7_hairho.GlobalParams.ForegroundR = image::TTColorConv::ProcFromU8(245);
  draus_agvortr_1512C7_hairho.GlobalParams.ForegroundG = image::TTColorConv::ProcFromU8(216);
  draus_agvortr_1512C7_hairho.GlobalParams.ForegroundB = image::TTColorConv::ProcFromU8(192);
  draus_agvortr_1512C7_hairho.GlobalParams.ForegroundDarkestR = image::TTColorConv::ProcFromU8(149);
  draus_agvortr_1512C7_hairho.GlobalParams.ForegroundDarkestG = image::TTColorConv::ProcFromU8(107);
  draus_agvortr_1512C7_hairho.GlobalParams.ForegroundDarkestB = image::TTColorConv::ProcFromU8(77);
  draus_agvortr_1512C7_hairho.GlobalParams.DarkerAdjustment = 0.3f;
  draus_agvortr_1512C7_hairho.GlobalParams.BuckleDefenceWidthBackground = 6;
  draus_agvortr_1512C7_hairho.GlobalParams.BuckleDefenceWidthForeground = 7;
  draus_agvortr_1512C7_hairho.GlobalParams.DetailRadius = 5.0f;
  draus_agvortr_1512C7_hairho.GlobalParams.DetailAmount = 0.9f;
  draus_agvortr_1512C7_hairho.GlobalParams.DetailOffset = -0.6f;
  draus_agvortr_1512C7_hairho.Testbblending = false;
  draus_agvortr_1512C7_hairho.TestBack_R = 0.0f;
  draus_agvortr_1512C7_hairho.TestBack_G = 0.01f;
  draus_agvortr_1512C7_hairho.TestBack_B = 0.2f;

  imgproc::KeyJob draus_agvortr_1512C7_hairra;
  draus_agvortr_1512C7_hairra.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_agvortr_1512C7_denoise\\";
  draus_agvortr_1512C7_hairra.InputFileMask = "*.tif";
  draus_agvortr_1512C7_hairra.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_agvortr_1512C7_hairra\\";
  draus_agvortr_1512C7_hairra.ProcSuffix = "_HAIRRA";
  draus_agvortr_1512C7_hairra.Start = imgproc::KEYJOB_ALL;
  draus_agvortr_1512C7_hairra.Number = imgproc::KEYJOB_ALL;
  draus_agvortr_1512C7_hairra.Type = imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_agvortr_1512C7_hairra.GlobalParams.BackgroundR = image::TTColorConv::ProcFromU8(195);
  draus_agvortr_1512C7_hairra.GlobalParams.BackgroundG = image::TTColorConv::ProcFromU8(192);
  draus_agvortr_1512C7_hairra.GlobalParams.BackgroundB = image::TTColorConv::ProcFromU8(184);
  draus_agvortr_1512C7_hairra.GlobalParams.ForegroundR = image::TTColorConv::ProcFromU8(224);
  draus_agvortr_1512C7_hairra.GlobalParams.ForegroundG = image::TTColorConv::ProcFromU8(197);
  draus_agvortr_1512C7_hairra.GlobalParams.ForegroundB = image::TTColorConv::ProcFromU8(172);
  draus_agvortr_1512C7_hairra.GlobalParams.ForegroundDarkestR = image::TTColorConv::ProcFromU8(152);
  draus_agvortr_1512C7_hairra.GlobalParams.ForegroundDarkestG = image::TTColorConv::ProcFromU8(122);
  draus_agvortr_1512C7_hairra.GlobalParams.ForegroundDarkestB = image::TTColorConv::ProcFromU8(100);
  draus_agvortr_1512C7_hairra.GlobalParams.DarkerAdjustment = 0.6;
  draus_agvortr_1512C7_hairra.GlobalParams.BuckleDefenceWidthBackground = 6;
  draus_agvortr_1512C7_hairra.GlobalParams.BuckleDefenceWidthForeground = 4;
  draus_agvortr_1512C7_hairra.GlobalParams.DetailRadius = 5.0f;
  draus_agvortr_1512C7_hairra.GlobalParams.DetailAmount = 0.5f;
  draus_agvortr_1512C7_hairra.GlobalParams.DetailOffset = -0.2f;
  draus_agvortr_1512C7_hairra.Testbblending = false;
  draus_agvortr_1512C7_hairra.TestBack_R = 0.0f;
  draus_agvortr_1512C7_hairra.TestBack_G = 0.01f;
  draus_agvortr_1512C7_hairra.TestBack_B = 0.2f;

  imgproc::KeyJob draus_agvortr_1512C7_EDGE;
  draus_agvortr_1512C7_EDGE.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_agvortr_1512C7_denoise";
  draus_agvortr_1512C7_EDGE.InputFileMask = "*.tif";
  draus_agvortr_1512C7_EDGE.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_agvortr_1512C7_edge\\";
  draus_agvortr_1512C7_EDGE.ProcSuffix = "_EDGE";
  draus_agvortr_1512C7_EDGE.Start = imgproc::KEYJOB_ALL;
  draus_agvortr_1512C7_EDGE.Number = imgproc::KEYJOB_ALL;
  draus_agvortr_1512C7_EDGE.Type = imgproc::KEYTYPE_EDGE_KEYER; // imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_agvortr_1512C7_EDGE.EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;
  draus_agvortr_1512C7_EDGE.EgdeParams.KeyerParams.KeyerType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH;
  draus_agvortr_1512C7_EDGE.EgdeParams.KeyerParams.GainR = 0.0f;
  draus_agvortr_1512C7_EDGE.EgdeParams.KeyerParams.GainG = 0.0f;
  draus_agvortr_1512C7_EDGE.EgdeParams.KeyerParams.GainB = 1.0f;
  draus_agvortr_1512C7_EDGE.EgdeParams.Threshold = 0.6f; //used only for plausibility
  draus_agvortr_1512C7_EDGE.EgdeParams.SimpleThreshold = false;
  draus_agvortr_1512C7_EDGE.EgdeParams.AutoThresholdDivider = 20;
  draus_agvortr_1512C7_EDGE.EgdeParams.AutoThresholdadjust = -0.04f;// +0.018f;  //0.0f
  draus_agvortr_1512C7_EDGE.EgdeParams.MedianFilterSize = 1; //2
  draus_agvortr_1512C7_EDGE.EgdeParams.Rampwidth = 10;
  draus_agvortr_1512C7_EDGE.EgdeParams.ForegroundBydefinition = 0.75;
  draus_agvortr_1512C7_EDGE.EgdeParams.InnerTransparancyThreshold = 0.5;
  draus_agvortr_1512C7_EDGE.EgdeParams.Sharpness = 3; //define hard egdes at 2!
  draus_agvortr_1512C7_EDGE.EgdeParams.DesaturationDarkerFactor = 0.4f;
  draus_agvortr_1512C7_EDGE.EgdeParams.SmallDetailsSize = 1;
  draus_agvortr_1512C7_EDGE.EgdeParams.SmallDetailsSizeTolerance = 3;
  draus_agvortr_1512C7_EDGE.EgdeParams.SmallDetailsTransparency = 0.8f;
  draus_agvortr_1512C7_EDGE.Testbblending = false;
  draus_agvortr_1512C7_EDGE.TestBack_R = 0.0f;
  draus_agvortr_1512C7_EDGE.TestBack_G = 0.01f;
  draus_agvortr_1512C7_EDGE.TestBack_B = 0.2f;

  imgproc::KeyJob draus_agvortr_1512C7_EDGEW;
  draus_agvortr_1512C7_EDGEW.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_agvortr_1512C7_denoise";
  draus_agvortr_1512C7_EDGEW.InputFileMask = "*.tif";
  draus_agvortr_1512C7_EDGEW.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_agvortr_1512C7_edgew\\";
  draus_agvortr_1512C7_EDGEW.ProcSuffix = "_EDGEW";
  draus_agvortr_1512C7_EDGEW.Start = imgproc::KEYJOB_ALL;
  draus_agvortr_1512C7_EDGEW.Number = imgproc::KEYJOB_ALL;
  draus_agvortr_1512C7_EDGEW.Type = imgproc::KEYTYPE_EDGE_KEYER; // imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_agvortr_1512C7_EDGEW.EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;
  draus_agvortr_1512C7_EDGEW.EgdeParams.KeyerParams.KeyerType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH;
  draus_agvortr_1512C7_EDGEW.EgdeParams.KeyerParams.GainR = 0.0f;
  draus_agvortr_1512C7_EDGEW.EgdeParams.KeyerParams.GainG = 0.0f;
  draus_agvortr_1512C7_EDGEW.EgdeParams.KeyerParams.GainB = 1.0f;
  draus_agvortr_1512C7_EDGEW.EgdeParams.Threshold = 0.6f; //used only for plausibility
  draus_agvortr_1512C7_EDGEW.EgdeParams.SimpleThreshold = false;
  draus_agvortr_1512C7_EDGEW.EgdeParams.AutoThresholdDivider = 20;
  draus_agvortr_1512C7_EDGEW.EgdeParams.AutoThresholdadjust = -0.25f;// +0.018f;  //0.0f
  draus_agvortr_1512C7_EDGEW.EgdeParams.MedianFilterSize = 1; //2
  draus_agvortr_1512C7_EDGEW.EgdeParams.Rampwidth = 10;
  draus_agvortr_1512C7_EDGEW.EgdeParams.ForegroundBydefinition = 0.75;
  draus_agvortr_1512C7_EDGEW.EgdeParams.InnerTransparancyThreshold = 0.5;
  draus_agvortr_1512C7_EDGEW.EgdeParams.Sharpness = 3; //define hard egdes at 2!
  draus_agvortr_1512C7_EDGEW.EgdeParams.DesaturationDarkerFactor = 0.4f;
  draus_agvortr_1512C7_EDGEW.EgdeParams.SmallDetailsSize = 1;
  draus_agvortr_1512C7_EDGEW.EgdeParams.SmallDetailsSizeTolerance = 3;
  draus_agvortr_1512C7_EDGEW.EgdeParams.SmallDetailsTransparency = 0.1f;
  draus_agvortr_1512C7_EDGEW.Testbblending = false;
  draus_agvortr_1512C7_EDGEW.TestBack_R = 0.0f;
  draus_agvortr_1512C7_EDGEW.TestBack_G = 0.01f;
  draus_agvortr_1512C7_EDGEW.TestBack_B = 0.2f;

  imgproc::KeyJob draus_agvortr_1512C7_GRAS;
  draus_agvortr_1512C7_GRAS.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_agvortr_1512C7_denoise";
  draus_agvortr_1512C7_GRAS.InputFileMask = "*.tif";
  draus_agvortr_1512C7_GRAS.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_agvortr_1512C7_gras\\";
  draus_agvortr_1512C7_GRAS.ProcSuffix = "_GRAS";
  draus_agvortr_1512C7_GRAS.Start = imgproc::KEYJOB_ALL;
  draus_agvortr_1512C7_GRAS.Number = imgproc::KEYJOB_ALL;
  draus_agvortr_1512C7_GRAS.Type = imgproc::KEYTYPE_EDGE_KEYER; // imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_agvortr_1512C7_GRAS.EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;
  draus_agvortr_1512C7_GRAS.EgdeParams.KeyerParams.KeyerType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH;
  draus_agvortr_1512C7_GRAS.EgdeParams.KeyerParams.GainR = 0.0f;
  draus_agvortr_1512C7_GRAS.EgdeParams.KeyerParams.GainG = 0.0f;
  draus_agvortr_1512C7_GRAS.EgdeParams.KeyerParams.GainB = 1.0f;
  draus_agvortr_1512C7_GRAS.EgdeParams.Threshold = 0.6f; //used only for plausibility
  draus_agvortr_1512C7_GRAS.EgdeParams.SimpleThreshold = false;
  draus_agvortr_1512C7_GRAS.EgdeParams.AutoThresholdDivider = 10;
  draus_agvortr_1512C7_GRAS.EgdeParams.AutoThresholdadjust = -0.00f;// +0.018f;  //0.0f
  draus_agvortr_1512C7_GRAS.EgdeParams.MedianFilterSize = 2; //2
  draus_agvortr_1512C7_GRAS.EgdeParams.Rampwidth = 10;
  draus_agvortr_1512C7_GRAS.EgdeParams.ForegroundBydefinition = 0.75;
  draus_agvortr_1512C7_GRAS.EgdeParams.InnerTransparancyThreshold = 0.5;
  draus_agvortr_1512C7_GRAS.EgdeParams.Sharpness = 15; //define hard egdes at 2!
  draus_agvortr_1512C7_GRAS.EgdeParams.DesaturationDarkerFactor = 0.4f;
  draus_agvortr_1512C7_GRAS.EgdeParams.SmallDetailsSize = 1;
  draus_agvortr_1512C7_GRAS.EgdeParams.SmallDetailsSizeTolerance = 3;
  draus_agvortr_1512C7_GRAS.EgdeParams.SmallDetailsTransparency = 0.8f;
  draus_agvortr_1512C7_GRAS.Testbblending = false;
  draus_agvortr_1512C7_GRAS.TestBack_R = 0.0f;
  draus_agvortr_1512C7_GRAS.TestBack_G = 0.01f;
  draus_agvortr_1512C7_GRAS.TestBack_B = 0.2f;

  //**************************************** draus_3taktmel_1542C12 *****************************************

  imgproc::KeyJob draus_3taktmel_1542C12hairth;
  draus_3taktmel_1542C12hairth.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_3taktmel_1542C12_denoise\\";
  draus_3taktmel_1542C12hairth.InputFileMask = "*.tif";
  draus_3taktmel_1542C12hairth.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_3taktmel_1542C12_hairth\\";
  draus_3taktmel_1542C12hairth.ProcSuffix = "_HAIRTH";
  draus_3taktmel_1542C12hairth.Start = imgproc::KEYJOB_ALL;
  draus_3taktmel_1542C12hairth.Number = imgproc::KEYJOB_ALL;
  draus_3taktmel_1542C12hairth.Type = imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_3taktmel_1542C12hairth.GlobalParams.BackgroundR = image::TTColorConv::ProcFromU8(238);
  draus_3taktmel_1542C12hairth.GlobalParams.BackgroundG = image::TTColorConv::ProcFromU8(232);
  draus_3taktmel_1542C12hairth.GlobalParams.BackgroundB = image::TTColorConv::ProcFromU8(227);
  draus_3taktmel_1542C12hairth.GlobalParams.ForegroundR = image::TTColorConv::ProcFromU8(120);
  draus_3taktmel_1542C12hairth.GlobalParams.ForegroundG = image::TTColorConv::ProcFromU8(106);
  draus_3taktmel_1542C12hairth.GlobalParams.ForegroundB = image::TTColorConv::ProcFromU8(94);
  draus_3taktmel_1542C12hairth.GlobalParams.ForegroundDarkestR = image::TTColorConv::ProcFromU8(106);
  draus_3taktmel_1542C12hairth.GlobalParams.ForegroundDarkestG = image::TTColorConv::ProcFromU8(84);
  draus_3taktmel_1542C12hairth.GlobalParams.ForegroundDarkestB = image::TTColorConv::ProcFromU8(72);
  draus_3taktmel_1542C12hairth.GlobalParams.DarkerAdjustment = 0.64f;
  draus_3taktmel_1542C12hairth.GlobalParams.BuckleDefenceWidthBackground = 6;
  draus_3taktmel_1542C12hairth.GlobalParams.BuckleDefenceWidthForeground = 7;
  draus_3taktmel_1542C12hairth.GlobalParams.DetailRadius = 5.0f;
  draus_3taktmel_1542C12hairth.GlobalParams.DetailAmount = 0.8f;
  draus_3taktmel_1542C12hairth.GlobalParams.DetailOffset = -0.4f;
  draus_3taktmel_1542C12hairth.Testbblending = false;
  draus_3taktmel_1542C12hairth.TestBack_R = 0.0f;
  draus_3taktmel_1542C12hairth.TestBack_G = 0.01f;
  draus_3taktmel_1542C12hairth.TestBack_B = 0.2f;

  imgproc::KeyJob draus_3taktmel_1542C12_hairho;
  draus_3taktmel_1542C12_hairho.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_3taktmel_1542C12_denoise\\";
  draus_3taktmel_1542C12_hairho.InputFileMask = "*.tif";
  draus_3taktmel_1542C12_hairho.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_3taktmel_1542C12_hairho\\";
  draus_3taktmel_1542C12_hairho.ProcSuffix = "_HAIRHO";
  draus_3taktmel_1542C12_hairho.Start = imgproc::KEYJOB_ALL;
  draus_3taktmel_1542C12_hairho.Number = imgproc::KEYJOB_ALL;
  draus_3taktmel_1542C12_hairho.Type = imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_3taktmel_1542C12_hairho.GlobalParams.BackgroundR = image::TTColorConv::ProcFromU8(229);
  draus_3taktmel_1542C12_hairho.GlobalParams.BackgroundG = image::TTColorConv::ProcFromU8(225);
  draus_3taktmel_1542C12_hairho.GlobalParams.BackgroundB = image::TTColorConv::ProcFromU8(219);
  draus_3taktmel_1542C12_hairho.GlobalParams.ForegroundR = image::TTColorConv::ProcFromU8(186);
  draus_3taktmel_1542C12_hairho.GlobalParams.ForegroundG = image::TTColorConv::ProcFromU8(165);
  draus_3taktmel_1542C12_hairho.GlobalParams.ForegroundB = image::TTColorConv::ProcFromU8(145);
  draus_3taktmel_1542C12_hairho.GlobalParams.ForegroundDarkestR = image::TTColorConv::ProcFromU8(137);
  draus_3taktmel_1542C12_hairho.GlobalParams.ForegroundDarkestG = image::TTColorConv::ProcFromU8(108);
  draus_3taktmel_1542C12_hairho.GlobalParams.ForegroundDarkestB = image::TTColorConv::ProcFromU8(85);
  draus_3taktmel_1542C12_hairho.GlobalParams.DarkerAdjustment = 0.0;
  draus_3taktmel_1542C12_hairho.GlobalParams.BuckleDefenceWidthBackground = 6;
  draus_3taktmel_1542C12_hairho.GlobalParams.BuckleDefenceWidthForeground = 7;
  draus_3taktmel_1542C12_hairho.GlobalParams.DetailRadius = 5.0f;
  draus_3taktmel_1542C12_hairho.GlobalParams.DetailAmount = 0.9f;
  draus_3taktmel_1542C12_hairho.GlobalParams.DetailOffset = -0.6f;
  draus_3taktmel_1542C12_hairho.Testbblending = false;
  draus_3taktmel_1542C12_hairho.TestBack_R = 0.0f;
  draus_3taktmel_1542C12_hairho.TestBack_G = 0.01f;
  draus_3taktmel_1542C12_hairho.TestBack_B = 0.2f;


  imgproc::KeyJob draus_3taktmel_1542C12_EDGE;
  draus_3taktmel_1542C12_EDGE.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_3taktmel_1542C12_denoise";
  draus_3taktmel_1542C12_EDGE.InputFileMask = "*.tif";
  draus_3taktmel_1542C12_EDGE.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_3taktmel_1542C12_edge\\";
  draus_3taktmel_1542C12_EDGE.ProcSuffix = "_EDGE";
  draus_3taktmel_1542C12_EDGE.Start =imgproc::KEYJOB_ALL;
  draus_3taktmel_1542C12_EDGE.Number = imgproc::KEYJOB_ALL;
  draus_3taktmel_1542C12_EDGE.Type = imgproc::KEYTYPE_EDGE_KEYER; // imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_3taktmel_1542C12_EDGE.EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;
  draus_3taktmel_1542C12_EDGE.EgdeParams.KeyerParams.KeyerType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH;
  draus_3taktmel_1542C12_EDGE.EgdeParams.KeyerParams.GainR = -0.9f;
  draus_3taktmel_1542C12_EDGE.EgdeParams.KeyerParams.GainG = 0.4f;
  draus_3taktmel_1542C12_EDGE.EgdeParams.KeyerParams.GainB = 1.64f;
  draus_3taktmel_1542C12_EDGE.EgdeParams.Threshold = 0.8f; //used only for plausibility
  draus_3taktmel_1542C12_EDGE.EgdeParams.AutoThresholdDivider = 15;
  draus_3taktmel_1542C12_EDGE.EgdeParams.AutoThresholdadjust = -0.04f;// +0.018f;  //0.0f
  draus_3taktmel_1542C12_EDGE.EgdeParams.MedianFilterSize = 1; //2
  draus_3taktmel_1542C12_EDGE.EgdeParams.Rampwidth = 10;
  draus_3taktmel_1542C12_EDGE.EgdeParams.ForegroundBydefinition = 0.75;
  draus_3taktmel_1542C12_EDGE.EgdeParams.InnerTransparancyThreshold = 0.5;
  draus_3taktmel_1542C12_EDGE.EgdeParams.Sharpness = 3; //define hard egdes at 2!
  draus_3taktmel_1542C12_EDGE.EgdeParams.DesaturationDarkerFactor = 0.3f;
  draus_3taktmel_1542C12_EDGE.EgdeParams.SmallDetailsSize = 1;
  draus_3taktmel_1542C12_EDGE.EgdeParams.SmallDetailsSizeTolerance = 3;
  draus_3taktmel_1542C12_EDGE.EgdeParams.SmallDetailsTransparency = 0.1f;
  draus_3taktmel_1542C12_EDGE.Testbblending = false;
  draus_3taktmel_1542C12_EDGE.TestBack_R = 0.0f;
  draus_3taktmel_1542C12_EDGE.TestBack_G = 0.01f;
  draus_3taktmel_1542C12_EDGE.TestBack_B = 0.2f;

  imgproc::KeyJob draus_3taktmel_1542C12_GRAS;
  draus_3taktmel_1542C12_GRAS.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_3taktmel_1542C12_denoise";
  draus_3taktmel_1542C12_GRAS.InputFileMask = "*.tif";
  draus_3taktmel_1542C12_GRAS.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_3taktmel_1542C12_gras\\";
  draus_3taktmel_1542C12_GRAS.ProcSuffix = "_GRAS";
  draus_3taktmel_1542C12_GRAS.Start = imgproc::KEYJOB_ALL;
  draus_3taktmel_1542C12_GRAS.Number = imgproc::KEYJOB_ALL;
  draus_3taktmel_1542C12_GRAS.Type = imgproc::KEYTYPE_EDGE_KEYER; // imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_3taktmel_1542C12_GRAS.EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;
  draus_3taktmel_1542C12_GRAS.EgdeParams.KeyerParams.KeyerType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH;
  draus_3taktmel_1542C12_GRAS.EgdeParams.KeyerParams.GainR = -0.9f;
  draus_3taktmel_1542C12_GRAS.EgdeParams.KeyerParams.GainG = 0.4f;
  draus_3taktmel_1542C12_GRAS.EgdeParams.KeyerParams.GainB = 1.64f;
  draus_3taktmel_1542C12_GRAS.EgdeParams.Threshold = 0.8f; //used only for plausibility
  draus_3taktmel_1542C12_GRAS.EgdeParams.AutoThresholdDivider = 15;
  draus_3taktmel_1542C12_GRAS.EgdeParams.AutoThresholdadjust = -0.1f;// +0.018f;  //0.0f
  draus_3taktmel_1542C12_GRAS.EgdeParams.MedianFilterSize = 2; //2
  draus_3taktmel_1542C12_GRAS.EgdeParams.Rampwidth = 10;
  draus_3taktmel_1542C12_GRAS.EgdeParams.ForegroundBydefinition = 0.75;
  draus_3taktmel_1542C12_GRAS.EgdeParams.InnerTransparancyThreshold = 0.5;
  draus_3taktmel_1542C12_GRAS.EgdeParams.Sharpness = 15; //define hard egdes at 2!
  draus_3taktmel_1542C12_GRAS.EgdeParams.DesaturationDarkerFactor = 0.3f;
  draus_3taktmel_1542C12_GRAS.EgdeParams.SmallDetailsSize = 1;
  draus_3taktmel_1542C12_GRAS.EgdeParams.SmallDetailsSizeTolerance = 4;
  draus_3taktmel_1542C12_GRAS.EgdeParams.SmallDetailsTransparency = 0.8f;
  draus_3taktmel_1542C12_GRAS.Testbblending = false;
  draus_3taktmel_1542C12_GRAS.TestBack_R = 0.0f;
  draus_3taktmel_1542C12_GRAS.TestBack_G = 0.01f;
  draus_3taktmel_1542C12_GRAS.TestBack_B = 0.2f;

  imgproc::KeyJob draus_3taktmel_1542C12_DARK;
  draus_3taktmel_1542C12_DARK.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_3taktmel_1542C12_denoise";
  draus_3taktmel_1542C12_DARK.InputFileMask = "*.tif";
  draus_3taktmel_1542C12_DARK.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_3taktmel_1542C12_edgedark\\";
  draus_3taktmel_1542C12_DARK.ProcSuffix = "_DARK";
  draus_3taktmel_1542C12_DARK.Start = imgproc::KEYJOB_ALL;
  draus_3taktmel_1542C12_DARK.Number = imgproc::KEYJOB_ALL;
  draus_3taktmel_1542C12_DARK.Type = imgproc::KEYTYPE_EDGE_KEYER; // imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_3taktmel_1542C12_DARK.EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;
  draus_3taktmel_1542C12_DARK.EgdeParams.KeyerParams.KeyerType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH;
  draus_3taktmel_1542C12_DARK.EgdeParams.KeyerParams.GainR = -0.9f;
  draus_3taktmel_1542C12_DARK.EgdeParams.KeyerParams.GainG = 0.4f;
  draus_3taktmel_1542C12_DARK.EgdeParams.KeyerParams.GainB = 1.64f;
  draus_3taktmel_1542C12_DARK.EgdeParams.Threshold = 0.8f; //used only for plausibility
  draus_3taktmel_1542C12_DARK.EgdeParams.AutoThresholdDivider = 15;
  draus_3taktmel_1542C12_DARK.EgdeParams.AutoThresholdadjust = -0.4f;// +0.018f;  //0.0f
  draus_3taktmel_1542C12_DARK.EgdeParams.MedianFilterSize = 1; //2
  draus_3taktmel_1542C12_DARK.EgdeParams.Rampwidth = 10;
  draus_3taktmel_1542C12_DARK.EgdeParams.ForegroundBydefinition = 0.75;
  draus_3taktmel_1542C12_DARK.EgdeParams.InnerTransparancyThreshold = 0.5;
  draus_3taktmel_1542C12_DARK.EgdeParams.Sharpness = 15; //define hard egdes at 2!
  draus_3taktmel_1542C12_DARK.EgdeParams.DesaturationDarkerFactor = 0.5f;
  draus_3taktmel_1542C12_DARK.EgdeParams.SmallDetailsSize = 1;
  draus_3taktmel_1542C12_DARK.EgdeParams.SmallDetailsSizeTolerance = 4;
  draus_3taktmel_1542C12_DARK.EgdeParams.SmallDetailsTransparency = 0.8f;
  draus_3taktmel_1542C12_DARK.Testbblending = false;
  draus_3taktmel_1542C12_DARK.TestBack_R = 0.0f;
  draus_3taktmel_1542C12_DARK.TestBack_G = 0.01f;
  draus_3taktmel_1542C12_DARK.TestBack_B = 0.2f;


  //**************************************** draus_melhinten_1545C14 *****************************************

  imgproc::KeyJob draus_melhinten_1545C14hairth;
  draus_melhinten_1545C14hairth.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_melhinten_1545C14_denoise\\";
  draus_melhinten_1545C14hairth.InputFileMask = "*.tif";
  draus_melhinten_1545C14hairth.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_melhinten_1545C14_hairth\\";
  draus_melhinten_1545C14hairth.ProcSuffix = "_HAIRTH";
  draus_melhinten_1545C14hairth.Start = imgproc::KEYJOB_ALL;
  draus_melhinten_1545C14hairth.Number = imgproc::KEYJOB_ALL;
  draus_melhinten_1545C14hairth.Type = imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_melhinten_1545C14hairth.GlobalParams.BackgroundR = image::TTColorConv::ProcFromU8(255);
  draus_melhinten_1545C14hairth.GlobalParams.BackgroundG = image::TTColorConv::ProcFromU8(252);
  draus_melhinten_1545C14hairth.GlobalParams.BackgroundB = image::TTColorConv::ProcFromU8(251);
  draus_melhinten_1545C14hairth.GlobalParams.ForegroundR = image::TTColorConv::ProcFromU8(137);
  draus_melhinten_1545C14hairth.GlobalParams.ForegroundG = image::TTColorConv::ProcFromU8(119);
  draus_melhinten_1545C14hairth.GlobalParams.ForegroundB = image::TTColorConv::ProcFromU8(110);
  draus_melhinten_1545C14hairth.GlobalParams.ForegroundDarkestR = image::TTColorConv::ProcFromU8(106);
  draus_melhinten_1545C14hairth.GlobalParams.ForegroundDarkestG = image::TTColorConv::ProcFromU8(84);
  draus_melhinten_1545C14hairth.GlobalParams.ForegroundDarkestB = image::TTColorConv::ProcFromU8(72);
  draus_melhinten_1545C14hairth.GlobalParams.DarkerAdjustment = 0.64f;
  draus_melhinten_1545C14hairth.GlobalParams.BuckleDefenceWidthBackground = 6;
  draus_melhinten_1545C14hairth.GlobalParams.BuckleDefenceWidthForeground = 7;
  draus_melhinten_1545C14hairth.GlobalParams.DetailRadius = 5.0f;
  draus_melhinten_1545C14hairth.GlobalParams.DetailAmount = 0.8f;
  draus_melhinten_1545C14hairth.GlobalParams.DetailOffset = -0.4f;
  draus_melhinten_1545C14hairth.Testbblending = false;
  draus_melhinten_1545C14hairth.TestBack_R = 0.0f;
  draus_melhinten_1545C14hairth.TestBack_G = 0.01f;
  draus_melhinten_1545C14hairth.TestBack_B = 0.2f;

  imgproc::KeyJob draus_melhinten_1545C14_hairho;
  draus_melhinten_1545C14_hairho.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_melhinten_1545C14_denoise\\";
  draus_melhinten_1545C14_hairho.InputFileMask = "*.tif";
  draus_melhinten_1545C14_hairho.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_melhinten_1545C14_hairho\\";
  draus_melhinten_1545C14_hairho.ProcSuffix = "_HAIRHO";
  draus_melhinten_1545C14_hairho.Start = imgproc::KEYJOB_ALL;
  draus_melhinten_1545C14_hairho.Number = imgproc::KEYJOB_ALL;
  draus_melhinten_1545C14_hairho.Type = imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_melhinten_1545C14_hairho.GlobalParams.BackgroundR = image::TTColorConv::ProcFromU8(244);
  draus_melhinten_1545C14_hairho.GlobalParams.BackgroundG = image::TTColorConv::ProcFromU8(241);
  draus_melhinten_1545C14_hairho.GlobalParams.BackgroundB = image::TTColorConv::ProcFromU8(237);
  draus_melhinten_1545C14_hairho.GlobalParams.ForegroundR = image::TTColorConv::ProcFromU8(209);
  draus_melhinten_1545C14_hairho.GlobalParams.ForegroundG = image::TTColorConv::ProcFromU8(187);
  draus_melhinten_1545C14_hairho.GlobalParams.ForegroundB = image::TTColorConv::ProcFromU8(164);
  draus_melhinten_1545C14_hairho.GlobalParams.ForegroundDarkestR = image::TTColorConv::ProcFromU8(170);
  draus_melhinten_1545C14_hairho.GlobalParams.ForegroundDarkestG = image::TTColorConv::ProcFromU8(142);
  draus_melhinten_1545C14_hairho.GlobalParams.ForegroundDarkestB = image::TTColorConv::ProcFromU8(121);
  draus_melhinten_1545C14_hairho.GlobalParams.DarkerAdjustment = 0.57f;
  draus_melhinten_1545C14_hairho.GlobalParams.BuckleDefenceWidthBackground = 6;
  draus_melhinten_1545C14_hairho.GlobalParams.BuckleDefenceWidthForeground = 7;
  draus_melhinten_1545C14_hairho.GlobalParams.DetailRadius = 5.0f;
  draus_melhinten_1545C14_hairho.GlobalParams.DetailAmount = 0.9f;
  draus_melhinten_1545C14_hairho.GlobalParams.DetailOffset = -0.6f;
  draus_melhinten_1545C14_hairho.Testbblending = false;
  draus_melhinten_1545C14_hairho.TestBack_R = 0.0f;
  draus_melhinten_1545C14_hairho.TestBack_G = 0.01f;
  draus_melhinten_1545C14_hairho.TestBack_B = 0.2f;


  imgproc::KeyJob draus_melhinten_1545C14_EDGE;
  draus_melhinten_1545C14_EDGE.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_melhinten_1545C14_denoise";
  draus_melhinten_1545C14_EDGE.InputFileMask = "*.tif";
  draus_melhinten_1545C14_EDGE.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_melhinten_1545C14_edge\\";
  draus_melhinten_1545C14_EDGE.ProcSuffix = "_EDGE";
  draus_melhinten_1545C14_EDGE.Start = imgproc::KEYJOB_ALL;
  draus_melhinten_1545C14_EDGE.Number = imgproc::KEYJOB_ALL;
  draus_melhinten_1545C14_EDGE.Type = imgproc::KEYTYPE_EDGE_KEYER; // imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_melhinten_1545C14_EDGE.EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;
  draus_melhinten_1545C14_EDGE.EgdeParams.KeyerParams.KeyerType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH;
  draus_melhinten_1545C14_EDGE.EgdeParams.KeyerParams.GainR = -0.9f;
  draus_melhinten_1545C14_EDGE.EgdeParams.KeyerParams.GainG = 0.4f;
  draus_melhinten_1545C14_EDGE.EgdeParams.KeyerParams.GainB = 1.64f;
  draus_melhinten_1545C14_EDGE.EgdeParams.Threshold = 0.8f; //used only for plausibility
  draus_melhinten_1545C14_EDGE.EgdeParams.AutoThresholdDivider = 15;
  draus_melhinten_1545C14_EDGE.EgdeParams.AutoThresholdadjust = -0.00f;// +0.018f;  //0.0f
  draus_melhinten_1545C14_EDGE.EgdeParams.MedianFilterSize = 1; //2
  draus_melhinten_1545C14_EDGE.EgdeParams.Rampwidth = 10;
  draus_melhinten_1545C14_EDGE.EgdeParams.ForegroundBydefinition = 0.75;
  draus_melhinten_1545C14_EDGE.EgdeParams.InnerTransparancyThreshold = 0.5;
  draus_melhinten_1545C14_EDGE.EgdeParams.Sharpness = 3; //define hard egdes at 2!
  draus_melhinten_1545C14_EDGE.EgdeParams.DesaturationDarkerFactor = 0.2f;
  draus_melhinten_1545C14_EDGE.EgdeParams.SmallDetailsSize = 1;
  draus_melhinten_1545C14_EDGE.EgdeParams.SmallDetailsSizeTolerance = 3;
  draus_melhinten_1545C14_EDGE.EgdeParams.SmallDetailsTransparency = 0.1f;
  draus_melhinten_1545C14_EDGE.Testbblending = false;
  draus_melhinten_1545C14_EDGE.TestBack_R = 0.0f;
  draus_melhinten_1545C14_EDGE.TestBack_G = 0.01f;
  draus_melhinten_1545C14_EDGE.TestBack_B = 0.2f;

  imgproc::KeyJob draus_melhinten_1545C14_GRAS;
  draus_melhinten_1545C14_GRAS.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_melhinten_1545C14_denoise";
  draus_melhinten_1545C14_GRAS.InputFileMask = "*.tif";
  draus_melhinten_1545C14_GRAS.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_melhinten_1545C14_gras\\";
  draus_melhinten_1545C14_GRAS.ProcSuffix = "_GRAS";
  draus_melhinten_1545C14_GRAS.Start = imgproc::KEYJOB_ALL;
  draus_melhinten_1545C14_GRAS.Number = imgproc::KEYJOB_ALL;
  draus_melhinten_1545C14_GRAS.Type = imgproc::KEYTYPE_EDGE_KEYER; // imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_melhinten_1545C14_GRAS.EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;
  draus_melhinten_1545C14_GRAS.EgdeParams.KeyerParams.KeyerType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH;
  draus_melhinten_1545C14_GRAS.EgdeParams.KeyerParams.GainR = -0.9f;
  draus_melhinten_1545C14_GRAS.EgdeParams.KeyerParams.GainG = 0.4f;
  draus_melhinten_1545C14_GRAS.EgdeParams.KeyerParams.GainB = 1.64f;
  draus_melhinten_1545C14_GRAS.EgdeParams.Threshold = 0.8f; //used only for plausibility
  draus_melhinten_1545C14_GRAS.EgdeParams.AutoThresholdDivider = 15;
  draus_melhinten_1545C14_GRAS.EgdeParams.AutoThresholdadjust = -0.2f;// +0.018f;  //0.0f
  draus_melhinten_1545C14_GRAS.EgdeParams.MedianFilterSize = 2; //2
  draus_melhinten_1545C14_GRAS.EgdeParams.Rampwidth = 10;
  draus_melhinten_1545C14_GRAS.EgdeParams.ForegroundBydefinition = 0.75;
  draus_melhinten_1545C14_GRAS.EgdeParams.InnerTransparancyThreshold = 0.5;
  draus_melhinten_1545C14_GRAS.EgdeParams.Sharpness = 15; //define hard egdes at 2!
  draus_melhinten_1545C14_GRAS.EgdeParams.DesaturationDarkerFactor = 0.3f;
  draus_melhinten_1545C14_GRAS.EgdeParams.SmallDetailsSize = 1;
  draus_melhinten_1545C14_GRAS.EgdeParams.SmallDetailsSizeTolerance = 4;
  draus_melhinten_1545C14_GRAS.EgdeParams.SmallDetailsTransparency = 0.8f;
  draus_melhinten_1545C14_GRAS.Testbblending = false;
  draus_melhinten_1545C14_GRAS.TestBack_R = 0.0f;
  draus_melhinten_1545C14_GRAS.TestBack_G = 0.01f;
  draus_melhinten_1545C14_GRAS.TestBack_B = 0.2f;

  imgproc::KeyJob draus_melhinten_1545C14_DARK;
  draus_melhinten_1545C14_DARK.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_melhinten_1545C14_denoise";
  draus_melhinten_1545C14_DARK.InputFileMask = "*.tif";
  draus_melhinten_1545C14_DARK.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_melhinten_1545C14_edgedark\\";
  draus_melhinten_1545C14_DARK.ProcSuffix = "_DARK";
  draus_melhinten_1545C14_DARK.Start = imgproc::KEYJOB_ALL;
  draus_melhinten_1545C14_DARK.Number = imgproc::KEYJOB_ALL;
  draus_melhinten_1545C14_DARK.Type = imgproc::KEYTYPE_EDGE_KEYER; // imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_melhinten_1545C14_DARK.EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;
  draus_melhinten_1545C14_DARK.EgdeParams.KeyerParams.KeyerType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH;
  draus_melhinten_1545C14_DARK.EgdeParams.KeyerParams.GainR = -0.9f;
  draus_melhinten_1545C14_DARK.EgdeParams.KeyerParams.GainG = 0.4f;
  draus_melhinten_1545C14_DARK.EgdeParams.KeyerParams.GainB = 1.64f;
  draus_melhinten_1545C14_DARK.EgdeParams.Threshold = 0.8f; //used only for plausibility
  draus_melhinten_1545C14_DARK.EgdeParams.AutoThresholdDivider = 15;
  draus_melhinten_1545C14_DARK.EgdeParams.AutoThresholdadjust = -0.3f;// +0.018f;  //0.0f
  draus_melhinten_1545C14_DARK.EgdeParams.MedianFilterSize = 1; //2
  draus_melhinten_1545C14_DARK.EgdeParams.Rampwidth = 10;
  draus_melhinten_1545C14_DARK.EgdeParams.ForegroundBydefinition = 0.75;
  draus_melhinten_1545C14_DARK.EgdeParams.InnerTransparancyThreshold = 0.5;
  draus_melhinten_1545C14_DARK.EgdeParams.Sharpness = 15; //define hard egdes at 2!
  draus_melhinten_1545C14_DARK.EgdeParams.DesaturationDarkerFactor = 0.5f;
  draus_melhinten_1545C14_DARK.EgdeParams.SmallDetailsSize = 1;
  draus_melhinten_1545C14_DARK.EgdeParams.SmallDetailsSizeTolerance = 4;
  draus_melhinten_1545C14_DARK.EgdeParams.SmallDetailsTransparency = 0.8f;
  draus_melhinten_1545C14_DARK.Testbblending = false;
  draus_melhinten_1545C14_DARK.TestBack_R = 0.0f;
  draus_melhinten_1545C14_DARK.TestBack_G = 0.01f;
  draus_melhinten_1545C14_DARK.TestBack_B = 0.2f;

  //**************************************** draus_playg_1406C9 *****************************************

  imgproc::KeyJob draus_playg_1406C9_hairth;
  draus_playg_1406C9_hairth.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_playg_1406C9_denoise";
  draus_playg_1406C9_hairth.InputFileMask = "*.tif";
  draus_playg_1406C9_hairth.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_playg_1406C9_hairth\\";
  draus_playg_1406C9_hairth.ProcSuffix = "_HAIRTH";
  draus_playg_1406C9_hairth.Start = imgproc::KEYJOB_ALL;
  draus_playg_1406C9_hairth.Number = imgproc::KEYJOB_ALL;
  draus_playg_1406C9_hairth.Type = imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_playg_1406C9_hairth.GlobalParams.BackgroundR = image::TTColorConv::ProcFromU8(236);
  draus_playg_1406C9_hairth.GlobalParams.BackgroundG = image::TTColorConv::ProcFromU8(233);
  draus_playg_1406C9_hairth.GlobalParams.BackgroundB = image::TTColorConv::ProcFromU8(224);
  draus_playg_1406C9_hairth.GlobalParams.ForegroundR = image::TTColorConv::ProcFromU8(147);
  draus_playg_1406C9_hairth.GlobalParams.ForegroundG = image::TTColorConv::ProcFromU8(121);
  draus_playg_1406C9_hairth.GlobalParams.ForegroundB = image::TTColorConv::ProcFromU8(104);
  draus_playg_1406C9_hairth.GlobalParams.ForegroundDarkestR = image::TTColorConv::ProcFromU8(113);
  draus_playg_1406C9_hairth.GlobalParams.ForegroundDarkestG = image::TTColorConv::ProcFromU8(92);
  draus_playg_1406C9_hairth.GlobalParams.ForegroundDarkestB = image::TTColorConv::ProcFromU8(75);
  draus_playg_1406C9_hairth.GlobalParams.DarkerAdjustment = 0.8f;
  draus_playg_1406C9_hairth.GlobalParams.BuckleDefenceWidthBackground = 6;
  draus_playg_1406C9_hairth.GlobalParams.BuckleDefenceWidthForeground = 6;
  draus_playg_1406C9_hairth.GlobalParams.DetailRadius = 5.0f;
  draus_playg_1406C9_hairth.GlobalParams.DetailAmount = 0.4f;
  draus_playg_1406C9_hairth.GlobalParams.DetailOffset = -0.1f;
  draus_playg_1406C9_hairth.Testbblending = false;
  draus_playg_1406C9_hairth.TestBack_R = 0.0f;
  draus_playg_1406C9_hairth.TestBack_G = 0.01f;
  draus_playg_1406C9_hairth.TestBack_B = 0.2f;

  imgproc::KeyJob draus_playg_1406C9_hairho = draus_playg_1406C9_hairth;
  draus_playg_1406C9_hairho.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_playg_1406C9_hairho\\";
  draus_playg_1406C9_hairho.ProcSuffix = "_HAIRHO";
  draus_playg_1406C9_hairho.Start = imgproc::KEYJOB_ALL;
  draus_playg_1406C9_hairho.Number = imgproc::KEYJOB_ALL;
  draus_playg_1406C9_hairho.Type = imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_playg_1406C9_hairho.GlobalParams.BackgroundR = image::TTColorConv::ProcFromU8(236);
  draus_playg_1406C9_hairho.GlobalParams.BackgroundG = image::TTColorConv::ProcFromU8(230);
  draus_playg_1406C9_hairho.GlobalParams.BackgroundB = image::TTColorConv::ProcFromU8(219);
  draus_playg_1406C9_hairho.GlobalParams.ForegroundR = image::TTColorConv::ProcFromU8(191);
  draus_playg_1406C9_hairho.GlobalParams.ForegroundG = image::TTColorConv::ProcFromU8(166);
  draus_playg_1406C9_hairho.GlobalParams.ForegroundB = image::TTColorConv::ProcFromU8(135);
  draus_playg_1406C9_hairho.GlobalParams.ForegroundDarkestR = image::TTColorConv::ProcFromU8(132);
  draus_playg_1406C9_hairho.GlobalParams.ForegroundDarkestG = image::TTColorConv::ProcFromU8(108);
  draus_playg_1406C9_hairho.GlobalParams.ForegroundDarkestB = image::TTColorConv::ProcFromU8(91);
  draus_playg_1406C9_hairho.GlobalParams.DarkerAdjustment = 0.65f;
  draus_playg_1406C9_hairho.GlobalParams.BuckleDefenceWidthBackground = 8;
  draus_playg_1406C9_hairho.GlobalParams.BuckleDefenceWidthForeground = 8;
  draus_playg_1406C9_hairho.GlobalParams.DetailRadius = 5.0f;
  draus_playg_1406C9_hairho.GlobalParams.DetailAmount = 0.4f;
  draus_playg_1406C9_hairho.GlobalParams.DetailOffset = -0.1f;
  draus_playg_1406C9_hairho.Testbblending = false;
  draus_playg_1406C9_hairho.TestBack_R = 0.0f;
  draus_playg_1406C9_hairho.TestBack_G = 0.01f;
  draus_playg_1406C9_hairho.TestBack_B = 0.2f;

  imgproc::KeyJob draus_playg_1406C9_EDGE;
  draus_playg_1406C9_EDGE.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_playg_1406C9_denoise";
  draus_playg_1406C9_EDGE.InputFileMask = "*.tif";
  draus_playg_1406C9_EDGE.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_playg_1406C9_edge\\";
  draus_playg_1406C9_EDGE.ProcSuffix = "_EDGEN";
  draus_playg_1406C9_EDGE.Start = imgproc::KEYJOB_ALL;
  draus_playg_1406C9_EDGE.Number = imgproc::KEYJOB_ALL;
  draus_playg_1406C9_EDGE.Type = imgproc::KEYTYPE_EDGE_KEYER; // imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_playg_1406C9_EDGE.EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;
  draus_playg_1406C9_EDGE.EgdeParams.KeyerParams.KeyerType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH;
  draus_playg_1406C9_EDGE.EgdeParams.KeyerParams.GainR = 0.0f;
  draus_playg_1406C9_EDGE.EgdeParams.KeyerParams.GainG = 0.0f;
  draus_playg_1406C9_EDGE.EgdeParams.KeyerParams.GainB = 1.0f;
  draus_playg_1406C9_EDGE.EgdeParams.Threshold = 0.8f; //used only for plausibility
  draus_playg_1406C9_EDGE.EgdeParams.AutoThresholdDivider = 20;
  draus_playg_1406C9_EDGE.EgdeParams.AutoThresholdadjust = -0.008f;// +0.018f;  //0.0f
  draus_playg_1406C9_EDGE.EgdeParams.MedianFilterSize = 1; //2
  draus_playg_1406C9_EDGE.EgdeParams.Rampwidth = 10;
  draus_playg_1406C9_EDGE.EgdeParams.ForegroundBydefinition = 0.75;
  draus_playg_1406C9_EDGE.EgdeParams.InnerTransparancyThreshold = 0.5;
  draus_playg_1406C9_EDGE.EgdeParams.Sharpness = 3; //define hard egdes at 2!
  draus_playg_1406C9_EDGE.EgdeParams.DesaturationDarkerFactor = 0.7f;
  draus_playg_1406C9_EDGE.EgdeParams.SmallDetailsSize = 1;
  draus_playg_1406C9_EDGE.EgdeParams.SmallDetailsSizeTolerance = 3;
  draus_playg_1406C9_EDGE.EgdeParams.SmallDetailsTransparency = 0.6f;
  draus_playg_1406C9_EDGE.Testbblending = false;
  draus_playg_1406C9_EDGE.TestBack_R = 0.0f;
  draus_playg_1406C9_EDGE.TestBack_G = 0.01f;
  draus_playg_1406C9_EDGE.TestBack_B = 0.2f;

  imgproc::KeyJob draus_playg_1406C9_DARK;
  draus_playg_1406C9_DARK.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_playg_1406C9_denoise";
  draus_playg_1406C9_DARK.InputFileMask = "*.tif";
  draus_playg_1406C9_DARK.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_playg_1406C9_edgedark\\";
  draus_playg_1406C9_DARK.ProcSuffix = "_DARK";
  draus_playg_1406C9_DARK.Start = imgproc::KEYJOB_ALL;
  draus_playg_1406C9_DARK.Number = imgproc::KEYJOB_ALL;
  draus_playg_1406C9_DARK.Type = imgproc::KEYTYPE_EDGE_KEYER; // imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_playg_1406C9_DARK.EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;
  draus_playg_1406C9_DARK.EgdeParams.KeyerParams.KeyerType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH;
  draus_playg_1406C9_DARK.EgdeParams.KeyerParams.GainR = -0.9f;
  draus_playg_1406C9_DARK.EgdeParams.KeyerParams.GainG = 0.4f;
  draus_playg_1406C9_DARK.EgdeParams.KeyerParams.GainB = 1.64f;
  draus_playg_1406C9_DARK.EgdeParams.Threshold = 0.8f; //used only for plausibility
  draus_playg_1406C9_DARK.EgdeParams.AutoThresholdDivider = 15;
  draus_playg_1406C9_DARK.EgdeParams.AutoThresholdadjust = -0.2f;// +0.018f;  //0.0f
  draus_playg_1406C9_DARK.EgdeParams.MedianFilterSize = 1; //2
  draus_playg_1406C9_DARK.EgdeParams.Rampwidth = 10;
  draus_playg_1406C9_DARK.EgdeParams.ForegroundBydefinition = 0.75;
  draus_playg_1406C9_DARK.EgdeParams.InnerTransparancyThreshold = 0.5;
  draus_playg_1406C9_DARK.EgdeParams.Sharpness = 15; //define hard egdes at 2!
  draus_playg_1406C9_DARK.EgdeParams.DesaturationDarkerFactor = 0.5f;
  draus_playg_1406C9_DARK.EgdeParams.SmallDetailsSize = 1;
  draus_playg_1406C9_DARK.EgdeParams.SmallDetailsSizeTolerance = 4;
  draus_playg_1406C9_DARK.EgdeParams.SmallDetailsTransparency = 0.8f;
  draus_playg_1406C9_DARK.Testbblending = false;
  draus_playg_1406C9_DARK.TestBack_R = 0.0f;
  draus_playg_1406C9_DARK.TestBack_G = 0.01f;
  draus_playg_1406C9_DARK.TestBack_B = 0.2f;

  imgproc::KeyJob draus_playg_1406C9_GRAS;
  draus_playg_1406C9_GRAS.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_playg_1406C9_denoise";
  draus_playg_1406C9_GRAS.InputFileMask = "*.tif";
  draus_playg_1406C9_GRAS.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_playg_1406C9_gras\\";
  draus_playg_1406C9_GRAS.ProcSuffix = "_GRAS";
  draus_playg_1406C9_GRAS.Start = imgproc::KEYJOB_ALL;
  draus_playg_1406C9_GRAS.Number = imgproc::KEYJOB_ALL;
  draus_playg_1406C9_GRAS.Type = imgproc::KEYTYPE_EDGE_KEYER; // imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_playg_1406C9_GRAS.EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;
  draus_playg_1406C9_GRAS.EgdeParams.KeyerParams.KeyerType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH;
  draus_playg_1406C9_GRAS.EgdeParams.KeyerParams.GainR = -0.9f;
  draus_playg_1406C9_GRAS.EgdeParams.KeyerParams.GainG = 0.4f;
  draus_playg_1406C9_GRAS.EgdeParams.KeyerParams.GainB = 1.64f;
  draus_playg_1406C9_GRAS.EgdeParams.Threshold = 0.8f; //used only for plausibility
  draus_playg_1406C9_GRAS.EgdeParams.AutoThresholdDivider = 15;
  draus_playg_1406C9_GRAS.EgdeParams.AutoThresholdadjust = -0.2f;// +0.018f;  //0.0f
  draus_playg_1406C9_GRAS.EgdeParams.MedianFilterSize = 2; //2
  draus_playg_1406C9_GRAS.EgdeParams.Rampwidth = 10;
  draus_playg_1406C9_GRAS.EgdeParams.ForegroundBydefinition = 0.75;
  draus_playg_1406C9_GRAS.EgdeParams.InnerTransparancyThreshold = 0.5;
  draus_playg_1406C9_GRAS.EgdeParams.Sharpness = 15; //define hard egdes at 2!
  draus_playg_1406C9_GRAS.EgdeParams.DesaturationDarkerFactor = 0.3f;
  draus_playg_1406C9_GRAS.EgdeParams.SmallDetailsSize = 1;
  draus_playg_1406C9_GRAS.EgdeParams.SmallDetailsSizeTolerance = 4;
  draus_playg_1406C9_GRAS.EgdeParams.SmallDetailsTransparency = 0.8f;
  draus_playg_1406C9_GRAS.Testbblending = false;
  draus_playg_1406C9_GRAS.TestBack_R = 0.0f;
  draus_playg_1406C9_GRAS.TestBack_G = 0.01f;
  draus_playg_1406C9_GRAS.TestBack_B = 0.2f;



  //**************************************** draus_fades_1404C8 *****************************************

  imgproc::KeyJob draus_fades_1404C8_hairth;
  draus_fades_1404C8_hairth.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_fades_1404C8_denoise";
  draus_fades_1404C8_hairth.InputFileMask = "*.tif";
  draus_fades_1404C8_hairth.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_fades_1404C8_hairth\\";
  draus_fades_1404C8_hairth.ProcSuffix = "_HAIRTH";
  draus_fades_1404C8_hairth.Start = imgproc::KEYJOB_ALL;
  draus_fades_1404C8_hairth.Number = imgproc::KEYJOB_ALL;
  draus_fades_1404C8_hairth.Type = imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_fades_1404C8_hairth.GlobalParams.BackgroundR = image::TTColorConv::ProcFromU8(236);
  draus_fades_1404C8_hairth.GlobalParams.BackgroundG = image::TTColorConv::ProcFromU8(233);
  draus_fades_1404C8_hairth.GlobalParams.BackgroundB = image::TTColorConv::ProcFromU8(224);
  draus_fades_1404C8_hairth.GlobalParams.ForegroundR = image::TTColorConv::ProcFromU8(147);
  draus_fades_1404C8_hairth.GlobalParams.ForegroundG = image::TTColorConv::ProcFromU8(121);
  draus_fades_1404C8_hairth.GlobalParams.ForegroundB = image::TTColorConv::ProcFromU8(104);
  draus_fades_1404C8_hairth.GlobalParams.ForegroundDarkestR = image::TTColorConv::ProcFromU8(113);
  draus_fades_1404C8_hairth.GlobalParams.ForegroundDarkestG = image::TTColorConv::ProcFromU8(92);
  draus_fades_1404C8_hairth.GlobalParams.ForegroundDarkestB = image::TTColorConv::ProcFromU8(75);
  draus_fades_1404C8_hairth.GlobalParams.DarkerAdjustment = 0.8f;
  draus_fades_1404C8_hairth.GlobalParams.BuckleDefenceWidthBackground = 6;
  draus_fades_1404C8_hairth.GlobalParams.BuckleDefenceWidthForeground = 6;
  draus_fades_1404C8_hairth.GlobalParams.DetailRadius = 5.0f;
  draus_fades_1404C8_hairth.GlobalParams.DetailAmount = 0.4f;
  draus_fades_1404C8_hairth.GlobalParams.DetailOffset = -0.1f;
  draus_fades_1404C8_hairth.Testbblending = false;
  draus_fades_1404C8_hairth.TestBack_R = 0.0f;
  draus_fades_1404C8_hairth.TestBack_G = 0.01f;
  draus_fades_1404C8_hairth.TestBack_B = 0.2f;

  imgproc::KeyJob draus_fades_1404C8_hairho = draus_fades_1404C8_hairth;
  draus_fades_1404C8_hairho.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_fades_1404C8_hairho\\";
  draus_fades_1404C8_hairho.ProcSuffix = "_HAIRHO";
  draus_fades_1404C8_hairho.Start = imgproc::KEYJOB_ALL;
  draus_fades_1404C8_hairho.Number = imgproc::KEYJOB_ALL;
  draus_fades_1404C8_hairho.Type = imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_fades_1404C8_hairho.GlobalParams.BackgroundR = image::TTColorConv::ProcFromU8(236);
  draus_fades_1404C8_hairho.GlobalParams.BackgroundG = image::TTColorConv::ProcFromU8(230);
  draus_fades_1404C8_hairho.GlobalParams.BackgroundB = image::TTColorConv::ProcFromU8(219);
  draus_fades_1404C8_hairho.GlobalParams.ForegroundR = image::TTColorConv::ProcFromU8(191);
  draus_fades_1404C8_hairho.GlobalParams.ForegroundG = image::TTColorConv::ProcFromU8(166);
  draus_fades_1404C8_hairho.GlobalParams.ForegroundB = image::TTColorConv::ProcFromU8(135);
  draus_fades_1404C8_hairho.GlobalParams.ForegroundDarkestR = image::TTColorConv::ProcFromU8(132);
  draus_fades_1404C8_hairho.GlobalParams.ForegroundDarkestG = image::TTColorConv::ProcFromU8(108);
  draus_fades_1404C8_hairho.GlobalParams.ForegroundDarkestB = image::TTColorConv::ProcFromU8(91);
  draus_fades_1404C8_hairho.GlobalParams.DarkerAdjustment = 0.65f;
  draus_fades_1404C8_hairho.GlobalParams.BuckleDefenceWidthBackground = 8;
  draus_fades_1404C8_hairho.GlobalParams.BuckleDefenceWidthForeground = 8;
  draus_fades_1404C8_hairho.GlobalParams.DetailRadius = 5.0f;
  draus_fades_1404C8_hairho.GlobalParams.DetailAmount = 0.4f;
  draus_fades_1404C8_hairho.GlobalParams.DetailOffset = -0.1f;
  draus_fades_1404C8_hairho.Testbblending = false;
  draus_fades_1404C8_hairho.TestBack_R = 0.0f;
  draus_fades_1404C8_hairho.TestBack_G = 0.01f;
  draus_fades_1404C8_hairho.TestBack_B = 0.2f;

  imgproc::KeyJob draus_fades_1404C8_EDGE;
  draus_fades_1404C8_EDGE.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_fades_1404C8_denoise";
  draus_fades_1404C8_EDGE.InputFileMask = "*.tif";
  draus_fades_1404C8_EDGE.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_fades_1404C8_edge\\";
  draus_fades_1404C8_EDGE.ProcSuffix = "_EDGEN";
  draus_fades_1404C8_EDGE.Start = imgproc::KEYJOB_ALL;
  draus_fades_1404C8_EDGE.Number = imgproc::KEYJOB_ALL;
  draus_fades_1404C8_EDGE.Type = imgproc::KEYTYPE_EDGE_KEYER; // imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_fades_1404C8_EDGE.EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;
  draus_fades_1404C8_EDGE.EgdeParams.KeyerParams.KeyerType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH;
  draus_fades_1404C8_EDGE.EgdeParams.KeyerParams.GainR = 0.0f;
  draus_fades_1404C8_EDGE.EgdeParams.KeyerParams.GainG = 0.0f;
  draus_fades_1404C8_EDGE.EgdeParams.KeyerParams.GainB = 1.0f;
  draus_fades_1404C8_EDGE.EgdeParams.Threshold = 0.8f; //used only for plausibility
  draus_fades_1404C8_EDGE.EgdeParams.AutoThresholdDivider = 20;
  draus_fades_1404C8_EDGE.EgdeParams.AutoThresholdadjust = -0.008f;// +0.018f;  //0.0f
  draus_fades_1404C8_EDGE.EgdeParams.MedianFilterSize = 1; //2
  draus_fades_1404C8_EDGE.EgdeParams.Rampwidth = 10;
  draus_fades_1404C8_EDGE.EgdeParams.ForegroundBydefinition = 0.75;
  draus_fades_1404C8_EDGE.EgdeParams.InnerTransparancyThreshold = 0.5;
  draus_fades_1404C8_EDGE.EgdeParams.Sharpness = 3; //define hard egdes at 2!
  draus_fades_1404C8_EDGE.EgdeParams.DesaturationDarkerFactor = 0.7f;
  draus_fades_1404C8_EDGE.EgdeParams.SmallDetailsSize = 1;
  draus_fades_1404C8_EDGE.EgdeParams.SmallDetailsSizeTolerance = 3;
  draus_fades_1404C8_EDGE.EgdeParams.SmallDetailsTransparency = 0.6f;
  draus_fades_1404C8_EDGE.Testbblending = false;
  draus_fades_1404C8_EDGE.TestBack_R = 0.0f;
  draus_fades_1404C8_EDGE.TestBack_G = 0.01f;
  draus_fades_1404C8_EDGE.TestBack_B = 0.2f;

  imgproc::KeyJob draus_fades_1404C8_DARK;
  draus_fades_1404C8_DARK.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_fades_1404C8_denoise";
  draus_fades_1404C8_DARK.InputFileMask = "*.tif";
  draus_fades_1404C8_DARK.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_fades_1404C8_edgedark\\";
  draus_fades_1404C8_DARK.ProcSuffix = "_DARK";
  draus_fades_1404C8_DARK.Start = imgproc::KEYJOB_ALL;
  draus_fades_1404C8_DARK.Number = imgproc::KEYJOB_ALL;
  draus_fades_1404C8_DARK.Type = imgproc::KEYTYPE_EDGE_KEYER; // imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_fades_1404C8_DARK.EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;
  draus_fades_1404C8_DARK.EgdeParams.KeyerParams.KeyerType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH;
  draus_fades_1404C8_DARK.EgdeParams.KeyerParams.GainR = -0.9f;
  draus_fades_1404C8_DARK.EgdeParams.KeyerParams.GainG = 0.4f;
  draus_fades_1404C8_DARK.EgdeParams.KeyerParams.GainB = 1.64f;
  draus_fades_1404C8_DARK.EgdeParams.Threshold = 0.8f; //used only for plausibility
  draus_fades_1404C8_DARK.EgdeParams.AutoThresholdDivider = 15;
  draus_fades_1404C8_DARK.EgdeParams.AutoThresholdadjust = -0.2f;// +0.018f;  //0.0f
  draus_fades_1404C8_DARK.EgdeParams.MedianFilterSize = 1; //2
  draus_fades_1404C8_DARK.EgdeParams.Rampwidth = 10;
  draus_fades_1404C8_DARK.EgdeParams.ForegroundBydefinition = 0.75;
  draus_fades_1404C8_DARK.EgdeParams.InnerTransparancyThreshold = 0.5;
  draus_fades_1404C8_DARK.EgdeParams.Sharpness = 15; //define hard egdes at 2!
  draus_fades_1404C8_DARK.EgdeParams.DesaturationDarkerFactor = 0.5f;
  draus_fades_1404C8_DARK.EgdeParams.SmallDetailsSize = 1;
  draus_fades_1404C8_DARK.EgdeParams.SmallDetailsSizeTolerance = 4;
  draus_fades_1404C8_DARK.EgdeParams.SmallDetailsTransparency = 0.8f;
  draus_fades_1404C8_DARK.Testbblending = false;
  draus_fades_1404C8_DARK.TestBack_R = 0.0f;
  draus_fades_1404C8_DARK.TestBack_G = 0.01f;
  draus_fades_1404C8_DARK.TestBack_B = 0.2f;

  imgproc::KeyJob draus_fades_1404C8_GRAS;
  draus_fades_1404C8_GRAS.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_fades_1404C8_denoise";
  draus_fades_1404C8_GRAS.InputFileMask = "*.tif";
  draus_fades_1404C8_GRAS.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_fades_1404C8_gras\\";
  draus_fades_1404C8_GRAS.ProcSuffix = "_GRAS";
  draus_fades_1404C8_GRAS.Start = imgproc::KEYJOB_ALL;
  draus_fades_1404C8_GRAS.Number = imgproc::KEYJOB_ALL;
  draus_fades_1404C8_GRAS.Type = imgproc::KEYTYPE_EDGE_KEYER; // imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_fades_1404C8_GRAS.EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;
  draus_fades_1404C8_GRAS.EgdeParams.KeyerParams.KeyerType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH;
  draus_fades_1404C8_GRAS.EgdeParams.KeyerParams.GainR = -0.9f;
  draus_fades_1404C8_GRAS.EgdeParams.KeyerParams.GainG = 0.4f;
  draus_fades_1404C8_GRAS.EgdeParams.KeyerParams.GainB = 1.64f;
  draus_fades_1404C8_GRAS.EgdeParams.Threshold = 0.8f; //used only for plausibility
  draus_fades_1404C8_GRAS.EgdeParams.AutoThresholdDivider = 15;
  draus_fades_1404C8_GRAS.EgdeParams.AutoThresholdadjust = -0.2f;// +0.018f;  //0.0f
  draus_fades_1404C8_GRAS.EgdeParams.MedianFilterSize = 2; //2
  draus_fades_1404C8_GRAS.EgdeParams.Rampwidth = 10;
  draus_fades_1404C8_GRAS.EgdeParams.ForegroundBydefinition = 0.75;
  draus_fades_1404C8_GRAS.EgdeParams.InnerTransparancyThreshold = 0.5;
  draus_fades_1404C8_GRAS.EgdeParams.Sharpness = 15; //define hard egdes at 2!
  draus_fades_1404C8_GRAS.EgdeParams.DesaturationDarkerFactor = 0.3f;
  draus_fades_1404C8_GRAS.EgdeParams.SmallDetailsSize = 1;
  draus_fades_1404C8_GRAS.EgdeParams.SmallDetailsSizeTolerance = 4;
  draus_fades_1404C8_GRAS.EgdeParams.SmallDetailsTransparency = 0.8f;
  draus_fades_1404C8_GRAS.Testbblending = false;
  draus_fades_1404C8_GRAS.TestBack_R = 0.0f;
  draus_fades_1404C8_GRAS.TestBack_G = 0.01f;
  draus_fades_1404C8_GRAS.TestBack_B = 0.2f;


  //*********************************** draus_enjoy_1430C1*******************************************************
  imgproc::KeyJob draus_enjoy_1430C1_EDGE;
  draus_enjoy_1430C1_EDGE.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_enjoy_1430C1_denoise";
  draus_enjoy_1430C1_EDGE.InputFileMask = "*.tif";
  draus_enjoy_1430C1_EDGE.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_enjoy_1430C1_edge\\";
  draus_enjoy_1430C1_EDGE.ProcSuffix = "_EDGE";
  draus_enjoy_1430C1_EDGE.Start = imgproc::KEYJOB_ALL;
  draus_enjoy_1430C1_EDGE.Number = imgproc::KEYJOB_ALL;
  draus_enjoy_1430C1_EDGE.Type = imgproc::KEYTYPE_EDGE_KEYER; // imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_enjoy_1430C1_EDGE.EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;
  draus_enjoy_1430C1_EDGE.EgdeParams.KeyerParams.KeyerType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH;
  draus_enjoy_1430C1_EDGE.EgdeParams.KeyerParams.GainR = 0.0f;
  draus_enjoy_1430C1_EDGE.EgdeParams.KeyerParams.GainG = 0.0f;
  draus_enjoy_1430C1_EDGE.EgdeParams.KeyerParams.GainB = 1.0f;
  draus_enjoy_1430C1_EDGE.EgdeParams.Threshold = 0.8f; //used only for plausibility
  draus_enjoy_1430C1_EDGE.EgdeParams.AutoThresholdDivider = 15;
  draus_enjoy_1430C1_EDGE.EgdeParams.AutoThresholdadjust = 0.0f;// +0.018f;  //0.0f
  draus_enjoy_1430C1_EDGE.EgdeParams.MedianFilterSize = 1; //2
  draus_enjoy_1430C1_EDGE.EgdeParams.Rampwidth = 10;
  draus_enjoy_1430C1_EDGE.EgdeParams.ForegroundBydefinition = 0.75;
  draus_enjoy_1430C1_EDGE.EgdeParams.InnerTransparancyThreshold = 0.5;
  draus_enjoy_1430C1_EDGE.EgdeParams.Sharpness = 3; //define hard egdes at 2!
  draus_enjoy_1430C1_EDGE.EgdeParams.DesaturationDarkerFactor = 0.5f;
  draus_enjoy_1430C1_EDGE.EgdeParams.SmallDetailsSize = 1;
  draus_enjoy_1430C1_EDGE.EgdeParams.SmallDetailsSizeTolerance = 3;
  draus_enjoy_1430C1_EDGE.EgdeParams.SmallDetailsTransparency = 0.1f;
  draus_enjoy_1430C1_EDGE.Testbblending = false;
  draus_enjoy_1430C1_EDGE.TestBack_R = 0.0f;
  draus_enjoy_1430C1_EDGE.TestBack_G = 0.01f;
  draus_enjoy_1430C1_EDGE.TestBack_B = 0.2f;

  imgproc::KeyJob draus_enjoy_1430C1_EDGEDARK = draus_enjoy_1430C1_EDGE;
  draus_enjoy_1430C1_EDGEDARK.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_enjoy_1430C1_edgedark\\";
  draus_enjoy_1430C1_EDGEDARK.ProcSuffix = "_EDGEDARK";
  draus_enjoy_1430C1_EDGEDARK.EgdeParams.Sharpness = 15;
  draus_enjoy_1430C1_EDGEDARK.EgdeParams.DesaturationDarkerFactor = 1.0f;
  draus_enjoy_1430C1_EDGEDARK.EgdeParams.AutoThresholdDivider = 20;
  draus_enjoy_1430C1_EDGEDARK.EgdeParams.AutoThresholdadjust = -0.05f;
  draus_enjoy_1430C1_EDGEDARK.EgdeParams.SmallDetailsSize = 1;
  draus_enjoy_1430C1_EDGEDARK.EgdeParams.SmallDetailsSizeTolerance = 4;
  draus_enjoy_1430C1_EDGEDARK.EgdeParams.SmallDetailsTransparency = 0.8f;
  draus_enjoy_1430C1_EDGEDARK.EgdeParams.MedianFilterSize = 1; 

  imgproc::KeyJob draus_enjoy_1430C1_hairth;
  draus_enjoy_1430C1_hairth.InputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_enjoy_1430C1_denoise";
  draus_enjoy_1430C1_hairth.InputFileMask = "*.tif";
  draus_enjoy_1430C1_hairth.OutputDirectory = "F:\\ASGAIA_VIDEO\\draussen\\dpx\\draus_enjoy_1430C1_hair\\";
  draus_enjoy_1430C1_hairth.ProcSuffix = "_HAIRTH";
  draus_enjoy_1430C1_hairth.Start = imgproc::KEYJOB_ALL;
  draus_enjoy_1430C1_hairth.Number = imgproc::KEYJOB_ALL;
  draus_enjoy_1430C1_hairth.Type = imgproc::KEYTYPE_GLOBAL_KEYER;
  draus_enjoy_1430C1_hairth.GlobalParams.BackgroundR = image::TTColorConv::ProcFromU8(254);
  draus_enjoy_1430C1_hairth.GlobalParams.BackgroundG = image::TTColorConv::ProcFromU8(247);
  draus_enjoy_1430C1_hairth.GlobalParams.BackgroundB = image::TTColorConv::ProcFromU8(234);
  draus_enjoy_1430C1_hairth.GlobalParams.ForegroundR = image::TTColorConv::ProcFromU8(130);
  draus_enjoy_1430C1_hairth.GlobalParams.ForegroundG = image::TTColorConv::ProcFromU8(110);
  draus_enjoy_1430C1_hairth.GlobalParams.ForegroundB = image::TTColorConv::ProcFromU8(91);
  draus_enjoy_1430C1_hairth.GlobalParams.ForegroundDarkestR = image::TTColorConv::ProcFromU8(108);
  draus_enjoy_1430C1_hairth.GlobalParams.ForegroundDarkestG = image::TTColorConv::ProcFromU8(90);
  draus_enjoy_1430C1_hairth.GlobalParams.ForegroundDarkestB = image::TTColorConv::ProcFromU8(78);
  draus_enjoy_1430C1_hairth.GlobalParams.DarkerAdjustment = 0.55f;
  draus_enjoy_1430C1_hairth.GlobalParams.BuckleDefenceWidthBackground = 6;
  draus_enjoy_1430C1_hairth.GlobalParams.BuckleDefenceWidthForeground = 6;
  draus_enjoy_1430C1_hairth.GlobalParams.DetailRadius = 5.0f;
  draus_enjoy_1430C1_hairth.GlobalParams.DetailAmount = 0.6f;
  draus_enjoy_1430C1_hairth.GlobalParams.DetailOffset = -0.2f;
  draus_enjoy_1430C1_hairth.Testbblending = false;
  draus_enjoy_1430C1_hairth.TestBack_R = 0.0f;
  draus_enjoy_1430C1_hairth.TestBack_G = 0.01f;
  draus_enjoy_1430C1_hairth.TestBack_B = 0.2f;


  imgproc::KeyJob IMG_0780_EDGE;
  IMG_0780_EDGE.InputDirectory = "P:\\fotos\\ASGAIA\\video2014";
  IMG_0780_EDGE.InputFileMask = "IMG_0780_original.tif";
  IMG_0780_EDGE.OutputDirectory = "P:\\fotos\\ASGAIA\\video2014\\";
  IMG_0780_EDGE.ProcSuffix = "_EDGE";
  IMG_0780_EDGE.Start = 1;
  IMG_0780_EDGE.Number = 1;
  IMG_0780_EDGE.Type = imgproc::KEYTYPE_EDGE_KEYER; // imgproc::KEYTYPE_GLOBAL_KEYER;
  IMG_0780_EDGE.EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;
  IMG_0780_EDGE.EgdeParams.KeyerParams.KeyerType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH;
  IMG_0780_EDGE.EgdeParams.KeyerParams.GainR = 0.0f;
  IMG_0780_EDGE.EgdeParams.KeyerParams.GainG = 0.0f;
  IMG_0780_EDGE.EgdeParams.KeyerParams.GainB = 1.0f;
  IMG_0780_EDGE.EgdeParams.Threshold = 0.8f; //used only for plausibility
  IMG_0780_EDGE.EgdeParams.AutoThresholdDivider = 20;
  IMG_0780_EDGE.EgdeParams.AutoThresholdadjust = 0.0f;// +0.018f;  //0.0f
  IMG_0780_EDGE.EgdeParams.MedianFilterSize = 1; //2
  IMG_0780_EDGE.EgdeParams.Rampwidth = 13;
  IMG_0780_EDGE.EgdeParams.ForegroundBydefinition = 0.75;
  IMG_0780_EDGE.EgdeParams.InnerTransparancyThreshold = 0.5;
  IMG_0780_EDGE.EgdeParams.Sharpness = 2; //define hard egdes at 2!
  IMG_0780_EDGE.EgdeParams.DesaturationDarkerFactor = 0.0f;
  IMG_0780_EDGE.EgdeParams.SmallDetailsSize = 1;
  IMG_0780_EDGE.EgdeParams.SmallDetailsSizeTolerance = 3;
  IMG_0780_EDGE.EgdeParams.SmallDetailsTransparency = 0.1f;
  IMG_0780_EDGE.Testbblending = false;
  IMG_0780_EDGE.TestBack_R = 0.0f;
  IMG_0780_EDGE.TestBack_G = 0.01f;
  IMG_0780_EDGE.TestBack_B = 0.2f;


  imgproc::KeyJob IMG_0780_EDGEGRAS;
  IMG_0780_EDGEGRAS.InputDirectory = "P:\\fotos\\ASGAIA\\video2014";
  IMG_0780_EDGEGRAS.InputFileMask = "IMG_0780_original.tif";
  IMG_0780_EDGEGRAS.OutputDirectory = "P:\\fotos\\ASGAIA\\video2014\\";
  IMG_0780_EDGEGRAS.ProcSuffix = "_EDGEGRAS";
  IMG_0780_EDGEGRAS.Start = 1;
  IMG_0780_EDGEGRAS.Number = 1;
  IMG_0780_EDGEGRAS.Type = imgproc::KEYTYPE_EDGE_KEYER; // imgproc::KEYTYPE_GLOBAL_KEYER;
  IMG_0780_EDGEGRAS.EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;
  IMG_0780_EDGEGRAS.EgdeParams.KeyerParams.KeyerType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH;
  IMG_0780_EDGEGRAS.EgdeParams.KeyerParams.GainR = 0.0f;
  IMG_0780_EDGEGRAS.EgdeParams.KeyerParams.GainG = 0.0f;
  IMG_0780_EDGEGRAS.EgdeParams.KeyerParams.GainB = 1.0f;
  IMG_0780_EDGEGRAS.EgdeParams.Threshold = 0.8f; //used only for plausibility
  IMG_0780_EDGEGRAS.EgdeParams.AutoThresholdDivider = 20;
  IMG_0780_EDGEGRAS.EgdeParams.AutoThresholdadjust = 0.0f;// +0.018f;  //0.0f
  IMG_0780_EDGEGRAS.EgdeParams.MedianFilterSize = 1; //2
  IMG_0780_EDGEGRAS.EgdeParams.Rampwidth = 13;
  IMG_0780_EDGEGRAS.EgdeParams.ForegroundBydefinition = 0.75;
  IMG_0780_EDGEGRAS.EgdeParams.InnerTransparancyThreshold = 0.5;
  IMG_0780_EDGEGRAS.EgdeParams.Sharpness = 12; //define hard egdes at 2!
  IMG_0780_EDGEGRAS.EgdeParams.DesaturationDarkerFactor = 1.0f;
  IMG_0780_EDGEGRAS.EgdeParams.SmallDetailsSize = 1;
  IMG_0780_EDGEGRAS.EgdeParams.SmallDetailsSizeTolerance = 3;
  IMG_0780_EDGEGRAS.EgdeParams.SmallDetailsTransparency = 0.8f;
  IMG_0780_EDGEGRAS.Testbblending = false;
  IMG_0780_EDGEGRAS.TestBack_R = 0.0f;
  IMG_0780_EDGEGRAS.TestBack_G = 0.01f;
  IMG_0780_EDGEGRAS.TestBack_B = 0.2f;

  imgproc::KeyJob IMG_0780_hairth;
  IMG_0780_hairth.InputDirectory = "P:\\fotos\\ASGAIA\\video2014";
  IMG_0780_hairth.InputFileMask = "IMG_0780_original.tif";
  IMG_0780_hairth.OutputDirectory = "P:\\fotos\\ASGAIA\\video2014\\";
  IMG_0780_hairth.ProcSuffix = "_HAIRTH";
  IMG_0780_hairth.Start = 1;
  IMG_0780_hairth.Number = 1;
  IMG_0780_hairth.Type = imgproc::KEYTYPE_GLOBAL_KEYER;
  IMG_0780_hairth.GlobalParams.BackgroundR = image::TTColorConv::ProcFromU8(191);
  IMG_0780_hairth.GlobalParams.BackgroundG = image::TTColorConv::ProcFromU8(200);
  IMG_0780_hairth.GlobalParams.BackgroundB = image::TTColorConv::ProcFromU8(217);
  IMG_0780_hairth.GlobalParams.ForegroundR = image::TTColorConv::ProcFromU8(140);
  IMG_0780_hairth.GlobalParams.ForegroundG = image::TTColorConv::ProcFromU8(106);
  IMG_0780_hairth.GlobalParams.ForegroundB = image::TTColorConv::ProcFromU8(85);
  IMG_0780_hairth.GlobalParams.ForegroundDarkestR = image::TTColorConv::ProcFromU8(86);
  IMG_0780_hairth.GlobalParams.ForegroundDarkestG = image::TTColorConv::ProcFromU8(68);
  IMG_0780_hairth.GlobalParams.ForegroundDarkestB = image::TTColorConv::ProcFromU8(55);
  IMG_0780_hairth.GlobalParams.DarkerAdjustment = 0.0f;
  IMG_0780_hairth.GlobalParams.BuckleDefenceWidthBackground = 6;
  IMG_0780_hairth.GlobalParams.BuckleDefenceWidthForeground = 6;
  IMG_0780_hairth.GlobalParams.DetailRadius = 5.0f;
  IMG_0780_hairth.GlobalParams.DetailAmount = 0.3f;
  IMG_0780_hairth.GlobalParams.DetailOffset = -0.2f;
  IMG_0780_hairth.Testbblending = false;
  IMG_0780_hairth.TestBack_R = 0.0f;
  IMG_0780_hairth.TestBack_G = 0.01f;
  IMG_0780_hairth.TestBack_B = 0.2f;


  imgproc::KeyJob Dyringe_bild1;
  Dyringe_bild1.InputDirectory = "P:\\fotos\\Dyringe\\key";
  Dyringe_bild1.InputFileMask = "cover_731_hinten_bild.tif";
  Dyringe_bild1.OutputDirectory = "P:\\fotos\\Dyringe\\key";
  Dyringe_bild1.ProcSuffix = "_EDGE";
  Dyringe_bild1.Start = 1;
  Dyringe_bild1.Number = 1;
  Dyringe_bild1.Type = imgproc::KEYTYPE_EDGE_KEYER;
  Dyringe_bild1.EdgeResult = imgproc::KEYRESULT_KEYED_IMAGE;
  Dyringe_bild1.EgdeParams.KeyerParams.KeyerType = imgproc::EK_ENUM_KEYTYPE_LUMHIGH;
  Dyringe_bild1.EgdeParams.KeyerParams.GainR = 0.0f;
  Dyringe_bild1.EgdeParams.KeyerParams.GainG = 0.0f;
  Dyringe_bild1.EgdeParams.KeyerParams.GainB = 1.0f;
  Dyringe_bild1.EgdeParams.Threshold = 0.8f; //used only for plausibility
  Dyringe_bild1.EgdeParams.AutoThresholdDivider = 20;
  Dyringe_bild1.EgdeParams.AutoThresholdadjust = 0.0f;// +0.018f;  //0.0f
  Dyringe_bild1.EgdeParams.MedianFilterSize = 1; //2
  Dyringe_bild1.EgdeParams.Rampwidth = 13;
  Dyringe_bild1.EgdeParams.ForegroundBydefinition = 0.75;
  Dyringe_bild1.EgdeParams.InnerTransparancyThreshold = 0.5;
  Dyringe_bild1.EgdeParams.Sharpness = 12; //define hard egdes at 2!
  Dyringe_bild1.EgdeParams.DesaturationDarkerFactor = 1.0f;
  Dyringe_bild1.EgdeParams.SmallDetailsSize = 1;
  Dyringe_bild1.EgdeParams.SmallDetailsSizeTolerance = 3;
  Dyringe_bild1.EgdeParams.SmallDetailsTransparency = 0.8f;

  Dyringe_bild1.Testbblending = false;
  Dyringe_bild1.TestBack_R = 0.0f;
  Dyringe_bild1.TestBack_G = 0.01f;
  Dyringe_bild1.TestBack_B = 0.2f;

  imgproc::KeyJob Dyringe_bild1_hair;
  Dyringe_bild1_hair.InputDirectory = "P:\\fotos\\Dyringe\\key";
  Dyringe_bild1_hair.InputFileMask = "cover_731_hinten_bild.tif";
  Dyringe_bild1_hair.OutputDirectory = "P:\\fotos\\Dyringe\\key";
  Dyringe_bild1_hair.ProcSuffix = "_HAIRTH";
  Dyringe_bild1_hair.Start = 1;
  Dyringe_bild1_hair.Number = 1;
  Dyringe_bild1_hair.Type = imgproc::KEYTYPE_GLOBAL_KEYER;
  Dyringe_bild1_hair.GlobalParams.BackgroundR = image::TTColorConv::ProcFromU8(200);
  Dyringe_bild1_hair.GlobalParams.BackgroundG = image::TTColorConv::ProcFromU8(224);
  Dyringe_bild1_hair.GlobalParams.BackgroundB = image::TTColorConv::ProcFromU8(254);
  Dyringe_bild1_hair.GlobalParams.ForegroundR = image::TTColorConv::ProcFromU8(30);
  Dyringe_bild1_hair.GlobalParams.ForegroundG = image::TTColorConv::ProcFromU8(30);
  Dyringe_bild1_hair.GlobalParams.ForegroundB = image::TTColorConv::ProcFromU8(30);
  Dyringe_bild1_hair.GlobalParams.ForegroundDarkestR = image::TTColorConv::ProcFromU8(20);
  Dyringe_bild1_hair.GlobalParams.ForegroundDarkestG = image::TTColorConv::ProcFromU8(20);
  Dyringe_bild1_hair.GlobalParams.ForegroundDarkestB = image::TTColorConv::ProcFromU8(20);
  Dyringe_bild1_hair.GlobalParams.DarkerAdjustment = 0.0f;
  Dyringe_bild1_hair.GlobalParams.BuckleDefenceWidthBackground = 6;
  Dyringe_bild1_hair.GlobalParams.BuckleDefenceWidthForeground = 6;
  Dyringe_bild1_hair.GlobalParams.DetailRadius = 5.0f;
  Dyringe_bild1_hair.GlobalParams.DetailAmount = 0.3f;
  Dyringe_bild1_hair.GlobalParams.DetailOffset = -0.2f;
  Dyringe_bild1_hair.Testbblending = false;
  Dyringe_bild1_hair.TestBack_R = 0.0f;
  Dyringe_bild1_hair.TestBack_G = 0.01f;
  Dyringe_bild1_hair.TestBack_B = 0.2f;

  //std::vector<imgproc::KeyJob> jobs = { draus_thieleanf_1357C7_EDGE };
  //std::vector<imgproc::KeyJob> jobs = { draus_thieleanf_1357C7_Global};
  // std::vector<imgproc::KeyJob> jobs = { draus_mel2d_1534C2_HairThiele, draus_mel2d_1534C2_HairHorn, draus_mel2d_1534C2_HairHorn2 };
  //std::vector<imgproc::KeyJob> jobs = { draus_mel2d_1534C2_Edge, draus_mel2d_1534C2_EdgeDark, draus_mel2d_1534C2_EdgeLong };


  //std::vector<imgproc::KeyJob> jobs = { draus_melanf_1510C5_EDGE, draus_melanf_1510C5_EDGE2, draus_melanf_1510C5_EDGEDARK, 
   //                                     draus_melanf_1510C5_hairth, draus_melanf_1510C5_hairho, draus_melanf_1510C5_hairra };

  //std::vector<imgproc::KeyJob> jobs = { draus_playg_1406C9_hairth, draus_playg_1406C9_hairho, draus_playg_1406C9_EDGE, draus_playg_1406C9_DARK }; //draus_playg_1406C9_hairth, draus_playg_1406C9_hairho, draus_playg_1406C9_EDGE

  //std::vector<imgproc::KeyJob> jobs = { draus_fades_1404C8_hairth, draus_fades_1404C8_hairho, draus_fades_1404C8_EDGE, draus_fades_1404C8_DARK, draus_fades_1404C8_GRAS };

  //std::vector<imgproc::KeyJob> jobs = { draus_enjoy_1430C1_hairth }; //, draus_enjoy_1430C1_hairth, draus_enjoy_1430C1_EDGE, draus_enjoy_1430C1_EDGEDARK

  //std::vector<imgproc::KeyJob> jobs = { draus_vorbreak_1355C6_EDGE3 };

  //std::vector<imgproc::KeyJob> jobs = { IMG_0780_hairth };

  //std::vector<imgproc::KeyJob> jobs = { Dyringe_bild1 };

  std::vector<imgproc::KeyJob> jobs = { Dyringe_bild1_hair };

  imgproc::KeyBatchProcessor batch;
  batch.SetKeyJobs(jobs);

  try{                

    batch.Run(true);
  }
  catch (const imgproc::KeyJobException& kex){
    std::cout << kex.GetMessage() << std::endl;
  }


  std::cout << "Ready!" << std::endl;
  char c;
  std::cin >> c;
  return EXIT_SUCCESS;

}
