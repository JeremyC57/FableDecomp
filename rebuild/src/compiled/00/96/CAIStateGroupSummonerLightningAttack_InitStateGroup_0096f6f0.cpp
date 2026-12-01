// CAIStateGroup_SummonerLightningAttack::InitStateGroup(const CWorld&, CThingAICreature&) -- reset the timer and fetch the summoner sub-def
// Leaf: ?InitStateGroup@CAIStateGroup_SummonerLightningAttack@@UAEXABVCWorld@@AAVCThingAICreature@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0096F6F0, length 53 bytes (+ int3 padding), `ret 8` (the two reference arguments are unused).
// Callees: CDefClassBase::GetSubDef<CSummonerDef>(CDefPointer<const CSummonerDef>*) const @ 0x008CBFF0 on the creature's base def (the
//   CDefPointer<const CThingBaseDef> temporary GetPBaseDef returns: null-checked AddRef `inc [esi+4]`), the out pointer this class's PDef
//   (+0x1C); the temporary's release (`dec [esi+4] ; jne`, virtual slot 1 at zero).
// NF561 (2026-11-30, NF554-1 slot-named row, slot 13 of vftable 0x0128D2A0): onto engine/CAIStateGroup_SummonerLightningAttack.h
//   (FABLE_RETAIL_CAISTATEGROUP_SUMMONERLIGHTNINGATTACK_VIRTUAL_MODEL declares the public virtual InitStateGroup, slot 13) as the landed sibling GetStateGroupType
//   row; Ego_r.pdb / FableWin.pdb ?InitStateGroup@CAIStateGroup_SummonerLightningAttack@@UAEXABVCWorld@@AAVCThingAICreature@@@Z. Second check (NF542-2): the Ego_r
//   twin 0x00994450 calls GetSubDef<CSummonerDef> then the release's virtual (`ret 8`), FableWin's 0x02C6D230 GetCreature, GetPBaseDef, operator->,
//   GetSubDef<CSummonerDef>, the CDefPointer destructor. The header keeps PDef as its opaque Object word (PDef_Object), reached by a cast.
//   Was the row-local ?InitStateGroup@CAIStateGroup_SummonerLightningAttack@@UAEXAAVCAIBrain@@AAVCThingAICreature@@@Z.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CAISTATEGROUP_SUMMONERLIGHTNINGATTACK_VIRTUAL_MODEL
#include "fable_string.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBaseDef.h"
#include "engine/CAIStateGroup_SummonerLightningAttack.h"
#include "engine/CAIBrain.h"

class CSummonerDef;

void CAIStateGroup_SummonerLightningAttack::InitStateGroup(const CWorld&, CThingAICreature&)
{
    NextFrameForPreemptiveUse = -1;
    GetCreature().GetPBaseDef()->GetSubDef((CDefPointer<const CSummonerDef>*)&PDef_Object);
}
