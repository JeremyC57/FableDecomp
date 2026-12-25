// NCreatureMode::CModeScorpionKingTailPlunge::SetTarget(CThingCreatureBase*) -- PTarget pointed at the target creature, TargetPos = its position
// Leaf: ?SetTarget@CModeScorpionKingTailPlunge@NCreatureMode@@QAEXAAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D7430, 109 bytes (`ret 4`).
// Label: the catalog's "CModeJackOfBladesScream::SetSwordObject" is a byte-twin propagation; the temporary's vtable
// 0x0123E7D8 (CIntelligentPointer<CThingCreatureBase>) and the byte-packed offsets +0xa1 / +0x89 are
// CModeScorpionKingTailPlunge's PTarget and TargetPos (Ego_r.pdb), so the name is descriptive.
// Callees: CBaseIntelligentPointer: ctor 0x00A01B10, SetPItem 0x00A01B90, GetPItem 0x00A01B50, ~ 0x00A01C10;
// CThing::GetPos @ 0x004C73D0.
// Shape: as 0x008D7370 (temporary + inline operator= with the item in a local, position copied word by word), members under `#pragma pack(1)`.
// Naming (NF491 sr491): self ?SetTarget@CModeScorpionKingTailPlunge@NCreatureMode@@QAEXPAVCThingCreatureBase@@@Z -> ?SetTarget@CModeScorpionKingTailPlunge@NCreatureMode@@QAEXAAVCThingCreatureBase@@@Z (ptr2ref p0; SELF_EDIT_CLASSES signature_unique: the one PDB overload)
// Class (account C, 2026-12-24): the shared engine/NCreatureMode_CModeScorpionKingTailPlunge.h and the shared CThing, CIntelligentPointer in place of the local copies.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/NCreatureMode_CModeScorpionKingTailPlunge.h"
void NCreatureMode::CModeScorpionKingTailPlunge::SetTarget(CThingCreatureBase& target)
{
    PTarget = CIntelligentPointer<CThingCreatureBase>(&target);
    TargetPos = PTarget->GetPos();
}
