// CVectorMap<unsigned long,C3DHelperPoint>::Insert(const pair<unsigned long, C3DHelperPoint>& x) -- append a (key, helper point) entry to the mesh-stats helper-point map and mark it dirty (unsorted)
// Leaf: ?Insert@?$CVectorMap@KVC3DHelperPoint@@V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@@@QAEXABU?$pair@KVC3DHelperPoint@@@std@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A34950, 89 bytes (+ int3 padding), thiscall `ret 4`.
// Identity: Ego_r.pdb `?Insert@?$CVectorMap@KVC3DHelperPoint@@V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@@@QAEXABU?$pair@
//   KVC3DHelperPoint@@@std@@@Z`; an unreferenced COMDAT copy (its callers inline it). The catalog's
//   "Vector_PushBack_20bytes" is descriptive. Callee: vector::_M_insert_overflow(pos, x, const __false_type&, fill_len,
//   atend) @ 0x00A33D90.
// Layout: CVectorMap<K, V, C> derives from vector<pair<K, V> > (PDB: base +0..+0xf in the Dinkumware build, Compare +0x10,
//   Dirty +0x11); with retail's 12-byte STLport vector the comparator sits at +0xc and Dirty at +0xd.
// Shape: STLport `push_back(x)` -- `if (_M_finish != _M_end_of_storage) { _Construct(_M_finish, x); ++_M_finish; } else
//   _M_insert_overflow(_M_finish, x, _IsPODType(), 1UL, true);` (placement new's null test, the pair's memberwise copy,
//   the __false_type temporary homed in the dead x slot) -- then `Dirty = true` on both paths.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY               // 0x00A33D90
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_VECTOR_PUSHBACK
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#include "stlport/fable_containers.h"
#include "engine/C3DHelperPoint.h"
#include "engine/CVectorMap.h"
template void CVectorMap<unsigned long, C3DHelperPoint, CKeyPairCompareLess<unsigned long, C3DHelperPoint> >::Insert(const std::pair<unsigned long, C3DHelperPoint>&);
