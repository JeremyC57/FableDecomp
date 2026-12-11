#define FABLE_RETAIL_CDEFPOINTER_POINTER_CTOR_ADOPT
#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_SKYBEAM_ORIGINAL
// Leaf: ?FrameUpdate@CTCAICreatureWillPowerIndicator@@UAEXXZ
// Retail: Fable.exe 0x007E0F20, 537 bytes.
// Flags: none
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_SET
#define FABLE_RETAIL_STLP_BITSET_INDEX
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_OUTOFLINE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CTCCOMBAT_ISINMELEE
#define FABLE_RETAIL_CCOMBATABILITY
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/ThingAlive.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCCombat.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CMainGameComponent.h"

#include "engine/CTCAICreatureWillPowerIndicator.h"
#include "engine/CRightHandedSet.h"

#else
#include "007e0f20.cpp"
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern "C" const char* FollowText(const CCharString*);
extern "C" long LiveFollowStrings();
extern "C" void WillFrame();
#pragma comment(linker,"/alternatename:_WillFrame=?FrameUpdate@CTCAICreatureWillPowerIndicator@@UAEXXZ")
long CMainGameComponent::ConstantFPS = 3;
extern "C" {unsigned long TestCRC[256];}
#pragma comment(linker,"/alternatename:?CRC32TAB@@3QBKB=_TestCRC")
template<class T> static T& field(void* p,unsigned offset) {
    return *reinterpret_cast<T*>(static_cast<char*>(p)+offset);
}
static unsigned caseID,meleeCalls,defCalls,carryingCalls,creates,attachments;
static bool inMelee,hasDef,spawn;
static void* combatSelf,*carryingSelf,*weapon,*emitter,*driver,*baseDef,*specialDef,*manager;
static C3DVector pos;
static int info[]={41,0};
static void check(bool ok,int code) {if(!ok){printf("case %u invariant %d\n",caseID,code);exit(code);}}
bool CTCCombat::IsInMelee() const {check(this==combatSelf,10);++meleeCalls;return inMelee;}
CThing* CTCCarrying::GetThingInPrimarySlot() const {check(this==carryingSelf,11);++carryingCalls;return static_cast<CThing*>(weapon);}
CThing* FABLE_FASTCALL CTCDParticleEmitter::Create(long effect,const C3DVector& source,bool option) {
    check(effect==257&&!option&&source.X==pos.X&&source.Y==pos.Y&&source.Z==pos.Z,12);
    ++creates;return spawn?static_cast<CThing*>(emitter):0;
}
void CTCDParticleEmitter::AttachToThing(CThing& target,long type,const CCharString& name,long slot,float offset) {
    check(this==driver&&&target==weapon&&type==12&&!strcmp(FollowText(&name),"weapon_pos_a")&&slot==0&&offset==0,13);
    ++attachments;
}
static const void* __fastcall FindDef(void* self,void*,const CCharString& name) {
    check(self==baseDef&&!strcmp(FollowText(&name),"CSpecialEffectsDef"),14);
    ++defCalls;return hasDef?info:0;
}
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index) {
    check(this==manager&&index==41,15);++field<unsigned>(specialDef,4);
    return CDefPointer<CDefClassBase>(static_cast<CDefClassBase*>(specialDef));
}
struct Link {void* object; unsigned refs;};
struct Component {ETCInterfaceType type; CTCBase* component;};
static unsigned long crc(const char* s) {
    unsigned long value=0;
    while (*s) {
        value^=static_cast<unsigned char>(*s++);
        for (unsigned bit=0;bit<8;++bit) value=(value>>1)^((value&1)?0xedb88320ul:0);
    }
    return value;
}
int main() {
    for (unsigned k=0;k<256;++k) {
        unsigned long word=k;
        for (unsigned b=0;b<8;++b) word=(word>>1)^((word&1)?0xedb88320ul:0);
        TestCRC[k]=word;
    }
    unsigned applied=0,reachedCreate=0,lookups=0;
    const long times[]={-1,0,1,3,4};
    for (unsigned i=0;i<2048;++i) for (unsigned j=0;j<5;++j) {
        caseID=5*i+j;
        unsigned state[16]={0},parent[128]={0},combat[32]={0},carry[32]={0},base[64]={0},special[64]={0},mgr[64]={0};
        unsigned parentPhysics[32]={0},thingWeapon[128]={0},oldEmitter[128]={0},newEmitter[128]={0},particle[64]={0};
        unsigned header[6]={0},node[6]={0};void* stateTable[40]={0},*baseTable[18]={0};
        stateTable[9]=reinterpret_cast<void*>(WillFrame);baseTable[14]=reinterpret_cast<void*>(FindDef);
        bool hasCombat=i&1,powered=i&4,show=i&8,hasOld=i&16,deadOld=i&32;
        inMelee=(i&2)!=0;hasDef=(i&64)!=0;
        bool hasEffect=i&128,hasCarry=i&256,weaponLive=i&512;spawn=(i&1024)!=0;
        long timer=times[j];
        combatSelf=combat;carryingSelf=carry;weapon=thingWeapon;emitter=newEmitter;driver=particle;
        baseDef=base;specialDef=special;manager=mgr;
        field<void*>(state,0)=stateTable;field<void*>(state,4)=parent;field<bool>(state,0xc)=powered;
        field<long>(state,0x10)=timer;field<bool>(state,0x18)=show;
        Link oldLink={oldEmitter,4},newLink={newEmitter,5};
        field<void*>(oldEmitter,4)=&oldLink;field<void*>(newEmitter,4)=&newLink;
        field<void*>(state,0x1d)=hasOld?&oldLink:0;field<bool>(oldEmitter,0x91)=deadOld;
        field<void*>(newEmitter,0x5c)=particle;field<unsigned>(newEmitter,0x28)=1u<<11;
        field<bool>(thingWeapon,0x91)=!weaponLive;
        Component components[]={{TCI_CARRYING,reinterpret_cast<CTCBase*>(carry)},{TCI_COMBAT,reinterpret_cast<CTCBase*>(combat)}};
        if (components[0].type>components[1].type) { Component t=components[0];components[0]=components[1];components[1]=t; }
        field<void*>(parent,0x44)=components;field<void*>(parent,0x48)=components+2;
        if(hasCombat)field<unsigned>(parent,0x20+4*(TCI_COMBAT/32)) |= 1u<<(TCI_COMBAT%32);
        if(hasCarry)field<unsigned>(parent,0x20+4*(TCI_CARRYING/32)) |= 1u<<(TCI_CARRYING%32);
        field<void*>(parent,0x70)=base;field<void*>(parent,0x60)=parentPhysics;
        pos=C3DVector(float(j),float(int(i%11)-5),float(i%7));field<C3DVector>(parentPhysics,12)=pos;
        field<void*>(base,0)=baseTable;field<void*>(base,0x1c)=mgr;
        field<unsigned>(base,4)=4;field<unsigned>(special,4)=6;
        field<void*>(special,0x28)=header;field<void*>(header,4)=node;
        field<unsigned long>(node,0x10)=crc(hasEffect?"POWER_UP_INDICATOR":"DIFFERENT");
        field<long>(node,0x14)=257;
        meleeCalls=defCalls=carryingCalls=creates=attachments=0;
        reinterpret_cast<CTCAICreatureWillPowerIndicator*>(state)->FrameUpdate();
        bool ticking=hasCombat&&inMelee&&!powered, search=ticking&&timer<=3&&(!hasOld||deadOld)&&show;
        bool carryQuery=search&&hasDef&&hasEffect&&hasCarry, create=carryQuery&&weaponLive, attach=create&&spawn;
        check(meleeCalls==unsigned(hasCombat)&&defCalls==unsigned(search)&&carryingCalls==unsigned(carryQuery)&&creates==unsigned(create)&&attachments==unsigned(attach),1);
        check(field<bool>(state,0xc)==(powered||(ticking&&timer<=0)),2);
        check(field<long>(state,0x10)==timer-(ticking&&timer>0),3);
        check(field<void*>(state,0x1d)==(attach?&newLink:(hasOld?&oldLink:0)),4);
        check(oldLink.refs==4-unsigned(attach&&hasOld)&&newLink.refs==5+unsigned(attach),5);
        check(field<unsigned>(special,4)==6&&field<unsigned>(base,4)==4&&LiveFollowStrings()==0,6);
        applied+=attach;reachedCreate+=create;lookups+=search;
    }
    check(applied&&reachedCreate>applied&&lookups>reachedCreate,7);
    printf("10240 cases, %u definition searches, %u create calls, %u attachments\n007e0f20_TEST PASS\n",lookups,reachedCreate,applied);
    return 0;
}
