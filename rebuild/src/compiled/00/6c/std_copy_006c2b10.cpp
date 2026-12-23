// std::__copy over CLevelLoader::CObject::CLevelFiles -- STLport 4.6 _algobase.h: assign the range forwards, 28-byte elements
// Leaf: ??$__copy@PBVCLevelFiles@CObject@CLevelLoader@@PAV123@H@std@@YIPAVCLevelFiles@CObject@CLevelLoader@@PBV123@0PAV123@ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006C2B10. Callee: CLevelFiles::operator= 0x006C2940.
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELLOADER
#define FABLE_RETAIL_CLEVELFILES_IMPLICIT
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CLevelLoader.h"
typedef CLevelLoader::CObject::CLevelFiles TFiles;
template TFiles* __fastcall std::__copy<const TFiles*, TFiles*, int>(const TFiles*, const TFiles*, TFiles*, const std::random_access_iterator_tag&, int*);
