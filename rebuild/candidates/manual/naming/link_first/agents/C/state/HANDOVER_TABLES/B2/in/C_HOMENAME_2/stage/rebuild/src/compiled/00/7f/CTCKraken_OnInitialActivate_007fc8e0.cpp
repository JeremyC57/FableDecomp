// CTCKraken::OnInitialActivate() -- finds the boss component and the kraken's definition, the centre marker, clears the state of the attack, enters the boss's phase; the kraken cannot be
//   targeted and leaves no experience orbs
// Leaf: ?OnInitialActivate@CTCKraken@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007FC8E0, 230 bytes, class table 0x01241B94 slot 6.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CDefClassBase::GetSubDef<CKrakenDef> 0x007FCD50, GetCentreMarker 0x007FBC90, list::clear 0x004B8050, CTCBoss::GetBossPhase 0x007AED10, SetPhase 0x007FC820.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_LEAVEORBS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CTCTARGETED
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CThingPhysical.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CTCBoss.h"
#include "engine/CTCKraken.h"
#include "engine/CTCTargeted.h"

void CTCKraken::OnInitialActivate()
{
    GetParentThing().GetTC(&PTCBoss);
    GetParentThing().GetPBaseDef()->GetSubDef(&PKrakenDef);
    GetCentreMarker();
    ExplosionList.clear();
    AttackingTentacleIterator = Tentacles.end();
    KillBeamCounter = 0;
    TentacleReadyToStrike = false;
    ReturnHeadToWater = false;
    SetPhase((EKrakenBossPhase)PTCBoss->GetBossPhase());
    CTCTargeted* targeted;
    GetParentThing().GetTC(&targeted);
    targeted->SetTargetable(false);
    static_cast<CThingCreatureBase&>(GetParentThing()).SetLeaveExperienceOrbsOverride(false);
}
