// bool CThingAICreature::IsStateGroupPresentAndEnabled(const CCharString&) const -- whether the brain has the named state group and it is enabled (asks PBrain)
// Leaf: ?IsStateGroupPresentAndEnabled@CThingAICreature@@QBE_NABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008302C0, `mov ecx,[ecx+1A8h] ; jmp 0x0088B980` (PBrain's object, then CAIBrain::IsStateGroupPresentAndEnabled).
// Name evidence: Ego_r.pdb 0x005370E0 + FableWin.pdb 0x01D763A0 ?IsStateGroupPresentAndEnabled@CThingAICreature@@QBE_NABVCCharString@@@Z; Ego_r donor order IsStateGroupPresentAndEnabled 0x005370E0 / SetStateGroupEnabled
//   0x005370F0 / SetAllStateGroupsEnabled 0x00537100 = retail 0x008302C0 / 0x008302D0 / 0x008302E0 (0x10 apart). Was the shared stand-in
//   ?Run@T@@QAEXXZ (local T / Sub models, 44 definers: group-1 collision). Form and include set: the landed sibling forwarder 0x00830130
//   CThingAICreature::IsBrainUpdateZoneActiveThisFrame (PBrain is declared by DEBUGRENDER).
#define FABLE_RETAIL_CTHINGAICREATURE_ISSTATEGROUPPRESENTANDENABLED
#define FABLE_RETAIL_CAIBRAIN_STATEGROUPENABLED
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_VSLOTS2
#define FABLE_RETAIL_CTHINGAICREATURE_DRAINED
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGAICREATURE_DEBUGRENDER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CThing.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_containers.h"
#include "engine/EMovementType.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingCreatureDef.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIBrain.h"

bool CThingAICreature::IsStateGroupPresentAndEnabled(const CCharString& name) const
{
    return PBrain->IsStateGroupPresentAndEnabled(name);
}
