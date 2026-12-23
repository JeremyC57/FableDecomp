// void CVectorMap<long, CRandomAppearanceMorph::CSkeletalMorph, CKeyPairCompareLess<long, CRandomAppearanceMorph::CSkeletalMorph > >::Update()
// Leaf: ?Update@?$CVectorMap@JVCSkeletalMorph@CRandomAppearanceMorph@@V?$CKeyPairCompareLess@JVCSkeletalMorph@CRandomAppearanceMorph@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0086E090
// Name: the landed sort 0086dd80 names the element type; the sort it calls works on elements of that size; FableWin instance (one PDB set).
// Model: as the landed row 0x0086DE90.
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CArray.h"
#include "engine/CRandomAppearanceMorph.h"
template void CVectorMap<long, CRandomAppearanceMorph::CSkeletalMorph, CKeyPairCompareLess<long, CRandomAppearanceMorph::CSkeletalMorph > >::Update();
