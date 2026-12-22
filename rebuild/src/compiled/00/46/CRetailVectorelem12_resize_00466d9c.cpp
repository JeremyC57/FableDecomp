// std::vector<CBrainUpdateZone>::resize(size_type new_size, const T& x) -- erase the tail or append copies of x
// Leaf: ?resize@?$vector@VCBrainUpdateZone@@V?$allocator@VCBrainUpdateZone@@@std@@@std@@QAEXIABVCBrainUpdateZone@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00466D9C, thiscall `ret 8`; size-optimised TU.
// Identity: STLport 4.6 vector<T>::resize(n, const T&), form of the landed 0x0046ACCE. Its caller GFSerialiseVectorBinaryIn<CBrainUpdateZone> 0x00466BEB binds it.
// Callees: erase(first, last) 0x00466DE5 and _M_fill_insert 0x00466E1E, out of line.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_FLIGHT_PASS29
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CBrainUpdateZone.h"
#pragma optimize("s", on)                         // after the includes (GOTCHAS F519-3)

template void std::vector<CBrainUpdateZone>::resize(std::vector<CBrainUpdateZone>::size_type, const CBrainUpdateZone&);
