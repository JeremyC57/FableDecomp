// CVectorMap<long, CRandomAppearanceMorph::CSkeletalMorph>::Insert(const long& key, const CSkeletalMorph& value) -- append the pair (key, value) and mark the map unsorted
// Leaf: ?Insert@?$CVectorMap@JVCSkeletalMorph@CRandomAppearanceMorph@@V?$CKeyPairCompareLess@JVCSkeletalMorph@CRandomAppearanceMorph@@@@@@QAEXABJABVCSkeletalMorph@CRandomAppearanceMorph@@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0086D740, 127 bytes, thiscall, `ret 8`.
// Identity: FableWin.pdb ?Insert@?$CVectorMap@JVCSkeletalMorph@CRandomAppearanceMorph@@...; nothing calls it (AddSkeletalMorph 0x0086BB60
//   expands it).
// Callee: the vector's _M_insert_overflow 0x0086CC50.
// Text: the shared CVectorMap header. The unit is /Gr: the grow member 0x0086CC50 takes its helper's first two arguments in ecx and edx.
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "engine/CRandomAppearanceMorph.h"

template void CVectorMap<long, CRandomAppearanceMorph::CSkeletalMorph,
    CKeyPairCompareLess<long, CRandomAppearanceMorph::CSkeletalMorph> >::Insert(const long& key, const CRandomAppearanceMorph::CSkeletalMorph& value);
