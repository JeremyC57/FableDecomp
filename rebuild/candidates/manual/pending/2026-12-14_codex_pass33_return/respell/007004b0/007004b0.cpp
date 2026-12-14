// Leaf: ??0COpinionReactionManager@@QAE@ABVCWorld@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_OPINION_SELECTION_PASS30
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_NOINSTANTIATED
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_PEEKDEFINITIONMANAGER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#define FABLE_RETAIL_COPINIONREACTIONMANAGER_CTOR
#define FABLE_RETAIL_COPINIONREACTIONMANAGER_DTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/CDataOutputStream.h"
#include "engine/CDefString.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/EOpinionDeedType.h"
#include "engine/COpinionReactionManagerDef.h"
class CTCCreatureOpinionOfHero; class COpinionSet; class CTCOpinionSource;
#include "engine/COpinionReactionManager.h"
#include "engine/CWorld.h"

namespace {
CCharString REACTION_MANAGER_DEF_INSTANTIATION_NAME("OPINION_REACTION_MANAGER_INSTANCE");
}

COpinionReactionManager::COpinionReactionManager(const CWorld& world)
    : World(const_cast<CWorld*>(&world))
{
    World->PeekDefinitionManager().GetDef(REACTION_MANAGER_DEF_INSTANTIATION_NAME, &PDef);
    typedef std::map<EOpinionReactionType,bool> Flags;
    for (int i = 0; i < OPINION_REACTION_TYPE_LAST; ++i) {
        EOpinionReactionType kind = static_cast<EOpinionReactionType>(i);
        std::map<EOpinionReactionType,EOpinionAttitudeType>::const_iterator attitude = PDef->AttitudeCondition.find(kind);
        AttitudeCondition[i] = attitude != PDef->AttitudeCondition.end() ? attitude->second : OPINION_ATTITUDE_TYPE_LAST;
        std::map<EOpinionReactionType,EOpinionTargetingConditionType>::const_iterator target = PDef->TargetingCondition.find(kind);
        if (target != PDef->TargetingCondition.end())
            TargetingCondition[i] = target->second;
        else
            TargetingCondition[i] = OPINION_TARGETING_CONDITION_TYPE_NONE;

        std::map<EOpinionReactionType,float>::const_iterator delay = PDef->PreReactionDelay.find(kind);
        PreReactionDelaySeconds[i] = static_cast<long>(delay != PDef->PreReactionDelay.end() ? delay->second : 0.0f);

        Flags::const_iterator flag = PDef->BlockFurtherReactions.find(kind);
        BlockFurtherReactionsFlags[i] = flag != PDef->BlockFurtherReactions.end() ? flag->second : false;
        flag = PDef->AllowSpeechOnNonPureAISpeaker.find(kind);
        AllowSpeechOnNonPureAISpeaker[i] = flag != PDef->AllowSpeechOnNonPureAISpeaker.end() ? flag->second : false;
        flag = PDef->AllowWhileCarrying.find(kind);
        AllowWhileCarrying[i] = flag != PDef->AllowWhileCarrying.end() ? flag->second : false;
        flag = PDef->AllowWhileFollowingPlayer.find(kind);
        AllowWhileFollowingPlayer[i] = flag != PDef->AllowWhileFollowingPlayer.end() ? flag->second : false;
        AttitudeMask[i] = i < OPINION_ATTITUDE_TYPE_LAST;
    }
    ReactionReenableFrame = 0;
    FurtherReactionsBlocked = false;
    for (int j = 0; j < OPINION_DEED_TYPE_LAST; ++j)
        DeedReactionSpeechPlaying[j] = 0;
}
