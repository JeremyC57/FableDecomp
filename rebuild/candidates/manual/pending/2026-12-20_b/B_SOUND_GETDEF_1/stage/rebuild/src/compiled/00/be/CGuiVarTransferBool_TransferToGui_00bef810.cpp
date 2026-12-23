// public: void __thiscall CVectorMap<long, class CCompositeSurfaceInfo, class CKeyPairCompareLess<long, class CCompositeSurfaceInfo>>::Sort(void)
// Leaf: ?Sort@?$CVectorMap@JVCCompositeSurfaceInfo@@V?$CKeyPairCompareLess@JVCCompositeSurfaceInfo@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BEF810, 24 bytes.
// Name: FableWin.pdb lists it. The body is the CVectorMap Sort shape (sort of first..last with the stored Compare, then Dirty = 0 at +0xD);
//   its callee 0x00BEF5C0 is the std::sort that the landed InitialiseCompositeSurfaces (0x00BECBA0) calls for the same pair type.
//   Was the stand-in spelling CGuiVarTransferBool_TransferToGui.
// Model: one explicit instantiation of the member from engine/CVectorMap.h, as the landed row 0x00759820.
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_PASS22_STATIC_MESH_RENDER
#include "engine/CVectorMap.h"
#include "engine/CCompositeSurfaceInfo.h"
template void CVectorMap<long, CCompositeSurfaceInfo, CKeyPairCompareLess<long, CCompositeSurfaceInfo> >::Sort();
