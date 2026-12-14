// Leaf: ?EnterCrowdState@CTCCreatureGroupBoastingCrowd@@AAEXW4EBoastingCrowdState@1@@Z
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

void CTCCreatureGroupBoastingCrowd::EnterCrowdState(EBoastingCrowdState state)
{
    if (CrowdState == state || CrowdState == EBCS_HERO_ATTACKED_CROWD)
        return;
    if (HeroOpinionSourcesPushed > 0) {
        COpinionReactionManager& manager = GetWorld().GetOpinionReactionManager();
        manager.ClearOpinionSource(*PHero.Get(), true);
        --HeroOpinionSourcesPushed;
    }
    if (CurrentOpinionDeedHandle != -1) {
        CTCHeroOpinionDeedLog* log;
        if (PHero.Get() && !PHero.Get()->IsDead() && PHero.Get()->GetTC(TCI_HERO_OPINION_DEED_LOG, &log))
            log->RemoveDeedStillSearchingForWitnesses(CurrentOpinionDeedHandle);
        CurrentOpinionDeedHandle = -1;
    }
    CCharString sourceName("");
    EOpinionDeedType deedType = OPINION_DEED_TYPE_NONE;
    switch (state) {
    case EBCS_OFFLINE:
        GetParentThing().Kill(true);
        break;
    case EBCS_ANTICIPATION:
        sourceName = "OPINION_SOURCE_HERO_BOASTING_ANTICIPATION";
        deedType = OPINION_DEED_TYPE_BOAST_ANTICIPATION;
        break;
    case EBCS_ENCOURAGEMENT_TO_FIRST:
        sourceName = "OPINION_SOURCE_HERO_BOASTING_ENCOURAGEMENT";
        deedType = OPINION_DEED_TYPE_BOAST_ENCOURAGE_FIRST;
        break;
    case EBCS_ENCOURAGEMENT_TO_MIDDLE:
        sourceName = "OPINION_SOURCE_HERO_BOASTING_ENCOURAGEMENT";
        deedType = OPINION_DEED_TYPE_BOAST_ENCOURAGE_MIDDLE;
        break;
    case EBCS_ENCOURAGEMENT_TO_FINAL:
        sourceName = "OPINION_SOURCE_HERO_BOASTING_ENCOURAGEMENT";
        deedType = OPINION_DEED_TYPE_BOAST_ENCOURAGE_FINAL;
        break;
    case EBCS_POST_BOAST_GOOD:
        sourceName = "OPINION_SOURCE_HERO_BOASTING_POST_BOAST_GOOD";
        break;
    case EBCS_POST_BOAST_EVIL:
        sourceName = "OPINION_SOURCE_HERO_BOASTING_POST_BOAST_EVIL";
        break;
    case EBCS_WELL_WISHES:
        sourceName = "OPINION_SOURCE_HERO_BOASTING_WELL_WISHES";
        deedType = OPINION_DEED_TYPE_BOAST_WELL_WISHES;
        break;
    case EBCS_ILL_WISHES:
        sourceName = "OPINION_SOURCE_HERO_BOASTING_ILL_WISHES";
        break;
    case EBCS_ANNOYED_NO_BOASTING:
        sourceName = "OPINION_SOURCE_HERO_BOASTING_ANNOYED_NO_BOASTING";
        deedType = OPINION_DEED_TYPE_BOAST_ANNOYED_NO_BOASTING;
        break;
    case EBCS_HERO_ATTACKED_CROWD:
        sourceName = "OPINION_SOURCE_HERO_BOASTING_HERO_ATTACKED_CROWD";
        break;
    }
    if (sourceName != "") {
        COpinionReactionManager& manager = GetWorld().GetOpinionReactionManager();
        CTCOpinionSource* attached;
        if (manager.AttachOpinionSource(*PHero.Get(), sourceName, &attached))
            ++HeroOpinionSourcesPushed;
    }
    if (deedType != OPINION_DEED_TYPE_NONE) {
        CTCHeroOpinionDeedLog* log;
        if (PHero.Get() && !PHero.Get()->IsDead() && PHero.Get()->GetTC(TCI_HERO_OPINION_DEED_LOG, &log))
            CurrentOpinionDeedHandle = log->PostDeed(deedType, PHero.Get()->GetPos(),
                0, 0, OPINION_POST_DEED_TYPE_WITNESSES, false, true, 0, false, 0);
    }
    CrowdState = state;
}
