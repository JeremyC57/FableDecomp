// std::vector<std::pair<C3DVector, CCharString> >::push_back(const std::pair<C3DVector, CCharString>&) -- STLport 4.6 (stlport/fable_containers.h), explicit instantiation
// Leaf: ?push_back@?$vector@U?$pair@VC3DVector@@VCCharString@@@std@@V?$allocator@U?$pair@VC3DVector@@VCCharString@@@std@@@2@@std@@QAEXABU?$pair@VC3DVector@@VCCharString@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00656EF2, 56 bytes, `ret 4`; a size-optimised TU.
// Identity: called by CDrawMiniMap::UpdateRegionExitNames 0x0064DD9A, which binds this instance. A 16-byte element (position, name) is copied into the
//   spare place at the end; a full vector goes through _M_insert_overflow 0x00656D5E. Was a member of a made-up vector class.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY   // vector<..>::_M_insert_overflow 0x00656D5E is called out of line
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
typedef std::pair<C3DVector, CCharString> TPositionAndName;
template void std::vector<TPositionAndName>::push_back(const TPositionAndName&);
