// public: void __thiscall CVectorMap<long, class CAIStateGroupBase *, class CKeyPairCompareGreater<long, class CAIStateGroupBase *>>::Update(void)
// Leaf: ?Update@?$CVectorMap@JPAVCAIStateGroupBase@@V?$CKeyPairCompareGreater@JPAVCAIStateGroupBase@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0088D1D0; RELOCATION_MATCH.
// Name (PDB name set; NR1 name research, reviewed 2026-12-22): body is the CVectorMap Update shape (if(Dirty) sort of first..last, then Dirty=0 at +0xD); it calls std::sort instance 0x0088D130, which fixes T; T from
//   CAIBrain::InitStateGroups 0x0088BF30 (P1). landed binding from 0x0088BF30 is sort<pair<long,CAIStateGroupBase*>*, CKeyPairCompareGreater>; exact spelling is in a PDB name
//   set.
//   Was the stand-in spelling ?OnInitialActivate@@YIXPAVCTCVillage@@@Z.
// Model: the compile context of the landed row 0x0088BF30 (its preprocessor lines) and one explicit instantiation of the member from engine/CVectorMap.h
//   (LF23 cvmgen2; generated at aef4a587e3). No header is changed.
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_CAIBRAIN_INITGROUPS_PASS26
#define FABLE_RETAIL_CAIBRAIN_STATEGROUPINFO
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQ
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#include "engine/CDefPointer.h"
#include "engine/CBrainDef.h"
#include "engine/CAIStateGroupInfo.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CVectorMap.h"
template void CVectorMap<long, CAIStateGroupBase *, CKeyPairCompareGreater<long, CAIStateGroupBase *> >::Update();
