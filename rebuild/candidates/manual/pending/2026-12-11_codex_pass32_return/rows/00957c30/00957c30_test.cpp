#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCPERCEIVETHING_SMELL
#define FABLE_RETAIL_AWARENESS_SIZE_OWNER_PASS32
#define FABLE_RETAIL_CTCPERCEIVETHING_AWAREOFTHING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_HERO_PODIUM_PASS32
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_CMESSAGEEVENT_ORIGINATOR_ORIGINAL
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ISOFTYPE_CTOR
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_DECL
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_STLP_BITSET_INDEX
#define FABLE_RETAIL_STLP_LIST
#include "engine/EAIAction.h"
#include "engine/EMovementType.h"
#include "engine/C3DVector.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_MinionBehaviourCrowdBase.h"
#include "engine/CTCHeroPodium.h"
#include "engine/CWorld.h"
#include "engine/EMessageEventType.h"
#include "engine/CMessageEvent.h"
#include "engine/CMessageEventFilters.h"
#include "engine/CMessageEventManager.h"
#include "engine/ThingAlive.h"

#else
#include "00957c30.cpp"
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern "C" void CrowdRunnable();
#pragma comment(linker,"/alternatename:_CrowdRunnable=?IsRunnable@CAIStateGroup_MinionBehaviourCrowdBase@@UAE_NXZ")
template<class T> static T& field(void* p, unsigned off) {
    return *reinterpret_cast<T*>(static_cast<char*>(p)+off);
}
static unsigned caseID, leafCalls;
static bool allowLeaf;
static void* expectedState;
static void check(bool ok, int code) {
    if (!ok) {printf("case %u invariant %d\n",caseID,code);exit(code);}
}
static bool __fastcall Leaf(void* self, void*) {
    check(self==expectedState,20);++leafCalls;return allowLeaf;
}
struct Component { ETCInterfaceType type; CTCBase* ptr; };
struct PointerLink { void* object; unsigned refs; };
int main() {
    unsigned accepted=0,joins=0,latched=0;
    for (unsigned i=0;i<2048;++i) {
        caseID=i;
        unsigned state[32]={0},brain[16]={0},thingManager[16]={0},world[96]={0},manager[2]={0};
        unsigned creature[128]={0},hero[128]={0},old[128]={0},origin[128]={0},physics[32]={0};
        unsigned tracker[64]={0},podium[32]={0},eventNode[32]={0},sentinel[2]={0},ignored[32]={0};
        void* stateTable[18]={0};stateTable[11]=reinterpret_cast<void*>(CrowdRunnable);stateTable[14]=reinterpret_cast<void*>(Leaf);
        expectedState=state;
        field<void*>(state,0)=stateTable;field<void*>(state,4)=brain;field<void*>(brain,0x18)=creature;
        field<void*>(brain,0x1c)=thingManager;field<void*>(thingManager,0x24)=world;field<void*>(world,0x60)=manager;
        bool sees=i&1,hasEvent=i&2,aware=i&4,direct=i&8,visible=i&16,already=i&64;
        allowLeaf=(i&32)!=0;
        bool hasOrigin=i&128,dead=i&256,space=i&512,same=i&1024;
        field<void*>(manager,4)=sentinel;
        field<void*>(sentinel,0)=ignored;field<void*>(ignored,0)=hasEvent?eventNode:sentinel;
        field<void*>(eventNode,0)=sentinel;
        field<int>(ignored,0x10)=MESSAGE_EVENT_CROWD_FORMING;field<int>(eventNode,0x10)=MESSAGE_EVENT_HERO_PODIUM;
        PointerLink heroLink={hero,4},originLink={origin,5},oldLink={old,6};
        field<void*>(tracker,0x10)=sees?&heroLink:0;
        field<void*>(hero,4)=&heroLink;field<void*>(origin,4)=&originLink;field<void*>(old,4)=&oldLink;
        field<void*>(eventNode,8+0x4c)=hasOrigin?&originLink:0;
        Component perception={TCI_PERCEIVE_THING,reinterpret_cast<CTCBase*>(tracker)};
        Component podiumEntry={TCI_HERO_PODIUM,reinterpret_cast<CTCBase*>(podium)};
        field<unsigned>(creature,0x24)=1u<<20;field<void*>(creature,0x44)=&perception;field<void*>(creature,0x48)=&perception+1;
        field<unsigned>(origin,0x28)=1u<<18;field<void*>(origin,0x44)=&podiumEntry;field<void*>(origin,0x48)=&podiumEntry+1;
        field<char>(origin,0x91)=dead;field<void*>(creature,0x60)=physics;
        field<float>(tracker,0x18)=aware?3.0f:0.0f;field<bool>(tracker,0x30)=direct;field<bool>(tracker,0x2d)=visible;
        field<void*>(state,0x18)=same?&heroLink:&oldLink;field<bool>(state,0x38)=already;
        field<float>(state,0x2c)=5;field<float>(state,0x30)=6;field<float>(state,0x34)=7;
        long slots[8]={0};field<long*>(podium,0x10)=slots;field<long*>(podium,0x14)=slots+8;
        field<long>(podium,0xc)=space?2:8;leafCalls=0;
        bool got=reinterpret_cast<CAIStateGroup_MinionBehaviourCrowdBase*>(state)->IsRunnable();
        bool saw=sees&&aware&&direct&&visible, latch=saw&&allowLeaf&&hasEvent;
        bool join=latch&&!already&&hasOrigin&&!dead&&space;
        check(got==(latch&&(already||join)),1);
        check(leafCalls==unsigned(saw),2);
        check(field<bool>(state,0x38)==(already||join),3);
        check(field<void*>(state,0x18)==((same||latch)?&heroLink:&oldLink),4);
        check(heroLink.refs==4+unsigned(latch&&!same) && oldLink.refs==6-unsigned(latch&&!same),5);
        check(slots[0]==(join?1:0) && field<long>(podium,0xc)==(space?2:8)+int(join),6);
        check(field<float>(state,0x2c)==(join?0:5) && field<float>(state,0x30)==(join?0:6) && field<float>(state,0x34)==(join?0:7),7);
        check(originLink.refs==5,8);accepted+=got;joins+=join;latched+=latch;
    }
    printf("2048 cases, %u accepted, %u joined, %u latched\n00957c30_TEST PASS\n",accepted,joins,latched);
    return 0;
}

#include "engine/CTCPerceiveThing_AwarenessSize.h"
