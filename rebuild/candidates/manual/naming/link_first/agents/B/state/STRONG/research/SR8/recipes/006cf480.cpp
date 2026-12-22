// Leaf: ?InitWifeAtEndOfMarriageFrescoEndFadeIn@CTCWife@@QAEXXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CTHING_HASBASEDEF
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTCWIFE
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_BRIBE
#define FABLE_RETAIL_CTCHEROSTATS_ADDMONEY
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CWifeDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCWife.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCHeroStats.h"

void CTCWife::InitWifeAtEndOfMarriageFrescoEndFadeIn()
{
    CDefPointer<const CWifeDef> def;
    if (ParentThing->HasBaseDef()) {
        if (ParentThing->PeekBaseDef().GetSubDef(&def) && def->Dowry > 0) {
            CThingPlayerCreature* hero = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
            if (hero && !hero->IsDead()) {
                CTCHeroStats* stats;
                if (hero->GetTC(&stats))
                    stats->AddMoney(def->Dowry, true);
            }
        }
    }
}
