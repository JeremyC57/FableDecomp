// std::__unguarded_partition(CSurfaceEntry* first, CSurfaceEntry* last, CSurfaceEntry pivot, CSurfaceEntryLess comp) -- Hoare partition of the (key, CCompositeSurfaceInfo) entries around pivot's key, returns the split point
// Leaf: ??$__unguarded_partition@PAU?$pair@JVCCompositeSurfaceInfo@@@std@@U12@V?$CKeyPairCompareLess@JVCCompositeSurfaceInfo@@@@@std@@YIPAU?$pair@JVCCompositeSurfaceInfo@@@0@PAU10@0U10@V?$CKeyPairCompareLess@JVCCompositeSurfaceInfo@@@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCPPointerInfo members DeleteFunction->DeleteFunc are the header CCPPointerInfo's (same offsets).
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BEDFE0, 127 bytes, `ret 14h` (the 16-byte pivot + the empty comparator).
// Callees: std::swap @ 0x00BED690 (out of line, __fastcall; iter_swap is expanded here), operator delete @ 0x00BFE9BC and ~CBaseClass @ 0x0099A2E0
// (the by-value pivot's implicit destructor).
// Label: the manifest's "Std_HeapPartition" is descriptive; this is the STLport introsort partition (caller:
// __introsort_loop @ 0x00BEF1D0, this chunk) of the CVectorMap<long, CCompositeSurfaceInfo> entries.
// Element: see 0x00BED790. Shape: STLport 4.6 __unguarded_partition; the key compares are inline and signed.
#define FABLE_RETAIL_PASS22_STATIC_MESH_RENDER
#define FABLE_RETAIL_STLP_SORT_INTERNALS   // the bodies of __unguarded_partition and iter_swap
#include "stlport/fable_containers.h"
#include "engine/CCompositeSurfaceInfo.h"
#include "engine/CVectorMap.h"
typedef std::pair<long, CCompositeSurfaceInfo> CSurfaceEntry;   // 0x10 bytes

typedef CKeyPairCompareLess<long, CCompositeSurfaceInfo> CSurfaceEntryLess;

namespace std {
template<> void __fastcall swap<CSurfaceEntry>(CSurfaceEntry& a, CSurfaceEntry& b);   // 0x00BED690, out of line
}   // namespace std

template CSurfaceEntry* __fastcall std::__unguarded_partition(CSurfaceEntry*, CSurfaceEntry*, CSurfaceEntry, CSurfaceEntryLess);
