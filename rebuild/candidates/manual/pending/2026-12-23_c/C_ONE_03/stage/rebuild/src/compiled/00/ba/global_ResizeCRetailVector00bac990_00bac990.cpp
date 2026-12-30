// std::vector<CEngineInternalPrimitiveRepeatedZSprite*>::resize(unsigned int, CEngineInternalPrimitiveRepeatedZSprite* const&) -- 4-byte elements: shrinking copies the empty tail down and moves the end, growing calls _M_fill_insert
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BAC990.
// Leaf: ?resize@?$vector@PAVCEngineInternalPrimitiveRepeatedZSprite@@V?$allocator@PAVCEngineInternalPrimitiveRepeatedZSprite@@@std@@@std@@QAEXIABQAVCEngineInternalPrimitiveRepeatedZSprite@@@Z
// Body: the shared STLport template, explicit instantiation (form of the landed row 0x009D3DF0 of the same function)
#include "stlport/fable_containers.h"
class CEngineInternalPrimitiveRepeatedZSprite;
template void std::vector<CEngineInternalPrimitiveRepeatedZSprite*, std::allocator<CEngineInternalPrimitiveRepeatedZSprite*> >::resize(unsigned int, CEngineInternalPrimitiveRepeatedZSprite* const&);
