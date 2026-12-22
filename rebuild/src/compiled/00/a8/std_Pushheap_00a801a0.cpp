// std::__push_heap<pair<long, CCountedPointer<CNavConnectorNode> >*, int, .., CKeyPairCompareLess<..> > -- STLport 4.6 (stlport/fable_containers.h), explicit instantiation
// Leaf: ??$__push_heap@PAU?$pair@JV?$CCountedPointer@VCNavConnectorNode@@@@@std@@HU12@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCNavConnectorNode@@@@@@@std@@YIXPAU?$pair@JV?$CCountedPointer@VCNavConnectorNode@@@@@0@HHU10@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCNavConnectorNode@@@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A801A0, 246 bytes; RELOCATION_MATCH at HEAD of this kit.
// Identity (LF22, LF22_PUSHHEAP_1; best evidence, one source): the retail caller(s) 0x00A81170 (std::__adjust_heap, same instance) bind this
//   address under exactly this spelling (census); no PDB name set lists STL instances, so the instance types are the callers'
//   (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ??$_Push_heap@U?$pair@HV?$CCountedPointer@UCFaction@FableHeap_00a801a0@@@FableHeap_00a801a0@@@FableHeap_00a801....
//   The body is the shared header's STLport member; the explicit instantiation emits it as its own COMDAT.
// Flags: /Gr
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_DECAL_HEAP
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/CCountedPointer.h"
#include "engine/CNavConnectorNode.h"

template void __fastcall std::__push_heap<std::pair<long, CCountedPointer<CNavConnectorNode> >*, int, std::pair<long, CCountedPointer<CNavConnectorNode> >, CKeyPairCompareLess<long, CCountedPointer<CNavConnectorNode> > >(std::pair<long, CCountedPointer<CNavConnectorNode> >*, int, int, std::pair<long, CCountedPointer<CNavConnectorNode> >, CKeyPairCompareLess<long, CCountedPointer<CNavConnectorNode> >);
