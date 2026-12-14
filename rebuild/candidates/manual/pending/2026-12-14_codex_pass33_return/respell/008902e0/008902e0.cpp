// Leaf: ?GiveHeroObject@CGameScriptInterface@@UBEXABVCCharString@@J_N@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_CREATEANDADD
#define FABLE_RETAIL_PLAYER
#include "stlport/fable_containers.h"
#include "engine/fable_nscript_forward.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"

class CSuspendableProcessMicrothread;
extern CSuspendableProcessMicrothread* g_pScriptRunner;

void CGameScriptInterface::GiveHeroObject(const CCharString& name, long slot, bool silent) const
{
    long index = DefinitionManager->GetDefGlobalIndexFromName(name);
    if (index <= 0)
        return;
    CThingPlayerCreature* hero = PlayerManager->GetMainPlayer().GetPControlledCreature();
    if (!hero || hero->IsDead())
        return;
    hero->CreateAndAddObjectToInventory(index, slot, silent, "");
    if (!silent && g_pScriptRunner) {
        const_cast<CGameScriptInterface*>(this)->NewScriptFrame();
        const_cast<CGameScriptInterface*>(this)->NewScriptFrame();
    }
}
