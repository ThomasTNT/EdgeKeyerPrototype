#ifndef IMGPROC_EDGEKEYERCONSTANTS_H
#define IMGPROC_EDGEKEYERCONSTANTS_H

namespace imgproc{

//*****************************************************************
//*              constants for EdgeKeyer and Subclasse            *
//*****************************************************************

const float INVALID_FLOAT = -std::numeric_limits<float>::infinity();

//enums
enum EdgeKeyerType {EK_ENUM_KEYTYPE_LUMHIGH, EK_ENUM_KEYTYPE_LUMLOW, EK_ENUM_KEYTYPE_CHROMA_HUE}; 

//parameter constants
const unsigned int EK_PARAM_RAMPLENGTH_MAX = 20;
const unsigned int EK_PARAM_RAMPLENGTH_DEFAULT = 10;

//process pixel constants

//distances
const unsigned char EK_PIXEL_FG_BACKGROUND = 0;       //must be 0 for algorithm, dont change the constant
const unsigned char EK_PIXEL_BK_FOREGROUND = 0;       //must be 0 for algorithm, dont change the constant
const unsigned char EK_PIXEL_NOT_PROCESSED = 0x7f;    //must be higher than RADIUS for algorithm, will be replaced by radius
const unsigned char EK_PIXEL_BK_BACKGROUND = EK_PIXEL_NOT_PROCESSED; //"real background" 

//pixeltype (bit pattern)
const unsigned char EK_PIXELTYPE_UNIQUE     = 0x01; //unique means ares that will not be processed. 100% background or 100% foreground
const unsigned char EK_PIXELTYPE_BORDER     = 0x02; //is on border or is border
const unsigned char EK_PIXELTYPE_MAXEND     = 0x04; //inner end of ramp (max width)
const unsigned char EK_PIXELTYPE_HEM        = 0x08; //hem
const unsigned char EK_PIXELTYPE_FOREGROUND = 0x10; //1 == foreground, 0 == background, NOTE: distance == 0 is background
const unsigned char EK_PIXELTYPE_LONGERRAMP = 0x20; //longer ramp (2* rampwidth >= d > rampwidth) for hair detected etc.  
const unsigned char EK_PIXELTYPE_PROCESSED  = 0x40; //1 == processed, 0 == not processed
const unsigned char EK_PIXELTYPE_ALGOPROC   = 0x80; //1 == active in algorithm, 0 == delete in algorithm


//directions 
const unsigned int EK_PIXEL_NO_BORDERDIRECTION = 0xffffffff;


} //end of namespace imgproc

#endif
