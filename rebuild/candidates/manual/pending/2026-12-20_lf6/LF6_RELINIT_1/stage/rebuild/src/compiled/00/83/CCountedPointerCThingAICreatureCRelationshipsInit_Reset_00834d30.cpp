// CCountedPointer<CThingAICreature::CRelationshipsInit>::Reset(CThingAICreature::CRelationshipsInit* data) -- drop the current share (destroying the pointee on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VCRelationshipsInit@CThingAICreature@@@@QAEXPAVCRelationshipsInit@CThingAICreature@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00834D30, oracle length 103 bytes, thiscall `ret 4`.
// Name (LF6 link-first, 2026-12-19): FableWin.pdb 0x01D787A0 (one PDB set) ?Reset@?$CCountedPointer@VCRelationshipsInit@CThingAICreature@@@@QAEXPAVCRelationshipsInit@CThingAICreature@@@Z; the retail
//   callers bind 0x00834D30 under it (link probe wrong binding: they bound the pick-any copy in CThingAICreature::InitialActivate 0x00832260).
//   Was a local count-block stand-in class view.
// Form: an explicit instantiation of the shared engine/CCountedPointer.h Reset (the default body), pick-any like every other instance of the
//   template, as the landed 0x00695A00 / 0x00618660. FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY leaves the stored deleter DeleteData
//   (0x00834970, this kit) an external; T is engine/CThingAICreature.h's nested CRelationshipsInit.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_LEVELSCRIPT
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
template void CCountedPointer<CThingAICreature::CRelationshipsInit>::Reset(CThingAICreature::CRelationshipsInit* data);
