// Leaf: ?OnActivate@CAIStateGroup_GameMaster@@MAEXXZ
// Retail: Fable.exe @ 0x0094C7B0 (mov eax,[ecx+4] ; mov edx,[eax+0x18] ; mov al,[edx+0x1c9] ; and al,1 ; mov [ecx+0xac],al ; ret):
//   WasAllowedToFollowPlayer = GetCreature().IsAllowedToFollowHero() -- PBrain (+0x04) -> CAIBrain::Creature (+0x18) -> bit 0 of +0x1C9
//   (CThingAICreature::AllowedToFollowHero:1, engine/CThingAICreature.h). Ego_r.pdb + FableWin.pdb spelling, retail vftable 0x0128BFC4 slot 2.
// Port (agent BEH11, T3 beh9rs1-R522-7): rs1 had given the row-local pad struct a vptr (R522-7: a port, not a rename). The row now takes the class
//   from the new shared header engine/CAIStateGroup_GameMaster.h (on engine/CAIStateGroup_GoToPub.h's retail branch; Ego_r.pdb members), the
//   inline accessors from the existing opt-ins (CAIStateGroupBase _GETCREATURE: FableWin ?GetCreature@CAIStateGroupBase@@IBEAAVCThingAICreature@@XZ;
//   CAIBrain _GETCREATURE: FableWin ?GetCreature@CAIBrain@@QBEAAVCThingAICreature@@XZ; CThingAICreature _IS_ALLOWED_TO_FOLLOW), as the landed
//   0x0092D6F0 / 0x006D4E60 use them; the row-local pad structs are gone.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_IS_ALLOWED_TO_FOLLOW
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_GameMaster.h"
void CAIStateGroup_GameMaster::OnActivate()
{
    WasAllowedToFollowPlayer = GetCreature().IsAllowedToFollowHero();
}
