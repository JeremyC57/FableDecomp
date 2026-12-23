// std::_Destroy(CLevelFiles* first, CLevelFiles* last) -- run ~CLevelFiles over [first, last)
// Leaf: ??$_Destroy@PAVCLevelFiles@CObject@CLevelLoader@@@std@@YIXPAVCLevelFiles@CObject@CLevelLoader@@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00518B80, 33 bytes. Callee: CLevelLoader::CObject::CLevelFiles::~CLevelFiles 0x0050F980.
#define FABLE_RETAIL_STLP_DESTROY_RANGE_NOINLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELLOADER
#define FABLE_RETAIL_CLEVELFILES_IMPLICIT
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CLevelLoader.h"
template void __fastcall std::_Destroy<CLevelLoader::CObject::CLevelFiles*>(CLevelLoader::CObject::CLevelFiles*, CLevelLoader::CObject::CLevelFiles*);
