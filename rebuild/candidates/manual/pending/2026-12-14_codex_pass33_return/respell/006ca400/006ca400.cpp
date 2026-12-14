// Leaf: ?SetTitle@CTCHero@@QAEXJ@Z
// Flags: /O2 /Oy /W3
// CTCHero assigns the sub-definition for this title, or clears both cached fields on lookup failure.
#define FABLE_RETAIL_CDEFPOINTER_RESET
#define FABLE_RETAIL_HERO_TITLE_ASSIGN_PASS33
#define FABLE_RETAIL_GREETING_PASS23
#define FABLE_RETAIL_CTCHERO_GETTITLE
#define FABLE_RETAIL_CHEROTITLEDEF
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCENEMY_ISENEMYOF_PASS30
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_OPINIONREACTIONMANAGER
#define FABLE_RETAIL_COPINIONREACTIONMANAGER_ATTACHOPINIONSOURCE
#include "fable_compiler.h"
#include "engine/fable_nscript_forward.h"
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CDefClassBase.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CThing.h"
#include "engine/CHeroTitleDef.h"
#include "engine/CTCHero.h"
#include "engine/CWorld.h"
#include "engine/COpinionReactionManager.h"

void CTCHero::SetTitle(long titleObjectDef)
{
    CDefPointer<const CDefClassBase> def = GetDefinitionManager().GetPDefFromGlobalIndex(titleObjectDef);
    if (!def.IsNull() && def->GetSubDef(&PHeroTitleSubDef)) {
        Title = PHeroTitleSubDef->Title;
        HeroTitleObjectDef = titleObjectDef;
        if (Title != 0 && GetParentThing().GetType() != 2 && !GetParentThing().HasTC(TCI_OPINION_SOURCE)) {
            CTCOpinionSource* source;
            CCharString name("OPINION_SOURCE_RIVAL_HERO_TITLE", -1);
            CThing& thing = GetParentThing();
            CWorld& world = GetWorld();
            world.GetOpinionReactionManager().AttachOpinionSource(thing, name, &source);
        }
    } else {
        Title = static_cast<EHeroTitle>(0);
        PHeroTitleSubDef.Reset(0);
        HeroTitleObjectDef = 0;
    }
}
