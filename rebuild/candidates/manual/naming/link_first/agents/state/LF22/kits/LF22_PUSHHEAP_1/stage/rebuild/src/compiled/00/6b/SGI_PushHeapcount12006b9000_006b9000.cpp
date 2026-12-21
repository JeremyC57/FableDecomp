// std::__push_heap<pair<unsigned long, CCountedPointer<CFaction> >*, int, .., CKeyPairCompareLess<..> > -- STLport 4.6 (stlport/fable_containers.h), explicit instantiation
// Leaf: ??$__push_heap@PAU?$pair@KV?$CCountedPointer@VCFaction@@@@@std@@HU12@V?$CKeyPairCompareLess@KV?$CCountedPointer@VCFaction@@@@@@@std@@YIXPAU?$pair@KV?$CCountedPointer@VCFaction@@@@@0@HHU10@V?$CKeyPairCompareLess@KV?$CCountedPointer@VCFaction@@@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B9000, 246 bytes; RELOCATION_MATCH at HEAD of this kit.
// Identity (LF22, LF22_PUSHHEAP_1; best evidence, one source): the retail caller(s) 0x006B9F10 (std::__adjust_heap, same instance) bind this
//   address under exactly this spelling (census); no PDB name set lists STL instances, so the instance types are the callers'
//   (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ??$PushHeap@U?$Pair_006b9000@IU?$CountedPointer_006b9000@UObject_006b9000@@@@@@UCompare_006b9000@@@@YIXPAU?$Pa....
//   The body is the shared header's STLport member; the explicit instantiation emits it as its own COMDAT.
// Flags: /Gr
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_DECAL_HEAP
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/CCountedPointer.h"
#include "engine/CFaction.h"

template void __fastcall std::__push_heap<std::pair<unsigned long, CCountedPointer<CFaction> >*, int, std::pair<unsigned long, CCountedPointer<CFaction> >, CKeyPairCompareLess<unsigned long, CCountedPointer<CFaction> > >(std::pair<unsigned long, CCountedPointer<CFaction> >*, int, int, std::pair<unsigned long, CCountedPointer<CFaction> >, CKeyPairCompareLess<unsigned long, CCountedPointer<CFaction> >);
