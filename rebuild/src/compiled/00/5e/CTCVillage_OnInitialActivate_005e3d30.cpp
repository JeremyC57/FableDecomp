// public: void __thiscall CVectorMap<enum EAnimComponent, class CIVCountedPointer<class CAnimComponentBase>, class CKeyPairCompareLess<enum EAnimComponent, class CIVCountedPointer<class CAnimComponentBa
// Leaf: ?Update@?$CVectorMap@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@V?$CKeyPairCompareLess@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E3D30; RELOCATION_MATCH.
// Name (PDB name set; NR1 name research, reviewed 2026-12-22): body is the CVectorMap Update shape (if(Dirty) sort of first..last, then Dirty=0 at +0xD); it calls std::sort instance 0x005E3AD0, which fixes T; T from
//   CAnimationEntry::AddComponent 0x005DEB40 (map P2, landed) and StatRegisterClass 0x005DD670 (P1). landed binding from 0x005DD670 is
//   sort<pair<EAnimComponent,CIVCountedPointer<CAnimComponentBase> >*>; exact spelling is in a PDB name set.
//   Was the stand-in spelling ?OnInitialActivate@@YIXPAVCTCVillage@@@Z.
// Model: the compile context of the landed row 0x005DEB40 (its preprocessor lines) and one explicit instantiation of the member from engine/CVectorMap.h
//   (LF23 cvmgen2; generated at aef4a587e3). No header is changed.
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CANIMATIONENTRY_ADD_COMPONENT
#define FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT
#define FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT_BODY
#define FABLE_RETAIL_ANIMCOMPONENT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_FROM_RAW
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_INNER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_ERASE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "engine/CAnimationEntry.h"
#include "engine/CVectorMap.h"
template void CVectorMap<EAnimComponent, CIVCountedPointer<CAnimComponentBase>, CKeyPairCompareLess<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > >::Update();
