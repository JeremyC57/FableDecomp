// std::vector<std::pair<C2DVector, unsigned char> >::erase(iterator first, iterator last) -- slide the tail down, move _M_finish, return first
// Leaf: ?erase@?$vector@U?$pair@VC2DVector@@E@std@@V?$allocator@U?$pair@VC2DVector@@E@std@@@2@@std@@QAEPAU?$pair@VC2DVector@@E@2@PAU32@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00800C60, 38 bytes, `ret 8`. Catalogued FUN_00800c60 (unreferenced; a masked twin
//   of the landed vector_push_back_copy 0x00411B00). Callee: the __fastcall random-access
//   __copy(last, _M_finish, first, random_access_iterator_tag(), (ptrdiff_t*)0) @ 0x008001F0 (manifest
//   _Move<CEngineTextureMorph*,...>; its loop copies 9-byte elements: two dwords and a byte). The element
//   destructor is trivial, so _Destroy(i, _M_finish) vanishes.
// Shape: the empty tag temporary is homed in the dead `first` argument slot (`lea eax,[esp+10h]` after first was
//   read into edi); `last` goes to ecx and _M_finish to edx.
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "engine/C2DVector.h"                    // byte-packed: the pair is 9 bytes
#include "stlport/fable_containers.h"

typedef std::pair<C2DVector, unsigned char> CRoutePoint;
template CRoutePoint* std::vector<CRoutePoint>::erase(CRoutePoint*, CRoutePoint*);
