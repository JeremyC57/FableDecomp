// std::__uninitialized_copy over CLevelLoader::CObject::CLevelFiles -- STLport 4.6: copy-construct each 28-byte record (level id and three counted file pointers), return the end
// Leaf: ??$__uninitialized_copy@PBVCLevelFiles@CObject@CLevelLoader@@PAV123@@std@@YIPAVCLevelFiles@CObject@CLevelLoader@@PBV123@0PAV123@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006C2AA0, 99 bytes, `ret 8`, no callees.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELLOADER
#define FABLE_RETAIL_CLEVELFILES_IMPLICIT
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CLevelLoader.h"
typedef CLevelLoader::CObject::CLevelFiles TFiles;
template TFiles* __fastcall std::__uninitialized_copy<const TFiles*, TFiles*>(const TFiles*, const TFiles*, TFiles*, const std::__false_type&);
