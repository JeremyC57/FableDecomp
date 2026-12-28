// CVectorMap<unsigned long, CAnimationEntry >::Sort() -- sorts the pairs by key and clears Dirty
// Leaf: ?Sort@?$CVectorMap@KVCAnimationEntry@@V?$CKeyPairCompareLess@KVCAnimationEntry@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E3D50, 25 bytes, thiscall.
// Name: FableWin.pdb and Ego_d.pdb. Its one callee is std::sort of these pairs 0x005E3CD0, whose landed name has key and value.
// Callees: sort 0x005E3CD0.
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "engine/CVectorMap.h"
class CAnimationEntry;
template void CVectorMap<unsigned long, CAnimationEntry, CKeyPairCompareLess<unsigned long, CAnimationEntry > >::Sort();
