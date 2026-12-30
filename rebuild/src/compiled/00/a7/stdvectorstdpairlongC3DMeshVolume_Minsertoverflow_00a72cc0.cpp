// std::vector<std::pair<long, C3DMeshVolume> >::_M_insert_overflow(std::pair<long, C3DMeshVolume>* position, const std::pair<long, C3DMeshVolume>& x, const __false_type&, unsigned int fill_len, bool atend) -- STLport vector growth for the long-keyed mesh-volume map entries (16 bytes): move into a size + max(size, fill_len) block with x inserted fill_len times at position
// Leaf: ?_M_insert_overflow@?$vector@U?$pair@JVC3DMeshVolume@@@std@@V?$allocator@U?$pair@JVC3DMeshVolume@@@std@@@2@@std@@IAEXPAU?$pair@JVC3DMeshVolume@@@2@ABU32@ABU__false_type@2@I_N@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A72CC0, 258 bytes, thiscall `ret 14h` (a /Gr TU: the helpers are __fastcall).
// Identity: callers CPhysicsMesh::GetContainmentDataFromFileData (0x00A6D7EF) and the landed push_back 0x00A734D0, itself
//   called only by 0x00A737B0 (catalogued "C3DAnimFile::AddKeyedChunk", propagated: it is the map's Add, setting the Dirty
//   byte +0x0D); the 16-byte element is CPhysicsMesh::NavigationContainmentVolumes' entry, Ego_r.pdb
//   CVectorMap<long, C3DMeshVolume, CKeyPairCompareLess<long, C3DMeshVolume> > (C3DMeshVolume = CCharString Name +
//   CCountedPointer<CContainmentVolume> ConvexVolume), matching the landed copy helper label
//   "UninitCopy_PairULongMeshVolume" 0x00A6FE00. The binding spelling (pair<long, SNamedChunk>) is a stand-in.
//   Catalog label "std_Vector_Reallocate_Refcounted" is descriptive.
// Callees: malloc 0x00BFEA0E / free 0x00BFEA14 (allocator), __uninitialized_copy 0x00A6FE00 (x2), __uninitialized_fill_n
//   0x00A6FE70, CCharString copy ctor 0x0099EC30 (the fill_len == 1 construct: pair's copy ctor, C3DMeshVolume's
//   memberwise user copy, the inline counted-pointer copy `inc [Info]`), __destroy_aux 0x00A70E80 (the _M_clear destroy,
//   out of line).
// Shape: the landed 0x00624B90 STLport `_M_insert_overflow` model with an out-of-line `__destroy_aux`.
// Port (wrong-copies work, 2026-12-28): the local STLport model is gone; the shared headers supply the vector, its helpers and the element, so the helper copies are the retail ones.
// Flags: /Gr
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DMeshVolume.h"
typedef std::pair<long, C3DMeshVolume> Element;
template void std::vector<Element>::_M_insert_overflow(Element*, const Element&, const std::__false_type&, unsigned int, bool);
