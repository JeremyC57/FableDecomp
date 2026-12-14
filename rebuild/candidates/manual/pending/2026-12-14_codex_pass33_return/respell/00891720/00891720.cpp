// Leaf: ?ChangeHeroHealthBy@CGameScriptInterface@@UBEXM_N0@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_DIE
#define FABLE_RETAIL_CPLAYERGUI
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CScriptThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_Die.h"
#include "engine/CPlayerGui.h"

extern const float DELTA_NOTIONAL_ZERO;

void CGameScriptInterface::ChangeHeroHealthBy(float amount, bool fromHit, bool showDamage) const
{
    CPlayer* player = &PlayerManager->GetMainPlayer();
    if (!player)
        return;
    CThingPlayerCreature* hero = player->PlayerCharacter.Get();
    if (!hero || hero->IsDead())
        return;
    hero->ModifyHealth(amount, fromHit);
    if (fromHit && hero->GetHealth() < DELTA_NOTIONAL_ZERO)
        hero->SetCurrentAction(CCreatureAction_Die(*hero, false));
    if (showDamage && amount < 0.0f)
        CPlayerGui::Get().AddDamageChange(-amount, true);
}
