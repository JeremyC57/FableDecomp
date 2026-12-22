// std::vector::push_back(const SStringKeyedChunk& x) -- append a 16-byte (CCharString key, {name, counted chunk}) record: copy-construct it at the finish when there is room, else grow through _M_insert_overflow
// Leaf: ?push_back@?$vector@U?$pair@VCCharString@@VC3DMeshVolume@@@std@@V?$allocator@U?$pair@VCCharString@@VC3DMeshVolume@@@std@@@2@@std@@QAEXABU?$pair@VCCharString@@VC3DMeshVolume@@@2@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets); the local SCountBlock (= CCPPointerInfo) members m_references->RefCount, m_pfnDestroy->DeleteFunc, m_pObject->Data are the header CCPPointerInfo's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A73530, 105 bytes (+ int3 padding to 112), thiscall `ret 4`.
// Callers: the landed 0x00A73840 ("C3DAnimFile::AddStringKeyedChunk", the string-keyed record map's add). Callees: CCharString
//   copy constructor 0x0099EC30, vector<...>::_M_insert_overflow(pointer, const T&, const __false_type&, size_type, bool)
//   0x00A72DD0. The catalog label "Vector_Insert_ElementAt" is descriptive.
// Element: pair<CCharString, {CCharString, CCountedPointer}> (the records sorted by the 0x00A733B0 family).
// Shape: STLport push_back: `if (_M_finish != _M_end_of_storage) { _Construct(_M_finish, x); ++_M_finish; } else
//   _M_insert_overflow(_M_finish, x, __false_type(), 1, true);` -- the placement-new null test, pair's explicit copy
//   ctor (key string copy, then the record's implicit copy through its own address: string copy, inline counted copy),
//   finish re-read and advanced by 10h. The empty tag is homed on x's argument slot because _M_insert_overflow has a same-TU noinline
//   body that reads x and leaves the tag unnamed (the 0x007CA350 recipe).
// B_SH_VECOVF_POD (2026-12-22): the vector is the shared STLport one, so the growth call binds the home by its name. Bytes unchanged.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DMeshVolume.h"

template void std::vector<std::pair<CCharString, C3DMeshVolume> >::push_back(const std::pair<CCharString, C3DMeshVolume>&);
