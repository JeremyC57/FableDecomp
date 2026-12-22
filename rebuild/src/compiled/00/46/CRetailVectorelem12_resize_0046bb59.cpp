// std::vector<CMusicSetEntry>::resize(size_type new_size, const T& x) -- erase the tail or append copies of x
// Leaf: ?resize@?$vector@VCMusicSetEntry@@V?$allocator@VCMusicSetEntry@@@std@@@std@@QAEXIABVCMusicSetEntry@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046BB59, thiscall `ret 8`; size-optimised TU.
// Identity: STLport 4.6 vector<T>::resize(n, const T&), form of the landed 0x0046ACCE. Its caller GFSerialiseVectorBinaryIn<CMusicSetEntry> 0x0046B9B0 binds it.
// Callees: erase(first, last) 0x0046BBA2 and _M_fill_insert 0x0046BBDB, out of line.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CSOUNDDEF_MUSICSETENTRIES
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CSoundDef.h"
#pragma optimize("s", on)                         // after the includes (GOTCHAS F519-3)

template void std::vector<CMusicSetEntry>::resize(std::vector<CMusicSetEntry>::size_type, const CMusicSetEntry&);
