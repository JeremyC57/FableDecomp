#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <list>
#include "engine/EMarriageState.h"
#include "engine/EAIAction.h"
static void check(bool value) { if (!value) std::exit(1); }
enum ETCInterfaceType { TCI_VILLAGE_MEMBER, TCI_HERO_STATS };
namespace NSpeechGainManager { enum { DIALOGUE_LAYER_MIDGROUND=1 }; }
class CCharString { public:
    char text[128];
    CCharString(const char* value, long length) { check(length==-1); std::strcpy(text,value); }
    CCharString& operator+=(const char* suffix) { std::strcat(text,suffix); return *this; }
};
class CTCVillage { public:};
class CTCVillageMember { public: CTCVillage* village; CTCVillage* GetPVillage() const { return village; } };
class CThingAICreature { public:
    CTCVillageMember* member; bool dead; unsigned long id;
    bool PeekTC(ETCInterfaceType key, const CTCVillageMember** out) const {
        check(key==TCI_VILLAGE_MEMBER); *out=member; return member!=0;
    }
    unsigned long GetUniqueID() const { return id; }
};
static bool IS_THING_ALIVE(const CThingAICreature* wife) { return wife && !wife->dead; }
class CHeroMarriageInfo { public: EMarriageState State; };
class CTCHeroStats { public:
    std::list<const CThingAICreature*> spouses;
    EMarriageState state;
    void GetWivesInMarriageState(std::list<const CThingAICreature*>& out, EMarriageState filter) const {
        check(filter==MARRIAGE_NONE); out=spouses;
    }
    bool PeekMarriageInfo(unsigned long id, CHeroMarriageInfo& out) const {
        check(id==3 || id==4); out.State=id==3?MARRIAGE_GOOD:state; return id==4;
    }
};
struct Hero { CTCHeroStats* stats; bool PeekTC(ETCInterfaceType key, const CTCHeroStats** out) const {
    check(key==TCI_HERO_STATS); *out=stats; return stats!=0;
} };
class CSoundPair { public:};
class CCreatureAction_PlayAnimation { public:
    CCreatureAction_PlayAnimation(const CThingAICreature&, const char* name, const CSoundPair&, bool a,bool b,bool c,long x,long y) {
        check(!std::strcmp(name,"ST_OPINION_NEUTRAL_POINTING_CALLING_FRIEND") && !a && b && !c && !x && !y);
    }
};
class CTCTalk { public: int talking, queries; bool IsTalking() { return queries++ < talking; } };
class CAIStateGroup_OpinionReactionRoot { public:
    CThingAICreature creature; Hero* ThingReactingTo; CTCTalk* PTCTalk;
    bool face; EAIActionReturn speech, animation, idle; int faces, spoken, animations, idles;
    const char* expected;
    CThingAICreature& GetCreature() { return creature; }
    bool TurnToFace() { ++faces; return face; }
    EAIActionReturn WaitForTextToLoadThenSpeak(const CCharString& group, int layer) {
        ++spoken; check(layer==1 && !std::strcmp(group.text,expected)); return speech;
    }
    EAIActionReturn AIAction_PerformActionTargetFaceAndWait(const CCreatureAction_PlayAnimation&, Hero* hero, bool flag) {
        check(hero==ThingReactingTo && !flag); ++animations; return animation;
    }
    EAIActionReturn AIAction_DoNothing() { ++idles; check(idles<6); return idle; }
    bool MarriageCommentUpdate();
};
bool CAIStateGroup_OpinionReactionRoot::MarriageCommentUpdate()
{
    EMarriageState state = MARRIAGE_NONE;
    const CTCVillageMember* ptc_villmem;
    if (GetCreature().PeekTC(TCI_VILLAGE_MEMBER, &ptc_villmem)) {
        CTCVillage* ptc_village = ptc_villmem->GetPVillage();
        const CTCHeroStats* ptc_hero_stats;
        if (ptc_village && ThingReactingTo->PeekTC(TCI_HERO_STATS, &ptc_hero_stats)) {
            std::list<const CThingAICreature*> wives;
            ptc_hero_stats->GetWivesInMarriageState(wives, MARRIAGE_NONE);
            std::list<const CThingAICreature*>::const_iterator it = wives.begin(), end_it = wives.end();
            for (; it != end_it; ++it) {
                if (IS_THING_ALIVE(*it) && (*it)->PeekTC(TCI_VILLAGE_MEMBER, &ptc_villmem) && ptc_villmem->GetPVillage() == ptc_village) {
                    CHeroMarriageInfo info;
                    if (ptc_hero_stats->PeekMarriageInfo((*it)->GetUniqueID(), info))
                        state = info.State;
                }
            }
        }
    }
    if (state == MARRIAGE_NONE)
        return false;
    if (!TurnToFace())
        return false;
    CCharString group_name("TEXT_AI_OPINION_ACT_MARRIAGE_", -1);
    switch (state) {
    case MARRIAGE_JUST_MARRIED: group_name += "JUSTMARRIED"; break;
    case MARRIAGE_GOOD: group_name += "GOOD"; break;
    case MARRIAGE_BAD: group_name += "BAD"; break;
    case MARRIAGE_HAD_CHILDREN: group_name += "HADCHILDREN"; break;
    case MARRIAGE_DIVORCED: group_name += "DIVORCED"; break;
    }
    group_name += "_ABOUT_HERO";
    if (WaitForTextToLoadThenSpeak(group_name, NSpeechGainManager::DIALOGUE_LAYER_MIDGROUND) != AI_ACTION_FINISHED)
        return false;
    EAIActionReturn ret = AI_ACTION_FAILED;
    if (AIAction_PerformActionTargetFaceAndWait(CCreatureAction_PlayAnimation(GetCreature(), "ST_OPINION_NEUTRAL_POINTING_CALLING_FRIEND",
            CSoundPair(), false, true, false, 0, 0), ThingReactingTo, false) == AI_ACTION_FINISHED) {
        do {
            ret = AIAction_DoNothing();
        } while (ret == AI_ACTION_IN_PROGRESS && PTCTalk->IsTalking());
    }
    return ret == AI_ACTION_IN_PROGRESS || ret == AI_ACTION_FINISHED;
}
int main() {
    const char* names[]={"","JUSTMARRIED","BAD","GOOD","HADCHILDREN","DIVORCED","",""};
    for (int stage=0;stage<9;++stage) for (int state=0;state<8;++state) {
        CTCVillage village, other;
        CTCVillageMember me = {stage==1?0:&village}, here = {&village}, elsewhere = {&other};
        CThingAICreature dead={&here,true,0}, detached={0,false,1}, remote={&elsewhere,false,2};
        CThingAICreature missing={&here,false,3}, married={&here,false,4};
        CTCHeroStats stats; stats.state=static_cast<EMarriageState>(state);
        stats.spouses.push_back(0); stats.spouses.push_back(&dead); stats.spouses.push_back(&detached);
        stats.spouses.push_back(&remote); stats.spouses.push_back(&missing); stats.spouses.push_back(&married);
        Hero hero={stage==2?0:&stats}; CTCTalk talk={2,0};
        char expected[128]; std::sprintf(expected,"TEXT_AI_OPINION_ACT_MARRIAGE_%s_ABOUT_HERO",names[state]);
        CAIStateGroup_OpinionReactionRoot ai={{stage==0?0:&me,false,10},&hero,&talk,stage!=3,
            stage==4?AI_ACTION_FAILED:AI_ACTION_FINISHED,stage==5?AI_ACTION_IN_PROGRESS:AI_ACTION_FINISHED,
            stage==6?AI_ACTION_FAILED:(stage==7?AI_ACTION_IN_PROGRESS:AI_ACTION_FINISHED),0,0,0,0,expected};
        const bool result=ai.MarriageCommentUpdate();
        bool hasState=state!=0 && stage>=3;
        check(result==(hasState && stage>=7));
        check(ai.faces==(hasState?1:0));
        check(ai.spoken==(hasState && stage>=4?1:0));
        check(ai.animations==(hasState && stage>=5?1:0));
        check(ai.idles==(hasState && stage>=6?(stage==7?3:1):0));
        check(talk.queries==(hasState && stage==7?3:0));
    }
    std::puts("00985a60_TEST PASS");
    return 0;
}