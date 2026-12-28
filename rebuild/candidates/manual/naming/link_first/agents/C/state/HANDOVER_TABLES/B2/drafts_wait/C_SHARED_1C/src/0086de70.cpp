// CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph >::Sort() -- sorts the pairs by key and clears Dirty
// Leaf: ?Sort@?$CVectorMap@KVCTextureMorph@CRandomAppearanceMorph@@V?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0086DE70, 25 bytes, thiscall.
// Name: FableWin.pdb and Ego_d.pdb. Its one callee is std::sort of these pairs 0x0086DD20; CRandomAppearanceMorph::TransferBinaryOut 0x0086B6D0 sorts its map with it.
// Callees: sort 0x0086DD20.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "engine/CRandomAppearanceMorph.h"
#include "engine/CVectorMap.h"
template void CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph, CKeyPairCompareLess<unsigned long, CRandomAppearanceMorph::CTextureMorph > >::Sort();
