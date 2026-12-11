#ifdef FABLE_TEST_LINK_SUBJECT
// Leaf: ?IsRunnable@CAIStateGroup_MinionGuardReactToPlayerWithWeapon@@UAE_NXZ
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPERCEIVETHING_SMELL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_FORCEINLINE_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEKPLAYERMANAGER
#define FABLE_RETAIL_GUARD_PLAYER_WEAPON_PASS32
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_DEFAULT_SQUARE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCPERCEIVETHING_AWAREOFTHING
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_GFWORLD3DDISTANCE_SMALLER_DECL
#define FABLE_RETAIL_STLP_BITSET_INDEX
#include "fable_string.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CMainGameComponent.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CWorld.h"
#include "engine/CAIStateGroup_MinionGuardReactToPlayerWithWeapon.h"

#include "engine/CAIBrain.h"
#include "engine/ThingAlive.h"
#include "engine/GFWorldDistance.h"

#include "engine/CTCVillageMember.h"

#else
#include "00939ed0.cpp"
#endif
#include <stdio.h>
#include <stdlib.h>

long CMainGameComponent::ConstantFPS=2;
extern "C" {long FixtureFrame=0;}
#pragma comment(linker,"/alternatename:?Frame@CWorld@@0JA=_FixtureFrame")
extern "C" void GuardRunnable();
#pragma comment(linker,"/alternatename:_GuardRunnable=?IsRunnable@CAIStateGroup_MinionGuardReactToPlayerWithWeapon@@UAE_NXZ")
template<class T> static T& field(void* p,unsigned off) {return *reinterpret_cast<T*>(static_cast<char*>(p)+off);}
static unsigned caseID,weaponCalls,villageCalls;
static void* guard,*villageMember;
static bool equipped,inVillage;
static void check(bool v,int err){if(!v){printf("case %u invariant %d\n",caseID,err);exit(err);}}
bool CAIStateGroup_MinionGuardReactToPlayerWithWeapon::IsPlayerCarryingWeapon() const {
    check(this==guard,10);++weaponCalls;return equipped;
}
CTCVillage* CTCVillageMember::GetPVillage() const {
    check(this==villageMember,11);++villageCalls;return inVillage?reinterpret_cast<CTCVillage*>(villageMember):0;
}
struct Link {void* object;unsigned refs;};
struct Entry {ETCInterfaceType id;CTCBase* component;};
int main() {
    unsigned accepted=0,resets=0,decays=0;
    for(unsigned i=0;i<2048;++i) for(unsigned j=0;j<3;++j) {
        caseID=i*3+j;
        unsigned state[32]={0},brain[32]={0},thingManager[24]={0},world[96]={0},manager[32]={0},player[100]={0};
        unsigned minion[128]={0},hero[128]={0},village[64]={0},tracker[64]={0},seen[128]={0};
        unsigned a[24]={0},b[24]={0};void* members[]={player};void* table[14]={0};
        table[11]=reinterpret_cast<void*>(GuardRunnable);field<void*>(state,0)=table;
        field<void*>(state,4)=brain;field<void*>(brain,0x18)=minion;field<void*>(brain,0x20)=manager;
        field<void*>(brain,0x1c)=thingManager;field<void*>(thingManager,0x24)=world;
        field<void*>(manager,0xc)=members;field<void*>(manager,0x10)=members+1;
        field<long>(manager,0x1c)=0;field<long>(player,0x28)=0;
        bool local=i&1,remember=i&4,exists=i&8,dead=i&16,registered=i&64,sight=i&128,extended=i&256,playerSeen=i&512;
        inVillage=(i&2)!=0;equipped=(i&32)!=0;
        long told=(i&1024)?2:0;unsigned prev=j==2?0xfffffffdu:13;FixtureFrame=prev+240+int(j!=0);
        field<long>(state,0x14)=told;field<unsigned>(state,0x18)=prev;field<unsigned>(state,0x1c)=99;
        Link hl={hero,4},sl={seen,6};field<void*>(hero,4)=&hl;field<void*>(seen,4)=&sl;
        field<void*>(state,0x24)=remember?&hl:0;field<void*>(player,0x30)=exists?&hl:0;
        field<bool>(hero,0x91)=dead;field<void*>(hero,0x60)=a;field<void*>(minion,0x60)=b;
        field<C3DVector>(a,12)=C3DVector(1,2,0);field<C3DVector>(b,12)=C3DVector(j==2?17:2,j==1?17:2,1000);
        field<void*>(tracker,0x10)=&sl;field<unsigned char>(seen,0x10)=playerSeen?2:1;
        field<bool>(tracker,0x2d)=sight;field<bool>(tracker,0x2e)=extended;
        Entry components[]={{TCI_VILLAGE_MEMBER,reinterpret_cast<CTCBase*>(village)},{TCI_PERCEIVE_THING,reinterpret_cast<CTCBase*>(tracker)}};
        field<void*>(minion,0x44)=components;field<void*>(minion,0x48)=components+2;
        if(local)field<unsigned>(minion,0x24)|=1u<<3;
        if(registered)field<unsigned>(minion,0x24)|=1u<<20;
        guard=state;villageMember=village;villageCalls=weaponCalls=0;
        bool active=local&&inVillage,fetch=active&&!remember,decay=active&&remember&&told>0&&j!=0;
        bool live=active&&(remember||exists)&&!dead;
        bool want=live&&equipped&&registered&&sight&&playerSeen&&j==0;
        bool got=reinterpret_cast<CAIStateGroup_MinionGuardReactToPlayerWithWeapon*>(state)->IsRunnable();
        check(got==want&&weaponCalls==unsigned(live)&&villageCalls==unsigned(local),1);
        check(field<long>(state,0x14)==(fetch?0:told-int(decay)),2);
        check(field<unsigned>(state,0x18)==(fetch?0:(decay?unsigned(FixtureFrame):prev)),3);
        check(field<unsigned>(state,0x1c)==99&&field<void*>(state,0x24)==((remember||(fetch&&exists))?&hl:0),4);
        check(hl.refs==4+unsigned(fetch&&exists)&&sl.refs==6,5);
        accepted+=got;resets+=fetch;decays+=decay;
    }
    check(accepted&&resets&&decays,6);
    printf("6144 cases, %u accepted, %u resets, %u warning decays\n00939ed0_TEST PASS\n",accepted,resets,decays);
    return 0;
}
