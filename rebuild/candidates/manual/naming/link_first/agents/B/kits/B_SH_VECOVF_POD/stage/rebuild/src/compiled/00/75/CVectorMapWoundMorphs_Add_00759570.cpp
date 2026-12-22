// CVectorMap_WoundMorphs::Add(const EBodyLocation& key, const CWoundMorphs::CEntry& value) -- CVectorMap<EBodyLocation, CWoundMorphs::CEntry, CKeyPairCompareLess<..> >: append a {body location, wound entry} pair to the map's vector and mark the map dirty
// Leaf: ?Insert@?$CVectorMap@W4EBodyLocation@@VCEntry@CWoundMorphs@@V?$CKeyPairCompareLess@W4EBodyLocation@@VCEntry@CWoundMorphs@@@@@@QAEXABW4EBodyLocation@@ABVCEntry@CWoundMorphs@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00759570, 122 bytes (+int3 pad to 128), `ret 8`. No direct caller or reference (an
//   unreferenced out-of-line copy of the inline Add; CWoundMorphs' loaders inline it).
// Callee: vector<pair<EBodyLocation, CWoundMorphs::CEntry> >::_M_insert_overflow(pos, x, tag, 1, true) 0x00759190
//   (also called from 0x00757854 / 0x007593AA / 0x0075950F in the CWoundMorphs TU).
// Identity: the 44-byte stride is the landed CWoundMorphs map family (LowerBound 0x00758470, SortMap 0x007597C0):
//   Ego_r.pdb CWoundMorphs::Morphs = CVectorMap<EBodyLocation, CWoundMorphs::CEntry, CKeyPairCompareLess<..> >,
//   CEntry = 40 bytes (Location .. PermanentScarStrength), vector (retail 12 bytes) + Compare +0xc + Dirty +0xd.
//   The catalog's "_Pop_heap_0<CDebugSphere*,CDebugSphere>" is propagated.
// Shape: the CVectorMap::Add family of the landed 0x006FCF40 / 0x006A3DA0: an inline pair constructor builds the
//   44-byte temporary in the frame (key dword, then the 40-byte POD entry with `rep movsd`), the STLport push_back
//   is inlined (placement copy with its null test -- STLport pair's user copy constructor moves the key on its own,
//   then the entry as a 10-dword block -- `add eax,2Ch`; else _M_insert_overflow with the empty tag homed in
//   the dead `key` slot), and Dirty = true closes both paths.
// B_SH_VECOVF_POD (2026-12-22): the vector is the shared STLport one, so the growth call binds the home by its name. Was Add; FableWin.pdb 01EB0020 has Insert. Bytes unchanged.
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CWoundMorphs.h"

template void CVectorMap<EBodyLocation, CWoundMorphs::CEntry, CKeyPairCompareLess<EBodyLocation, CWoundMorphs::CEntry> >::Insert(const EBodyLocation& key, const CWoundMorphs::CEntry& value);
