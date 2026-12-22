// public: void __thiscall CVectorMap<enum EBodyLocation, class CWoundMorphs::CEntry, class CKeyPairCompareLess<enum EBodyLocation, class CWoundMorphs::CEntry>>::Update(void)
// Leaf: ?Update@?$CVectorMap@W4EBodyLocation@@VCEntry@CWoundMorphs@@V?$CKeyPairCompareLess@W4EBodyLocation@@VCEntry@CWoundMorphs@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00759840; RELOCATION_MATCH.
// Name (PDB name set; NR1 name research, reviewed 2026-12-22): body is the CVectorMap Update shape (if(Dirty) sort of first..last, then Dirty=0 at +0xD); it calls std::sort instance 0x007597C0, which fixes T; T from
//   CWoundMorphs::GetPRandomWoundForLocation 0x00757870 / TransferBinaryIn 0x00757990 (P1, landed). introsort callee 0x00759660 landed with
//   pair<EBodyLocation,CWoundMorphs::CEntry>; exact spelling is in a PDB name set.
//   Was the stand-in spelling ?OnInitialActivate@@YIXPAVCTCVillage@@@Z.
// Model: the compile context of the landed row 0x00757990 (its opt-in defines and the shared headers of the instance types) and one explicit instantiation of the member from engine/CVectorMap.h
//   (LF23 cvmgen2; generated at aef4a587e3). No header is changed.
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "stlport/fable_containers.h"
#include "engine/CWoundMorphs.h"
#include "engine/CVectorMap.h"
template void CVectorMap<EBodyLocation, CWoundMorphs::CEntry, CKeyPairCompareLess<EBodyLocation, CWoundMorphs::CEntry> >::Update();
