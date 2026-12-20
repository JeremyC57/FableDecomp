// CCountedPointer<CThingAICreature::CRelationshipsInit>::DeleteData(void* data) -- the count block's per-type deleter: deletes the trivially destructible relationships record
// Leaf: ?DeleteData@?$CCountedPointer@VCRelationshipsInit@CThingAICreature@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00834970, oracle length 8 bytes, static __fastcall (pointer in ecx).
// Retail bytes:  push ecx ; call operator delete 0x00BFE9BC ; pop ecx ; ret
// Name (LF6 link-first, 2026-12-19): FableWin.pdb 0x01D79D80 (one PDB set) ?DeleteData@?$CCountedPointer@VCRelationshipsInit@CThingAICreature@@@@SIXPAX@Z; the
//   CCountedPointer<CThingAICreature::CRelationshipsInit>::Reset 0x00834D30 stores 0x00834970 as the count block's delete function. Was a free FreeSelf
//   member stand-in on an empty class.
// Form: an explicit instantiation of the shared engine/CCountedPointer.h DeleteData (the in-class `delete static_cast<T*>(data)` body), pick-any
//   like every other instance of the template; T is engine/CThingAICreature.h's nested CRelationshipsInit (HOMEBUILDING / SAVE / LEVELSCRIPT opt-ins: five UIDs, no destructor).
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
template void CCountedPointer<CThingAICreature::CRelationshipsInit>::DeleteData(void* data);
