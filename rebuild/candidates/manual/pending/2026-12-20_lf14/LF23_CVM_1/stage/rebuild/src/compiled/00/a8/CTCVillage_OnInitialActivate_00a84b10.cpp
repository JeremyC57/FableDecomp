// public: void __thiscall CVectorMap<unsigned __int64, bool, class CKeyPairCompareLess<unsigned __int64, bool>>::Update(void)
// Leaf: ?Update@?$CVectorMap@_K_NV?$CKeyPairCompareLess@_K_N@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A84B10; RELOCATION_MATCH.
// Name (PDB name set; NR1 name research, reviewed 2026-12-22): body is the CVectorMap Update shape (if(Dirty) sort of first..last, then Dirty=0 at +0xD); it calls std::sort instance 0x00A84160, which fixes T; T from
//   CNavSwitchableLeafNode ctors 0x00A79930 / 0x00A79A30 (P1). landed binding from 0x00A79A30 is sort<pair<unsigned __int64,bool>*>; exact spelling is in a PDB name set.
//   Was the stand-in spelling ?OnInitialActivate@@YIXPAVCTCVillage@@@Z.
// Model: the compile context of the landed row 0x00A84160 (its preprocessor lines) and one explicit instantiation of the member from engine/CVectorMap.h
//   (LF23 cvmgen2; generated at aef4a587e3). No header is changed.
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/CVectorMap.h"
template void CVectorMap<unsigned __int64, bool, CKeyPairCompareLess<unsigned __int64, bool> >::Update();
