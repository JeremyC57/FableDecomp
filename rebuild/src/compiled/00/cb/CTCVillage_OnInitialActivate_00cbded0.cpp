// public: void __thiscall CVectorMap<unsigned __int64, class NScript::CRuntimeScriptedEntityPersist::CPersistInfo, class CKeyPairCompareLess<unsigned __int64, class NScript::CRuntimeScriptedEntityPersis
// Leaf: ?Update@?$CVectorMap@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CBDED0; RELOCATION_MATCH.
// Name (PDB name set; NR1 name research, reviewed 2026-12-22): body is the CVectorMap Update shape (if(Dirty) sort of first..last, then Dirty=0 at +0xD); it calls std::sort instance 0x00CBD370, which fixes T; T from
//   CRuntimeScriptedEntityPersist::SetEntityPersistScript 0x00CB82F0 (P1). its Sort twin 0x00CBD5B0 is mapped P1 with this type; callee introsort 0x00CBCA50 mapped STD; exact
//   spelling is in a PDB name set.
//   Was the stand-in spelling ?OnInitialActivate@@YIXPAVCTCVillage@@@Z.
// Model: the compile context of the landed row 0x00CBCA50 (its preprocessor lines) and one explicit instantiation of the member from engine/CVectorMap.h
//   (LF23 cvmgen2; generated at aef4a587e3). No header is changed.
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "engine/CRuntimeScriptedEntityPersist.h"
#include "engine/CVectorMap.h"
#ifdef _MSC_VER
#pragma inline_recursion(on)
#endif
#include "engine/CVectorMap.h"
template void CVectorMap<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo, CKeyPairCompareLess<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> >::Update();
