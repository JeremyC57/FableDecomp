// std::sort of std::pair<long, CCountedPointer<CContainmentVolume> >
// Leaf: ??$sort@PAU?$pair@JV?$CCountedPointer@VCContainmentVolume@@@@@std@@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCContainmentVolume@@@@@@@std@@YIXPAU?$pair@JV?$CCountedPointer@VCContainmentVolume@@@@@0@0V?$CKeyPairCompareLess@JV?$CCountedPointer@VCContainmentVolume@@@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00827710, 82 bytes, /Gr __fastcall (first in ecx, last in edx, comp on the stack), `ret 4`.
// Identity (proven): its __introsort_loop 0x008274B0 is bound ??$__introsort_loop@PAU?$pair@JV?$CCountedPointer@VCContainmentVolume@@@@@std@@U12@HV?$CKeyPairCompareLess@JV?$CCountedPointer@VCContainmentVolume@@@@@@@std@@...; 12-byte stride; caller the CVectorMap Sort 0x00827830; bound only as the stand-in ?GuiTarget_Set@@YIXPAUGuiTarget@@H_N@Z.
// Body: the shared template (stlport/fable_containers.h); element type of the callers in the same instantiation
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#define FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/CCountedPointer.h"
class CContainmentVolume;
typedef std::pair<long, CCountedPointer<CContainmentVolume> > SElement;
typedef CKeyPairCompareLess<long, CCountedPointer<CContainmentVolume> > SCompare;
template void __fastcall std::sort(SElement*, SElement*, SCompare);
