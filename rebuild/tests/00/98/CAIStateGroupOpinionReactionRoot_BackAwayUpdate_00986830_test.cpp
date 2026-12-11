#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
#include "engine/EAIAction.h"
static void check(bool value) { if (!value) std::exit(1); }
class C3DVector { public:
    float x,y,z;
    C3DVector(float a=0,float b=0,float c=0):x(a),y(b),z(c) {}
    const C3DVector operator-(const C3DVector& v) const { return C3DVector(x-v.x,y-v.y,z-v.z); }
    float GetMagnitude() const { return static_cast<float>(std::sqrt(x*x+y*y+z*z)); }
    C3DVector& Normalise() { float d=GetMagnitude(); if (d) { x/=d;y/=d;z/=d; } return *this; }
};
namespace NSpeechGainManager { enum {DIALOGUE_LAYER_BACKGROUND=0}; }
class CTCCreatureNavigation { public:
    bool possible; mutable int calls;
    bool GetNearbyDirectedPosition(const C3DVector& start,float distance,const C3DVector& dir,float angle,C3DVector& ret_pos) const {
        ++calls; check(start.x==1 && start.y==2 && start.z==3 && distance==1 && dir.x==-1 && dir.y==0 && dir.z==0);
        check(std::fabs(angle-10.0f/360.0f)<1e-7f);ret_pos=C3DVector(0,2,3);return possible;
    }
};
class CThing { public:
    C3DVector pos; unsigned long flags;
    const C3DVector& GetPos() const { return pos; }
    unsigned long GetTypeFlags() const { return flags; }
};
class CThingCreatureBase : public CThing { public:
    CTCCreatureNavigation* nav;
    void GetTC(const CTCCreatureNavigation** n) { *n=nav; }
};
struct ThingPointer { CThing* ptr; CThing* operator->() const {return ptr;} CThing* Get() const {return ptr;} };
template<class T,class U> U GFDebugPDynamicCast(T p,U) { return static_cast<U>(p); }
class CSoundPair { public:};
class CCreatureAction_PlayCombatAnimation { public:
    CThingCreatureBase* target;
    CCreatureAction_PlayCombatAnimation(CThingCreatureBase&, CThingCreatureBase& t,const char* name,bool b):target(&t) { verify(name,b); }
    CCreatureAction_PlayCombatAnimation(CThingCreatureBase&,const char* name,bool b):target(0) { verify(name,b); }
    void verify(const char* name,bool b) { check(b && !std::strcmp(name,"ST_OPINION_FEAR_WALK_EDGING_BACKWARDS")); }
};
class CCreatureAction_PlayAnimation { public:
    CCreatureAction_PlayAnimation(CThingCreatureBase&,const char* name,const CSoundPair&,bool a,bool b,bool c,long d,long e) {
        check(!std::strcmp(name,"ST_OPINION_FEAR_REACTION_SHRINKING_AWAY") && !a && b && !c && !d && !e);
    }
};
class CAIStateGroup_OpinionReactionRoot { public:
    CThingCreatureBase* self; ThingPointer ThingReactingTo; bool face;
    EAIActionReturn speech,action; int faces,speeches,combat,fallback;
    CThingCreatureBase& GetCreature() {return *self;}
    bool TurnToFace() {++faces;return face;}
    EAIActionReturn WaitForTextToLoadThenSpeak(const char* name,int layer) {
        check(!std::strcmp(name,"TEXT_AI_OPINION_ACT_BACKING_AWAY_IN_FEAR_TO_HERO") && layer==0);++speeches;return speech;
    }
    EAIActionReturn AIAction_PerformActionAndWait(const CCreatureAction_PlayCombatAnimation& act,bool flag) {
        check(!flag && act.target==(ThingReactingTo->flags&8?ThingReactingTo.ptr:0));++combat;return action;
    }
    EAIActionReturn AIAction_PerformActionTargetFaceAndWait(const CCreatureAction_PlayAnimation&,ThingPointer target,bool flag) {
        check(!flag && target.ptr==ThingReactingTo.ptr);++fallback;return action;
    }
    bool BackAwayUpdate();
};
bool CAIStateGroup_OpinionReactionRoot::BackAwayUpdate()
{
    if ((ThingReactingTo->GetPos() - GetCreature().GetPos()).GetMagnitude() < 5.0f) {
        if (!TurnToFace())
            return false;
        if (WaitForTextToLoadThenSpeak("TEXT_AI_OPINION_ACT_BACKING_AWAY_IN_FEAR_TO_HERO",
                NSpeechGainManager::DIALOGUE_LAYER_BACKGROUND) != AI_ACTION_FINISHED)
            return false;
        const CTCCreatureNavigation* ptc_nav;
        GetCreature().GetTC(&ptc_nav);
        C3DVector ret_pos;
        const float DISTANCE_TO_CHECK_BEHIND = 1.0f;
        if (ptc_nav->GetNearbyDirectedPosition(GetCreature().GetPos(), DISTANCE_TO_CHECK_BEHIND,
                C3DVector(GetCreature().GetPos() - ThingReactingTo->GetPos()).Normalise(), (float)(10.0 / 360.0), ret_pos)) {
            if (ThingReactingTo->GetTypeFlags() & 8) {
                CThingCreatureBase* ptarget_creature = GFDebugPDynamicCast(ThingReactingTo.Get(), (CThingCreatureBase*)0);
                return AIAction_PerformActionAndWait(CCreatureAction_PlayCombatAnimation(GetCreature(), *ptarget_creature,
                    "ST_OPINION_FEAR_WALK_EDGING_BACKWARDS", true), false) == AI_ACTION_FINISHED;
            }
            return AIAction_PerformActionAndWait(CCreatureAction_PlayCombatAnimation(GetCreature(), "ST_OPINION_FEAR_WALK_EDGING_BACKWARDS", true),
                false) == AI_ACTION_FINISHED;
        }
        return AIAction_PerformActionTargetFaceAndWait(CCreatureAction_PlayAnimation(GetCreature(), "ST_OPINION_FEAR_REACTION_SHRINKING_AWAY",
            CSoundPair(), false, true, false, 0, 0), ThingReactingTo, false) == AI_ACTION_FINISHED;
    }
    return true;
}
int main() {
    for(int distance=4;distance<=6;++distance)
        for(int mask=0;mask<32;++mask) {
            CTCCreatureNavigation nav={(mask&4)!=0,0};
            CThingCreatureBase self,target;
            self.pos=C3DVector(1,2,3);self.nav=&nav;target.pos=C3DVector(1.0f+distance,2,3);target.flags=(mask&8)?8:0;
            CAIStateGroup_OpinionReactionRoot ai={&self,{&target},(mask&1)!=0,
                (mask&2)?AI_ACTION_FINISHED:AI_ACTION_IN_PROGRESS,(mask&16)?AI_ACTION_FINISHED:AI_ACTION_FAILED,0,0,0,0};
            bool result=ai.BackAwayUpdate();bool near=distance<5;bool attempts=near && (mask&3)==3;
            check(result==(!near || (attempts && (mask&16)!=0)));
            check(ai.faces==(near?1:0) && ai.speeches==(near && (mask&1)?1:0));
            check(nav.calls==(attempts?1:0));
            check(ai.combat==(attempts && (mask&4)?1:0) && ai.fallback==(attempts && !(mask&4)?1:0));
        }
    std::puts("00986830_TEST PASS");
    return 0;
}