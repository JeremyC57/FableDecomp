// CWoundMorphs::Add(CWoundMorphs::CEntry& entry) -- append (entry.Location, entry) to the morph map's vector and mark the map dirty (re-sorted on the next lookup)
// Leaf: ?Add@CWoundMorphs@@QAEXAAVCEntry@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007577F0, 116 bytes (+12 int3), `ret 4`. Ego_r.pdb `?Add@CWoundMorphs@@QAEXAAVCEntry@1@@Z`.
// Callees: vector<pair<EBodyLocation,CEntry>>::_M_insert_overflow(pos, const T&, const __false_type&, size_type, bool)
//   @ 0x00759190 (__fastcall, `ret 14h`).
// Callers: none by direct reference (an out-of-line copy; the def loader that fills the morph table inlines it).
// Label: the manifest's `_Pop_heap_0<CDebugSphere*,CDebugSphere>` is a propagation; the Dirty byte at +0xD and the
//   0x2C stride are the wound-morph CVectorMap (see GetPRandomWoundForLocation 0x00757870, which sorts while Dirty).
// Layout (retail): CWoundMorphs::Morphs = CVectorMap {STLport vector first +0, finish +4, end_of_storage +8; Compare
//   +0xC; Dirty +0xD}; entries pair<EBodyLocation, CEntry> (0x2C), CEntry 40 bytes with Location first.
// Shape: the pair temporary is built FIRST in the frame (key = entry.Location dword, then the whole 40-byte entry as
//   `rep movsd` x10), then STLport `push_back(const T&)`: placement `_Construct` with its null test copies the pair
//   memberwise (user copy ctor), the overflow path passes (finish, &temp, &__false_type(), 1, true) with the empty
//   __false_type temporary homed in the dead `entry` argument slot (`lea edx,[esp+44h]`); Dirty = true after either path.
//   The push_back is written directly in Add: an inline CVectorMap::Add(key, value) helper is NOT inlined by VC7.1 (the
//   function becomes a 14-byte forwarder) unless it is __forceinline; __false_type needs a user-written empty ctor
//   (else `__false_type()` adds a zero byte store into its slot).
// B_SH_VECOVF_POD (2026-12-22): the vector is the shared STLport one, so the growth call binds the home by its name. Bytes unchanged.
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_CWOUNDMORPHS_ADD
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CWoundMorphs.h"

void CWoundMorphs::Add(CEntry& entry)
{
    Morphs.Insert(entry.Location, entry);
}
