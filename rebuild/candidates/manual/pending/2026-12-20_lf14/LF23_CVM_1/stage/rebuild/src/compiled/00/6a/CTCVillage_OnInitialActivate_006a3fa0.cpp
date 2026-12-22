// public: void __thiscall CVectorMap<long, class CIntelligentPointer<class CThing>, class CKeyPairCompareLess<long, class CIntelligentPointer<class CThing>>>::Update(void)
// Leaf: ?Update@?$CVectorMap@JV?$CIntelligentPointer@VCThing@@@@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A3FA0; RELOCATION_MATCH.
// Name (PDB name set; NR1 name research, reviewed 2026-12-22): body is the CVectorMap Update shape (if(Dirty) sort of first..last, then Dirty=0 at +0xD); it calls std::sort instance 0x006A3F20, which fixes T; T from
//   CTCCarrying::OnCreate 0x006A2540 (P2) and CTCBoastingPodium::OnInitialActivate 0x00814260 (P2). landed binding from 0x00814260 is
//   sort<pair<long,CIntelligentPointer<CThing> >*>; introsort callee 0x006A3E00 has the same pair; exact spelling is in a PDB name set.
//   Was the stand-in spelling ?OnInitialActivate@@YIXPAVCTCVillage@@@Z.
// Model: the compile context of the landed row 0x00814260 (its preprocessor lines) and one explicit instantiation of the member from engine/CVectorMap.h
//   (LF23 cvmgen2; generated at aef4a587e3). No header is changed.
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_STARTSWITH
#define FABLE_RETAIL_CCHARSTRING_SUBSTRING
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQ
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_DUMMYOBJECT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_DUMMYOBJECTNAMES
#define FABLE_RETAIL_CTCBOASTINGPOSITION_SETBOASTINGPODIUM
#define FABLE_RETAIL_C3DVECTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CVectorMap.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingObject.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CStringParser.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CTCBoastingPosition.h"
#include "engine/CVectorMap.h"
template void CVectorMap<long, CIntelligentPointer<CThing>, CKeyPairCompareLess<long, CIntelligentPointer<CThing> > >::Update();
