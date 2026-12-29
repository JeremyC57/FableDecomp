// bool __fastcall IS_THING_DEAD<class CThingAICreature *>(class CThingAICreature *const &)
// Leaf: ??$IS_THING_DEAD@PAVCThingAICreature@@@@YI_NABQAVCThingAICreature@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065D639; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Name (PDB, pdb): the retail caller 0x0065B349 (CTCVillage::TryToRespawnDefNamed) binds this address under this spelling (census) and the
//   tracker's PDB name set spells it so.
//   Was the stand-in spelling ?IS_THING_DEAD@@YI_NPAPAVCThing@@@Z.
// Model: the caller 0x0065B349's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 61ffd082fe).
// Size mode: 0x0065D639 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#include "fable_compiler.h"
#define FABLE_RETAIL_CVECTORMAP_FORCEINLINE_FIND
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_TRYTORESPAWNDEFNAMED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#include "fable_string.h"
#include "engine/CThingAICreature.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCVillage.h"
#include "engine/CTCDummyVillager.h"
#include "engine/CDefIndex.h"
template<class T> bool FABLE_FASTCALL IS_THING_ALIVE(const T& thing) {
 if(thing!=0) { if(!thing->IsDead())return true; }
 return false;
}
template<class T> bool FABLE_FASTCALL IS_THING_DEAD(const T& thing) {
 if(thing!=0) { if(!thing->IsDead())return false; }
 return true;
}

template bool __fastcall IS_THING_DEAD<CThingAICreature *>(CThingAICreature *const &);
