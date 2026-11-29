#define FABLE_RETAIL_CTCTHINGOWNER_CTOR_PASS23
#define FABLE_RETAIL_CTCDOOR_CTOR
#define FABLE_RETAIL_STLP_BITSET_INDEX
#define FABLE_RETAIL_MINION_CRIMINAL_NATIVE_CTOR_PASS31
// CAIStateGroup_MinionReactToCriminal::Update responds to perceived crime, house locks and the creature’s options for leaving or seeking shelter.
// Grade: MATCH, 3863 native bytes and 1167 instructions against the corrected retail extent.
// Leaf: ?Update@CAIStateGroup_MinionReactToCriminal@@UAEXXZ
// Flags: none
// Inferred: the original FableWin loop preamble has the empty false arm of the VC7 for-scope workaround.
// Restrict its spelling to legacy MSVC. All named locals and component queries follow the same-TU debug procedure.
// Retail: Fable.exe 0x00931390, 3863 bytes.

#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#define FABLE_RETAIL_MINION_HEAP_ORIGINAL_ABI_PASS31
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_STLP_PARTIAL_SORT_BODY
#define FABLE_RETAIL_STLP_PARTIAL_SORT_INLINE_MAKE_HEAP
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_MAKE_HEAP_BODY
#define FABLE_RETAIL_STLP_POP_HEAP_AUX_PASS22
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#define FABLE_RETAIL_MINION_SORT_POINTER_TRAITS_PASS31
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#define FABLE_RETAIL_STLP_UNGUARDED_INSERTION_SORT_AUX_BODY
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#define FABLE_RETAIL_CTCCREATURENAVIGATION
#define FABLE_RETAIL_CTCCREATURENAVIGATION_NAVIGABLE
#define FABLE_RETAIL_CTCPHYSICSBASE_STATTYPE
#define FABLE_RETAIL_CTCDOOR
#define FABLE_RETAIL_CTCDOOR_VANDALISM
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHING_PEEKTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHINGFILTER_EXCLUSIVE_USE_PASS24
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTHINGBUILDING_LOCKSTATE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_INLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CTCTHINGOWNER
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_RADIUS_ACCESS
#define FABLE_RETAIL_CTCCREATURENAVIGATION_NEARBYDIRECTED
#define FABLE_RETAIL_CTCTALK
#define FABLE_RETAIL_CTCTALK_AISPEECHTEXT
#define FABLE_RETAIL_NCREATUREAI_AWARE_INDIRECTLY
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSPROXIMITY
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTIONTARGETFACE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOCRIMINAL
#define FABLE_RETAIL_MINION_CRIMINAL_UPDATE_PASS24
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION_IMPLICIT_DTOR
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#if defined(_MSC_VER) && _MSC_VER < 1400
#define for if (0) { } else for
#endif
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/ThingAlive.h"
#include "engine/CThingBuilding.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCThingOwner.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCVolumeContainmentTracker.h"
#include "engine/CTCCreatureNavigation.h"
#define FABLE_RETAIL_NSPEECHGAINMANAGER_ACTIVEDIALOGUEINFO
#include "engine/NSpeechGainManager.h"
#include "engine/CTCTalk.h"
#include "engine/CTCDoor.h"
#include "engine/CThingFilter_IsNotBeingExclusivelyUsed.h"
#include "engine/NCreatureAI.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/GFFloatRandom.h"
#include "engine/GFRandom.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureAction_PlayAnimation.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_MinionReactToCriminal.h"

bool FABLE_FASTCALL OrderByHeight2(const CThing* a, const CThing* b)
{
    return a->GetPos().Z < b->GetPos().Z;
}

void CAIStateGroup_MinionReactToCriminal::Update()
{
    if (!IsStillValid()) {
        Terminate();
        return;
    }
    EAIActionReturn ret = AI_ACTION_FAILED;
    do {
        if (!MeInsideHouse && IS_THING_ALIVE(PHome) && PHome->IsLocked()) {
            std::vector<const CThing*> doors;
            const CTCThingOwner* owner;
            if (PHome->PeekTC(&owner)) {
                const std::list<CIntelligentPointer<CThing> >& objects = owner->GetObjectList();
                for (std::list<CIntelligentPointer<CThing> >::const_iterator object_it = objects.begin(); object_it != objects.end(); ++object_it) {
                    CTCDoor* door;
                    if (IS_THING_ALIVE(*object_it) && (*object_it)->GetTC(&door))
                        doors.push_back((*object_it).Get());
                }
            }
            if (doors.size() != 0) {
                std::sort(doors.begin(), doors.end(), OrderByHeight2);
                bool nav_route_calculated;
                CIntelligentPointer<const CThing> door(doors[0]);
                do {
                    bool ret_bool;
                    if (CWorld::GetFrame() > FrameToNextSpeak) {
                        CTCTalk* ptc_talk;
                        if (GetCreature().GetTC(&ptc_talk) && !ptc_talk->IsTalking()) {
                            CTCTalk::ESpeechPlaybackResult esp_ret;
                            do
                                esp_ret = ptc_talk->PlayAISpeech("TEXT_AI_OPINION_ACT_SCREAM_TO_SELF", true, NSpeechGainManager::DIALOGUE_LAYER_BACKGROUND, false, true);
                            while (esp_ret == CTCTalk::SPEECH_PLAYBACK_FAILED_RETRY && AIAction_DoNothing() == AI_ACTION_IN_PROGRESS);
                            if (esp_ret == CTCTalk::SPEECH_PLAYBACK_FAILED_RETRY) {
                                Terminate();
                                return;
                            }
                        }
                        FrameToNextSpeak = (long)(CWorld::GetFrame() + (GFFloatRandom(10.0f, GetPWorldSeed()) + 5.0f) * CMainGameComponent::GetConstantFPS());
                    }
                    if (!IS_THING_ALIVE(door)) {
                        Terminate();
                        break;
                    }
                    ret = AIAction_MoveToThingProximity(ACTION_REPEAT_CALLBACK, door.Get(), 1.2f, ret_bool, AI_MOVEMENT_RUNNING, true, false, true, true, 0.0f);
                } while (ret == AI_ACTION_IN_PROGRESS && !HeroInsideHouse);
                if (ret == AI_ACTION_TERMINATE_PROCESS) {
                    Terminate();
                    return;
                }
                if (ret == AI_ACTION_FINISHED) {
                    OverrodeLocking = true;
                    PHome->SetOverrideAutomaticLocking(true);
                    PHome->LockAllDoors(false, true);
                }
            }
        }
        if (!MeInsideHouse && IS_THING_ALIVE(PHome) && !PHome->IsLocked()) {
            C3DVector home_pos;
            const CTCCreatureNavigation* ptc_nav;
            const CTCPhysicsBase* ptc_physics;
            PHome->PeekTC(&ptc_physics);
            GetCreature().PeekTC(&ptc_nav);
            if (ptc_nav->GetNearbyWanderPosition(PHome->GetPhysPos(), ptc_physics->Radius * 0.5f, home_pos, false) &&
                PHome->IsPointInside(home_pos) && ptc_nav->IsPosNavigable(home_pos)) {
                do {
                    bool ret_bool;
                    if (CWorld::GetFrame() > FrameToNextSpeak) {
                        CTCTalk* ptc_talk;
                        if (GetCreature().GetTC(&ptc_talk) && !ptc_talk->IsTalking()) {
                            CTCTalk::ESpeechPlaybackResult esp_ret;
                            do
                                esp_ret = ptc_talk->PlayAISpeech("TEXT_AI_OPINION_ACT_SCREAM_TO_SELF", true, NSpeechGainManager::DIALOGUE_LAYER_BACKGROUND, false, true);
                            while (esp_ret == CTCTalk::SPEECH_PLAYBACK_FAILED_RETRY && AIAction_DoNothing() == AI_ACTION_IN_PROGRESS);
                            if (esp_ret == CTCTalk::SPEECH_PLAYBACK_FAILED_RETRY) {
                                Terminate();
                                return;
                            }
                        }
                        FrameToNextSpeak = (long)(CWorld::GetFrame() + (GFFloatRandom(10.0f, GetPWorldSeed()) + 5.0f) * CMainGameComponent::GetConstantFPS());
                    }
                    ret = AIAction_MoveToPosProximity(ACTION_REPEAT_CALLBACK, home_pos, 1.0f, ret_bool, AI_MOVEMENT_RUNNING, true, true, true, 0, true, 0.0f);
                } while (ret == AI_ACTION_IN_PROGRESS && !HeroInsideHouse);
                if (ret == AI_ACTION_TERMINATE_PROCESS) {
                    Terminate();
                    return;
                }
            }
        }
        if (MeInsideHouse && !HeroInsideHouse && !GuardInsideHouse && IS_THING_ALIVE(PHome) && PHome->IsLockable() &&
            !PHome->IsLocked()) {
            CTCVolumeContainmentTracker* ptc_volume_containment_tracker = NULL;
            if (PHero->GetTC(&ptc_volume_containment_tracker)) {
                CThing* thing_in = ptc_volume_containment_tracker->GetPThingInside();
                if (thing_in != PHome.Get() && !PHome->IsLocked()) {
                    PHome->SetOverrideAutomaticLocking(true);
                    OverrodeLocking = true;
                    PHome->LockAllDoors(true, true);
                }
            }
            CIntelligentPointer<CThing> pmarker(0);
            CTCThingOwner* ptc_thing_owner = NULL;
            if (PHome->GetTC(&ptc_thing_owner)) {
                std::vector<CThing*> available_markers;
                long def_index = CGameDefinitionManager::Get().GetDefGlobalIndexFromName("GAZE_OUT_OF_BUILDING_MARKER");
                const std::list<CIntelligentPointer<CThing> >& objects = ptc_thing_owner->GetObjectList();
                CThingFilter_IsNotBeingExclusivelyUsed not_used;
                for (std::list<CIntelligentPointer<CThing> >::const_iterator it = objects.begin(); it != objects.end(); ++it) {
                    if (IS_THING_ALIVE(*it) && (*it)->GetDefGlobalIndex() == def_index &&
                        PHome->IsPointInside((*it)->GetPos()) && not_used(*(*it).Get())) {
                        available_markers.push_back((*it).Get());
                    }
                }
                if (!available_markers.empty()) {
                    pmarker = available_markers[GFRandom(available_markers.size(), GetPWorldSeed())];
                }
            }
            if (IS_THING_ALIVE(pmarker) && !HeroInsideHouse) {
                bool ret_bool;
                do
                    ret = AIAction_MoveToPos(ACTION_REPEAT_CALLBACK, pmarker->GetPos(), ret_bool, AI_MOVEMENT_RUNNING, true, true, 0, true, 0.0f);
                while (ret == AI_ACTION_IN_PROGRESS && !HeroInsideHouse);
                if (ret != AI_ACTION_FINISHED && !HeroInsideHouse) {
                    Terminate();
                    return;
                }
            }
            if (!HeroInsideHouse) {
                long FrameToStopLooking = (long)(CWorld::GetFrame() + (GFFloatRandom(3.0f, GetPWorldSeed()) + 2.0f) * CMainGameComponent::GetConstantFPS());
                do {
                    ret = AIAction_LookAtThing(ACTION_REPEAT_CALLBACK, PHero, 0x27, 0.0027777f);
                    if (ret != AI_ACTION_IN_PROGRESS && ret != AI_ACTION_FINISHED)
                        break;
                } while (CWorld::GetFrame() < FrameToStopLooking && !HeroInsideHouse);
                if (ret != AI_ACTION_FINISHED && CWorld::GetFrame() < FrameToStopLooking && !HeroInsideHouse) {
                    Terminate();
                    return;
                }
            }
        } else if (IS_THING_ALIVE(PHero) && NCreatureAI::IsAwareOfThingIndirectly(&GetCreature(), PHero.Get(), false)) {
            const CTCCreatureNavigation* ptc_nav;
            GetCreature().PeekTC(&ptc_nav);
            C3DVector flee_pos;
            if (ptc_nav->GetNearbyDirectedPosition(GetCreature().GetPos(), 5.0f, GetCreature().GetPos() - PHero->GetPos(), 60.0f, flee_pos) &&
                (GetCreature().GetPos() - flee_pos).GetMagnitude() > 0.5f &&
                (!MeInsideHouse || HeroInsideHouse || !IS_THING_ALIVE(PHome) || PHome->IsPointInside(flee_pos))) {
                bool ret_bool;
                if (CWorld::GetFrame() > FrameToNextSpeak) {
                    CTCTalk* ptc_talk;
                    if (GetCreature().GetTC(&ptc_talk) && !ptc_talk->IsTalking()) {
                        CTCTalk::ESpeechPlaybackResult esp_ret;
                        do
                            esp_ret = ptc_talk->PlayAISpeech("TEXT_AI_OPINION_ACT_SCREAM_TO_SELF", true, NSpeechGainManager::DIALOGUE_LAYER_BACKGROUND, false, true);
                        while (esp_ret == CTCTalk::SPEECH_PLAYBACK_FAILED_RETRY && AIAction_DoNothing() == AI_ACTION_IN_PROGRESS);
                        if (esp_ret == CTCTalk::SPEECH_PLAYBACK_FAILED_RETRY) {
                            Terminate();
                            return;
                        }
                    }
                    FrameToNextSpeak = (long)(CWorld::GetFrame() + (GFFloatRandom(10.0f, GetPWorldSeed()) + 5.0f) * CMainGameComponent::GetConstantFPS());
                }
                ret = AIAction_MoveToPos(ACTION_REPEAT_UNTIL_FINISHED, flee_pos, ret_bool, AI_MOVEMENT_RUNNING, true, true, 0, true, 0.0f);
            } else {
                do {
                    bool ret_bool;
                    if (CWorld::GetFrame() > FrameToNextSpeak) {
                        CTCTalk* ptc_talk;
                        if (GetCreature().GetTC(&ptc_talk) && !ptc_talk->IsTalking()) {
                            for (;;) {
                                CTCTalk::ESpeechPlaybackResult esp_ret;
                                if (GFRandom(5, GetPWorldSeed()) > 0)
                                    esp_ret = ptc_talk->PlayAISpeech("TEXT_AI_OPINION_ACT_COWER_TO_SELF", true, NSpeechGainManager::DIALOGUE_LAYER_BACKGROUND, false, true);
                                else
                                    esp_ret = ptc_talk->PlayAISpeech("TEXT_AI_OPINION_ACT_SERVILE_GROVELLING_LARGE_TO_HERO", false, NSpeechGainManager::DIALOGUE_LAYER_MIDGROUND, false, true);
                                if (esp_ret != CTCTalk::SPEECH_PLAYBACK_FAILED_RETRY)
                                    break;
                                if (AIAction_DoNothing() != AI_ACTION_IN_PROGRESS) {
                                    Terminate();
                                    return;
                                }
                            }
                        }
                        FrameToNextSpeak = (long)(CWorld::GetFrame() + (GFFloatRandom(10.0f, GetPWorldSeed()) + 5.0f) * CMainGameComponent::GetConstantFPS());
                    }
                    ret = AIAction_PerformActionTargetFace(CCreatureAction_PlayAnimation(GetCreature(), "ST_IDLE_SUBTLE",
                        CSoundPair(), false, true, false, 0, 0), PHero);
                } while (NCreatureAI::IsAwareOfThingIndirectly(&GetCreature(), PHero.Get(), false) &&
                         (ret == AI_ACTION_IN_PROGRESS || ret == AI_ACTION_FINISHED));
            }
        } else
            ret = AIAction_DoNothing();
    } while (ret == AI_ACTION_IN_PROGRESS || ret == AI_ACTION_FINISHED);
    Terminate();
}

#if defined(_MSC_VER) && _MSC_VER < 1400
#undef for
#endif

#include <stdio.h>
#include <stdlib.h>
#include "engine/CBaseObjectPointer.h"
static int caseNo,checks,actions,terminations,iterations;
static bool valid;
static CThingBuilding* home_object;
static CThingPlayerCreature* hero_object;
static int sight_actions, lockable_checks, random_checks;
static unsigned long world_seed;
class TestHero : public CThingPlayerCreature {
public:
    TestHero() { Dead=false;for(int i=0;i<274;++i)UsingComponents[i]=false; }
};
static int lock_checks, moves, sorted, frame_queries, locks;
template<class Base,ETCInterfaceType Type> class MockComponent : public Base {
public:
    explicit MockComponent(CThing& thing):Base(thing) {}
    ETCInterfaceType GetInterfaceType() const { return Type; }
    CCharString GetClassTypeName() const { return CCharString(); }
};
CTCBase::CTCBase(CThing& thing):ParentThing(&thing) {}
CTCThingOwner::CTCThingOwner(CThing& thing):CTCBase(thing) {}
CTCDoor::CTCDoor(CThing& thing):CTCBase(thing) {}
static CThing* expected_door;
static CThing* second_door;
static CThing* positioned[64];
static C3DVector positions[64];
static int position_count;
class TestHome : public CThingBuilding {
public:
    explicit TestHome(bool dead) { Dead=dead;for(int i=0;i<274;++i) UsingComponents[i]=false; }
    void attach(ETCInterfaceType kind,CTCBase* component) {
        UsingComponents[kind]=true;
        Components.push_back(std::pair<ETCInterfaceType,CTCBase*>(kind,component));
    }

};
static CAIStateGroup_MinionReactToCriminal* owner;
#define CHECK(x) do { if(!(x)){printf("case %d line %d: %s\n",caseNo,__LINE__,#x);exit(2);} } while(0)
CAIStateGroup_MinionReactToCriminal::CAIStateGroup_MinionReactToCriminal():PHero(hero_object),PHome(home_object),FrameLastLeftStategroup(0),FrameToNextSpeak(0),OverrodeLocking(false),HeroInsideHouse(false),MeInsideHouse(caseNo>=15&&caseNo<=17),GuardInsideHouse(false) {}
bool CAIStateGroup_MinionReactToCriminal::IsStillValid() const { CHECK(this==owner&&checks++==0);return valid; }
void CAIStateGroupBase::Terminate() { CHECK(this==owner&&terminations++==0); }
EAIActionReturn CAIStateGroupBase::AIAction_DoNothing() {
    CHECK(this==owner&&actions<iterations);++actions;
    return actions==iterations?EAIActionReturn(caseNo%2?AI_ACTION_FAILED:AI_ACTION_TERMINATE_PROCESS):actions%2?AI_ACTION_IN_PROGRESS:AI_ACTION_FINISHED;
}
CBaseIntelligentPointer::CBaseIntelligentPointer():PData(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() { if(PData&&!--PData->refcount)delete PData; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return PData?PData->object:0; }
void CBaseIntelligentPointer::SetPItem(CBaseObject* v) { if(PData&&!--PData->refcount)delete PData;PData=0;if(v){PData=new CBaseObjectPointer;PData->object=v;PData->refcount=1;} }
int main() {
    CAIStateGroup_MinionReactToCriminal group;owner=&group;
    for(caseNo=0;caseNo<7;++caseNo) {
        valid=caseNo>0;iterations=caseNo;checks=actions=terminations=0;
        group.Update();CHECK(checks==1&&actions==iterations&&terminations==1);
    }
    for(caseNo=7;caseNo<11;++caseNo){
        TestHome building(caseNo==7);home_object=&building;
        CAIStateGroup_MinionReactToCriminal home_group;owner=&home_group;valid=true;
        checks=actions=terminations=lock_checks=0;iterations=caseNo-6;
        home_group.Update();CHECK(terminations==1&&actions==iterations);
        CHECK(lock_checks==(caseNo==7?0:2*iterations));home_object=0;
    }
    for(caseNo=11;caseNo<15;++caseNo){
        TestHome building(false),low(false),high(false),dead(true),non_door(false);
        MockComponent<CTCThingOwner,TCI_THING_OWNER> contents(building);
        MockComponent<CTCDoor,TCI_DOOR> low_door(low),high_door(high),dead_door(dead);
        building.attach(TCI_THING_OWNER,&contents);home_object=&building;
        low.attach(TCI_DOOR,&low_door);high.attach(TCI_DOOR,&high_door);dead.attach(TCI_DOOR,&dead_door);
        expected_door=&low;second_door=&high;
        positioned[0]=&low;positioned[1]=&high;position_count=2;
        positions[0]=C3DVector(1.0f,2.0f,3.0f);positions[1]=C3DVector(0.0f,0.0f,8.0f);
        std::list<CIntelligentPointer<CThing> >& items=contents.GetObjectList();
        if(caseNo>11){items.push_back(CIntelligentPointer<CThing>(&dead));items.push_back(CIntelligentPointer<CThing>(&non_door));}
        if(caseNo>12)items.push_back(CIntelligentPointer<CThing>(&high));
        if(caseNo==14)items.push_back(CIntelligentPointer<CThing>(&low));
        if(caseNo==13)expected_door=&high;
        CAIStateGroup_MinionReactToCriminal home_group;owner=&home_group;valid=true;
        checks=actions=terminations=lock_checks=moves=sorted=frame_queries=locks=0;iterations=1;
        home_group.Update();
        CHECK(checks==1&&terminations==1&&moves==int(caseNo>=13)&&actions==int(caseNo<=12));
        CHECK(frame_queries==moves&&sorted==2*int(caseNo==14)&&locks==0);home_object=0;
    }
    for(caseNo=15;caseNo<=17;++caseNo){
        TestHome building(false);TestHero hero;home_object=&building;hero_object=&hero;
        CAIStateGroup_MinionReactToCriminal shelter;owner=&shelter;valid=true;
        checks=actions=terminations=lock_checks=lockable_checks=moves=sight_actions=random_checks=frame_queries=0;
        shelter.Update();
        CHECK(checks==1&&terminations==1&&actions==0&&moves==0&&lock_checks==1&&lockable_checks==1);
        CHECK(sight_actions==(caseNo==15?1:2)&&random_checks==1&&frame_queries==sight_actions+1);
        home_object=0;hero_object=0;
    }
    TestHome* sortable[64];position_count=64;
    for(int j=0;j<64;++j){sortable[j]=new TestHome(false);positioned[j]=sortable[j];}
    const int lengths[]={0,1,2,15,16,17,31,64};
    for(int n=0;n<8;++n)for(int pattern=0;pattern<4;++pattern)for(int heap=0;heap<2;++heap){
        const int size=lengths[n];const CThing* range[64];bool seen[64]={false};
        for(int j=0;j<size;++j){
            range[j]=sortable[j];float h=pattern==0?float(j):pattern==1?float(size-j):pattern==2?2.0f:float((j*7+3)%19);
            positions[j]=C3DVector(100.0f-h,h/2.0f,h);
        }
        if(heap){
            if(size<=16)continue;
            std::__introsort_loop(range,range+size,(const CThing**)0,0,OrderByHeight2);
        }else std::sort(range,range+size,OrderByHeight2);
        for(int i=0;i<size;++i){
            int j=0;while(j<size&&range[i]!=sortable[j])++j;CHECK(j<size&&!seen[j]);seen[j]=true;
            if(i)CHECK(range[i-1]->GetPos().Z<=range[i]->GetPos().Z);
        }
    }
    for(int j=0;j<64;++j)delete sortable[j];
    puts("009323d0_TEST PASS");return 0;
}

EAIActionReturn CAIStateGroupBase::AIAction_PerformActionTargetFace(CCreatureActionBase const &,CIntelligentPointer<CThing const>) { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
CCreatureAction_PlayAnimation::CCreatureAction_PlayAnimation(CThingCreatureBase &,CCharString const &,CSoundPair const &,bool,bool,bool,long,long) { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CTCCreatureNavigation::GetNearbyDirectedPosition(C3DVector const &,float,C3DVector const &,float,C3DVector &) const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool FABLE_FASTCALL NCreatureAI::IsAwareOfThingIndirectly(CThingAICreature const *,CThing const *,bool) { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
EAIActionReturn CAIStateGroupBase::AIAction_LookAtThing(EAIActionRepeat repeat,CIntelligentPointer<const CThing> hero,long mask,float speed) {
    CHECK(this==owner&&hero.Get()==hero_object&&repeat==ACTION_REPEAT_CALLBACK&&mask==0x27&&speed==0.0027777f);
    ++sight_actions;
    if(caseNo==15||sight_actions==2)return AI_ACTION_FAILED;
    return caseNo==16?AI_ACTION_IN_PROGRESS:AI_ACTION_FINISHED;
}
EAIActionReturn CAIStateGroupBase::AIAction_MoveToPos(EAIActionRepeat,C3DVector,bool &,EMovementType,bool,bool,CThing const *,bool,float) { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CThingFilter_IsNotBeingExclusivelyUsed::operator()(CThing const &) const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
C3DVector const& CThing::GetPos() const {
    for(int i=0;i<position_count;++i)if(this==positioned[i]){++sorted;return positions[i];}
    CHECK(false);return positions[0];
}
long CDefinitionManager::GetDefGlobalIndexFromName(CCharString const &) const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
CGameDefinitionManager & FABLE_FASTCALL CGameDefinitionManager::Get() { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CThingBuilding::IsLockable() const { CHECK(caseNo>=15&&caseNo<=17&&this==home_object);++lockable_checks;return true; }
EAIActionReturn CAIStateGroupBase::AIAction_MoveToPosProximity(EAIActionRepeat,C3DVector,float,bool &,EMovementType,bool,bool,bool,CThing const *,bool,float) { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CTCCreatureNavigation::IsPosNavigable(C3DVector const &) const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CThingBuilding::IsPointInside(C3DVector const &) const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CTCCreatureNavigation::GetNearbyWanderPosition(C3DVector const &,float,C3DVector &,bool) const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
C3DVector CThing::GetPhysPos() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
void CThingBuilding::LockAllDoors(bool,bool) { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
EAIActionReturn CAIStateGroupBase::AIAction_MoveToThingProximity(EAIActionRepeat repeat,CIntelligentPointer<const CThing> door,float distance,bool& reached,EMovementType kind,bool a,bool b,bool c,bool d,float wait) { CHECK(this==owner&&door.Get()==expected_door&&repeat==ACTION_REPEAT_CALLBACK&&distance==1.2f&&kind==AI_MOVEMENT_RUNNING&&a&&!b&&c&&d&&wait==0.0f);reached=true;++moves;return AI_ACTION_TERMINATE_PROCESS; }
float FABLE_FASTCALL GFFloatRandom(float maximum,unsigned long* seed) { CHECK(caseNo>=15&&caseNo<=17&&seed==&world_seed&&maximum==3.0f);++random_checks;return 0.5f; }
unsigned long* CAIStateGroupBase::GetPWorldSeed() const { CHECK(this==owner&&caseNo>=15&&caseNo<=17);return &world_seed; }
CCharString::~CCharString() { CHECK(!PStringData); }
CTCTalk::ESpeechPlaybackResult CTCTalk::PlayAISpeech(CCharString const &,bool,NSpeechGainManager::EDialogueLayer,bool,bool) { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
CCharString::CCharString(char const *,long) { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CTCTalk::IsTalking() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
long FABLE_FASTCALL CWorld::GetFrame() { CHECK(caseNo>=13);++frame_queries;return caseNo>=15?10+frame_queries:0; }


bool CThingBuilding::IsLocked() const { CHECK(this==home_object);++lock_checks;return caseNo<15; }
long CMainGameComponent::ConstantFPS=30;
long FABLE_FASTCALL GFROR13(unsigned long) { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
CCreatureActionBase::~CCreatureActionBase() {}
void CAIStateGroupBase::InitStateGroup(CWorld const &,CThingAICreature &) { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CAIStateGroupBase::IsRunnable() { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
void CAIStateGroupBase::OnReplace() { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
void CAIStateGroupBase::Cleanup() { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
EAIStateGroupType CAIStateGroupBase::GetStateGroupType() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CAIStateGroupBase::IsTimingCritical() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
CCharString const * CAIStateGroupBase::GetDebugText() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CAIStateGroupBase::AllowPriorityOverlap() { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CAIStateGroupBase::InitCreaturePosition() { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
void CAIStateGroupBase::OnActivate() { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
void CAIStateGroupBase::Initialise(CAIBrain &,CThingAICreature &,long,EScriptAIPriority,CCharString const &) { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
CAIStateGroupBase::CAIStateGroupBase() {}
CBaseClass::~CBaseClass() {}

bool CCreatureActionBase::WaitForMeshToLoad() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
void CCreatureActionBase::OnAnimationLoaded() { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::CanAnimationTransitionOut() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::AllowsCombinationAnims() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::OverrideFaceWithDefault() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
float CCreatureActionBase::GetActionStartRunningTimeSeconds() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
float CCreatureActionBase::GetActionSpeedParameter() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
float CCreatureActionBase::GetFrameUpdateTime() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
void CCreatureActionBase::InitialiseActionMovement() { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
void CCreatureActionBase::UpdateActionMoveToPos() { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureAction_PlayAnimation::IsMovementUsingPhysics() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsUsingForcedMovement() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureAction_PlayAnimation::IsUsingAnimationMovement() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
void CCreatureAction_PlayAnimation::FrameUpdate() { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::PreventSneaking() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsDecapitatingAttack() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
void CCreatureActionBase::UpdateActionRunningTime() { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
void CCreatureActionBase::OnFollowUpActionFailedToAdd() { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
void CCreatureActionBase::OnBlowBlocked(bool) { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsPreventingLookTurning() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsPreventingNormalMovement() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsPlayHitResponse() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsAbleToBeAttacked() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsToCauseRecoil() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsToEvadeAllHits() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
float CCreatureActionBase::GetTotalTimeSeconds() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
CTCWeaponTrail * CCreatureActionBase::GetWeaponTrailUsedInStrikeAction(long &) const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
void CCreatureActionBase::SetHitPosition(C3DVector) { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
void CCreatureActionBase::SetHitDirection(C3DVector) { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
void CCreatureActionBase::SetHitter(CThing const &) { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsPreventingQuickAccessItemUsage() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureAction_PlayAnimation::IsAllowingAnimationMovementToMoveSpeakAndWaitCameras() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsToReplaceItemIfRemoved() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsToHaveEmptyHands() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsClearingMovementVector() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsAlwaysUseAnimationMovement() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsAlwaysPhysicsPushableBySelfAvoidance() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsPhysicsPushableByHero() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsAffectedByHeroStats() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsAffectedByHaste() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsBlockable() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsActionReadyForInterruptionByMovement(C3DVector const &) const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsActionReadyForInterruption() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsQueuable() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
void CCreatureActionBase::OnFrameUpdate(float) { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsOverrideableByActionOfSamePriority() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
CCharString CCreatureActionBase::GetStrikeEventHelperName() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsActionWithStrikeEventHelperName() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsMeleeFlourish() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsBlockCounter() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsKnockdownStrike() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsVitalStrike() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsStrikeEventFinishedBeingActive() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsPartOfComboChain() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsStrikeAction() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsStrikeEventActive() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsStrikeEvent(long) const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
void CCreatureActionBase::Initialise() { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
CCreatureActionBase * CCreatureAction_PlayAnimation::Clone() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
unsigned long CCreatureActionBase::GetAnimExtraFlags() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
long CCreatureActionBase::GetAnimationTransitionOutTime() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
long CCreatureActionBase::GetAnimationTransitionInTime() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
long CCreatureActionBase::GetAnimationIndex() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
long CCreatureActionBase::GetAnimDelayTime() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsPlayingAnimation() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
void CCreatureAction_PlayAnimation::FinishAction() { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
void CCreatureAction_PlayAnimation::PerformAction() { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
void CCreatureActionBase::EditUpdate(float) { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
void CBaseObject::Validate() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsMovementUsingPhysics() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsUsingAnimationMovement() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
void CCreatureActionBase::FrameUpdate() { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
bool CCreatureActionBase::IsAllowingAnimationMovementToMoveSpeakAndWaitCameras() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
void CCreatureActionBase::FinishAction() { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
CBaseObject::CBaseObject() {}
CBaseObject::~CBaseObject() {}
bool CAIStateGroupBase::IsStillValid() const { printf("unexpected call %s in case %d\n", __FUNCTION__, caseNo);exit(3); }
CCharString::CCharString():PStringData(0) {}
CBaseClass::CBaseClass() {}

void CThingGameObject::OnHit(CHitParameters &) { printf("unexpected %s in case %d\n",__FUNCTION__,caseNo); exit(3); }
void CClass::Save(CCharString &) { printf("unexpected %s in case %d\n",__FUNCTION__,caseNo); exit(3); }

void CTCBase::HandleMessage(NTCMessages::CMessageBase const &) { printf("unexpected %s in case %d\n",__FUNCTION__,caseNo); exit(3); }
void CTCBase::GlobalUpdate(bool) { printf("unexpected %s in case %d\n",__FUNCTION__,caseNo); exit(3); }
bool CTCBase::IsCopyable() const { printf("unexpected %s in case %d\n",__FUNCTION__,caseNo); exit(3); }
bool CTCBase::IsDriver() const { printf("unexpected %s in case %d\n",__FUNCTION__,caseNo); exit(3); }
bool CTCBase::IsComponentSerialisable() const { printf("unexpected %s in case %d\n",__FUNCTION__,caseNo); exit(3); }
bool CTCBase::IsSerialisableForHeroState() const { printf("unexpected %s in case %d\n",__FUNCTION__,caseNo); exit(3); }
bool CTCBase::IsSerialiseCreatable() const { printf("unexpected %s in case %d\n",__FUNCTION__,caseNo); exit(3); }
bool CTCBase::IsFreeForDeletion() const { printf("unexpected %s in case %d\n",__FUNCTION__,caseNo); exit(3); }
bool CTCBase::Validate(CCharString &) const { printf("unexpected %s in case %d\n",__FUNCTION__,caseNo); exit(3); }
void CTCBase::OnSetInLimbo(bool) { printf("unexpected %s in case %d\n",__FUNCTION__,caseNo); exit(3); }
void CTCBase::OnLevelUnload() { printf("unexpected %s in case %d\n",__FUNCTION__,caseNo); exit(3); }
void CTCBase::OnKill() { printf("unexpected %s in case %d\n",__FUNCTION__,caseNo); exit(3); }
void CTCBase::OnDie() { printf("unexpected %s in case %d\n",__FUNCTION__,caseNo); exit(3); }
void CTCBase::Copy(CTCBase const &) { printf("unexpected %s in case %d\n",__FUNCTION__,caseNo); exit(3); }
void CTCBase::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { printf("unexpected %s in case %d\n",__FUNCTION__,caseNo); exit(3); }
void CTCBase::BulletTimeFrameUpdate() { printf("unexpected %s in case %d\n",__FUNCTION__,caseNo); exit(3); }
void CTCBase::FrameUpdate() { printf("unexpected %s in case %d\n",__FUNCTION__,caseNo); exit(3); }
bool CTCBase::HasFrameUpdate() const { printf("unexpected %s in case %d\n",__FUNCTION__,caseNo); exit(3); }
void CTCBase::RenderUpdate(float) { printf("unexpected %s in case %d\n",__FUNCTION__,caseNo); exit(3); }
void CTCBase::OnInitialActivate() { printf("unexpected %s in case %d\n",__FUNCTION__,caseNo); exit(3); }
void CTCBase::InitialActivate() { printf("unexpected %s in case %d\n",__FUNCTION__,caseNo); exit(3); }
void CTCBase::OnCreate() { printf("unexpected %s in case %d\n",__FUNCTION__,caseNo); exit(3); }
void CTCBase::ConstructFromParams(CTCParamsBase const &) { printf("unexpected %s in case %d\n",__FUNCTION__,caseNo); exit(3); }
void CTCBase::OnRemove() { printf("unexpected %s in case %d\n",__FUNCTION__,caseNo); exit(3); }
void CTCBase::OnSerialise(CPersistContext &,bool) { printf("unexpected %s in case %d\n",__FUNCTION__,caseNo); exit(3); }
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CTCBase::~CTCBase() {}
void CTCDoor::Copy(CTCBase const &) { printf("unexpected %s in case %d\n",__FUNCTION__,caseNo); exit(3); }

CBaseClassNonCopyable::~CBaseClassNonCopyable() {}


bool CThingPlayerCreature::SetActionForMelee(CCreatureAbilityDef const &) { printf("unexpected %s in case %d\n",__FUNCTION__,caseNo); exit(3); }
bool CThingPlayerCreature::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { printf("unexpected %s in case %d\n",__FUNCTION__,caseNo); exit(3); }
void CThingCreatureBase::OnHit(CHitParameters &) { printf("unexpected %s in case %d\n",__FUNCTION__,caseNo); exit(3); }
CThingPlayerCreature::CThingPlayerCreature() {}

bool CThingCreatureBase::DrawPreparePrimitivesForRendering(CEnginePrimitivePrepareInfo const &) { printf("unexpected %s in case %d\n",__FUNCTION__,caseNo); exit(3); }

// Exact separately graded owner for this test.
// Recovered original const CThing pointer specialization used by the Minion door sort.
// Retail: Fable.exe 0x009323D0, 80 bytes.
// Leaf: ??$__unguarded_insertion_sort_aux@PAPBVCThing@@PBV1@P6I_NPBV1@0@Z@std@@YIXPAPBVCThing@@00P6I_NPBV1@1@Z@Z
// Flags: none
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#define FABLE_RETAIL_MINION_HEAP_ORIGINAL_ABI_PASS31
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_STLP_PARTIAL_SORT_BODY
#define FABLE_RETAIL_STLP_PARTIAL_SORT_INLINE_MAKE_HEAP
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_MAKE_HEAP_BODY
#define FABLE_RETAIL_STLP_POP_HEAP_AUX_PASS22
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#define FABLE_RETAIL_MINION_SORT_POINTER_TRAITS_PASS31
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#define FABLE_RETAIL_STLP_UNGUARDED_INSERTION_SORT_AUX_BODY
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
class CThing;
typedef bool (FABLE_FASTCALL *ThingCompare)(const CThing*,const CThing*);
namespace std {
template void FABLE_FASTCALL __unguarded_insertion_sort_aux(const CThing**,const CThing**,const CThing**,ThingCompare);
}
