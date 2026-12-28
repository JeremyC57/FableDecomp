// public: void __thiscall CVectorMap<long, CCountedPointer<CContainmentVolume>, CKeyPairCompareLess<long, CCountedPointer<CContainmentVolume>>>::Sort(void)
// Leaf: ?Sort@?$CVectorMap@JV?$CCountedPointer@VCContainmentVolume@@@@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCContainmentVolume@@@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00827830.
// Name: as in the PDB name sets; the class is the one of the shared header.
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
class CContainmentVolume;
#include "engine/CCountedPointer.h"
#include "engine/CVectorMap.h"
namespace std { template <class I, class C> void __fastcall sort(I first, I last, C comp); }   // 0x00827710
template void CVectorMap<long, CCountedPointer<CContainmentVolume> >::Sort();
