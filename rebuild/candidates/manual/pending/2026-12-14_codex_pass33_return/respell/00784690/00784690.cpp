// Leaf: ?OnHeroEnterBoastingArea@CTCCreatureGroupBoastingCrowd@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CROWD_STATE_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBOASTINGCROWDCONTROL
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_PODIUM
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCENEMY_ISENEMYOF_PASS30
#define FABLE_RETAIL_CWORLD_OPINIONREACTIONMANAGER
#define FABLE_RETAIL_COPINIONREACTIONMANAGER_ATTACHOPINIONSOURCE
#define FABLE_RETAIL_BERSERK_CLEANUP_PASS29
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG
#define FABLE_RETAIL_DEED_FRAME_PASS29
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/EOpinionPostDeedType.h"
#include "engine/CTCHeroOpinionDeedLog.h"
#include "engine/COpinionReactionManager.h"
#include "engine/CTCCreatureGroupBoastingCrowd.h"

void CTCCreatureGroupBoastingCrowd::OnHeroEnterBoastingArea()
{
    if (!CQuestManager::Get().GetBoasts().empty())
        EnterCrowdState(CurrentEncouragementState);
}
