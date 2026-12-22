// std::vector<std::pair<C3DVector, C3DVector> >::_M_insert_overflow -- STLport 4.6: grow to size + max(size, n), copy both halves and construct the new elements between them
// Leaf: ?_M_insert_overflow@?$vector@U?$pair@VC3DVector@@V1@@std@@V?$allocator@U?$pair@VC3DVector@@V1@@std@@@2@@std@@IAEXPAU?$pair@VC3DVector@@V1@@2@ABU32@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007700D0, 238 bytes (+ int3 padding), thiscall `ret 14h`.
// Callees: malloc @ 0x00BFEA0E / free @ 0x00BFEA14 (STLport's malloc allocator: `n != 0 ? malloc(n * 24) : 0`,
//   `if (p) free(p)`), __uninitialized_copy<pair*> @ 0x0076F780 and __uninitialized_fill_n<pair*> @ 0x0076F7D0 (both
//   __fastcall, `ret 8`).
// Caller: CTCWeaponTrail::GetLastWeaponTrailPoints 0x0076E4D0 (Ego_r.pdb: `vector<pair<C3DVector,C3DVector> >&` out
//   parameter, filled by push_back from the trail list), so the element is std::pair<C3DVector,C3DVector> (24 bytes).
// Label correction: catalogued as `Vector_Insert_CAnimatedBlock_MoveAndRealloc`; the body is STLport
//   `vector<pair<C3DVector,C3DVector> >::_M_insert_overflow` (non-POD path: C3DVector has a user copy constructor).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
template void std::vector<std::pair<C3DVector, C3DVector> >::_M_insert_overflow(std::pair<C3DVector, C3DVector>*, const std::pair<C3DVector, C3DVector>&, const std::__false_type&, unsigned int, bool);
