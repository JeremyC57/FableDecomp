#define FABLE_INDICATOR_EMITTER_SCENES
#ifdef FABLE_TEST_WITH_INDICATOR_EMITTERS
#define FABLE_TEST_WITH_INDICATOR_OWNERS
#include <new>
#endif
#define FABLE_TEST_LINK_SUBJECT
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
struct StringCount : CCharString {
    static long live() { return NoStrings; }
};
long CMainGameComponent::ConstantFPS = 3;
template<class T> static T& field(void* p,unsigned offset) {
    return *reinterpret_cast<T*>(static_cast<char*>(p)+offset);
}
static unsigned caseID,meleeCalls,defCalls,carryingCalls,creates,attachments;
static bool inMelee,hasDef,spawn;
static void* combatSelf,*carryingSelf,*weapon,*emitter,*driver,*baseDef,*specialDef,*manager;
static C3DVector pos;
static int info[]={41,0};
static void check(bool ok,int code) {if(!ok){printf("case %u invariant %d\n",caseID,code);exit(code);}}
#ifndef FABLE_TEST_WITH_INDICATOR_OWNERS
inline bool CTCCombat::IsInMelee() const {check(this==combatSelf,10);++meleeCalls;return inMelee;}
inline CThing* CTCCarrying::GetThingInPrimarySlot() const {check(this==carryingSelf,11);++carryingCalls;return static_cast<CThing*>(weapon);}
#endif
#ifndef FABLE_TEST_WITH_INDICATOR_EMITTERS
inline CThing* FABLE_FASTCALL CTCDParticleEmitter::Create(long effect,const C3DVector& source,bool option) {
    check(effect==257&&!option&&source.X==pos.X&&source.Y==pos.Y&&source.Z==pos.Z,12);
    ++creates;return spawn?static_cast<CThing*>(emitter):0;
}
inline void CTCDParticleEmitter::AttachToThing(CThing& target,long type,const CCharString& name,long slot,float offset) {
    check(this==driver&&&target==weapon&&type==12&&!strcmp(name.GetAsCharArray(),"weapon_pos_a")&&slot==0&&offset==0,13);
    ++attachments;
}
#endif
static const void* __fastcall FindDef(void* self,void*,const CCharString& name) {
    check(self==baseDef&&!strcmp(name.GetAsCharArray(),"CSpecialEffectsDef"),14);
    ++defCalls;return hasDef?info:0;
}
#ifndef FABLE_TEST_WITH_INDICATOR_OWNERS
inline CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index) {
    check(this==manager&&index==41,15);++field<unsigned>(specialDef,4);
    return CDefPointer<CDefClassBase>(static_cast<CDefClassBase*>(specialDef));
}
#endif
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
#ifdef FABLE_TEST_WITH_INDICATOR_EMITTERS
static unsigned mainComponent[64],realWorld[64],realMap[96],thingContext[64];
static void* worldTable[14],*mapTable[17];
static unsigned objectCreations,deviceBuilds,activations;
extern "C" void* indicatorMainComponent(){return mainComponent;}
extern "C" void* indicatorThingContext(){return thingContext;}
extern "C" void bindIndicatorManager(void*);
static const void* __fastcall peekIndicatorMap(const void* self,void*) {
    check(self==realWorld,40);return realMap;
}
static long __fastcall indicatorMapNumber(const void* self,void*,const C3DVector& here) {
    check(self==realMap&&here.X==pos.X&&here.Y==pos.Y&&here.Z==pos.Z,41);
    ++creates;return spawn?5:0;
}
extern "C" long indicatorDefinitionIndex(const void* self,const char* name) {
    check(self==manager&&!strcmp(name,"PARTICLE_EMITTER_NORMAL"),42);return 65;
}
extern "C" void* indicatorCreateThing(long id,long category,long map,bool on) {
    check(id==65&&category==4&&map==5&&on&&spawn,43);++objectCreations;return emitter;
}
extern "C" void indicatorConstruct(void* self,long id,const C3DVector& here,bool load,bool force) {
    check(self==driver&&id==257&&here.X==pos.X&&here.Y==pos.Y&&here.Z==pos.Z&&!load&&!force,44);
    ++deviceBuilds;
}
extern "C" bool indicatorActivate(void* self){check(self==emitter,45);++activations;return true;}
extern "C" void indicatorAttached(void* self,bool force,float blend) {
    check(self==driver&&force&&blend==1.0f,46);
    check((field<unsigned char>(self,0x45)&1)!=0&&field<unsigned>(self,0x24)==12,47);
    check(!strcmp(field<CCharString>(self,0x28).GetAsCharArray(),"weapon_pos_a")
          && field<long>(self,0x2c)==0 && field<float>(self,0x30)==0,48);
    check(field<void*>(field<void*>(self,0x20),0)==weapon,49);++attachments;
}
extern "C" void* indicatorSoundDef(void* def){check(def==baseDef,50);return 0;}
static void setupIndicatorWorld() {
    static unsigned loader[16], queue[2], player[96], playerManager[16];
    static void* players[1]={player};
    queue[0]=reinterpret_cast<unsigned>(queue);field<void*>(loader,0x14)=queue;
    field<void*>(realMap,0xbc)=loader;
    field<void*>(thingContext,0x30)=playerManager;
    field<void*>(playerManager,0xc)=players;field<void*>(playerManager,0x10)=players+1;
    worldTable[13]=reinterpret_cast<void*>(&peekIndicatorMap);
    mapTable[16]=reinterpret_cast<void*>(&indicatorMapNumber);
    field<void*>(realWorld,0)=worldTable;field<void*>(realMap,0)=mapTable;
    field<void*>(mainComponent,0x24)=realWorld;field<void*>(thingContext,0x28)=realMap;
}
#endif

static void exerciseIndicatorOwners(void*,void*,void*);
int main() {
#ifdef FABLE_TEST_WITH_INDICATOR_EMITTERS
    setupIndicatorWorld();
#endif
    unsigned applied=0,reachedCreate=0,lookups=0;
    const long times[]={-1,0,1,3,4};
    for (unsigned i=0;i<2048;++i) for (unsigned j=0;j<5;++j) {
        caseID=5*i+j;
        unsigned state[16]={0},parent[128]={0},combat[32]={0},carry[32]={0},base[64]={0},special[64]={0},mgr[64]={0};
        unsigned parentPhysics[32]={0},thingWeapon[128]={0},oldEmitter[128]={0},newEmitter[128]={0},particle[64]={0};
        unsigned header[6]={0},node[6]={0};void* stateTable[40]={0},*baseTable[18]={0};
        baseTable[14]=reinterpret_cast<void*>(FindDef);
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
#ifdef FABLE_TEST_WITH_INDICATOR_OWNERS
        unsigned long sentinel[4]={0}, item[4]={0};
        Link weaponHandle={thingWeapon,9};
        field<void*>(sentinel,0)=item;field<void*>(sentinel,4)=item;
        field<void*>(item,0)=sentinel;field<void*>(item,4)=sentinel;field<void*>(item,12)=&weaponHandle;
        field<void*>(carry,0x24)=sentinel;field<void*>(combat,0x24)=parent;
        field<unsigned char>(parent,0x15c)=inMelee?((i&4)?8:4):0;
        unsigned long defEntry[4]={0,0,0,0};void* defEntries[42]={0};
        field<void*>(defEntry,12)=special;defEntries[41]=defEntry;field<void*>(mgr,0xa4)=defEntries;
#endif
#ifdef FABLE_TEST_WITH_INDICATOR_EMITTERS
        unsigned long nameIndex[2]={crc("PARTICLE_EMITTER_NORMAL"),65};
        field<void*>(mgr,0x68)=nameIndex;field<void*>(mgr,0x6c)=nameIndex+2;field<void*>(mgr,0x70)=nameIndex+2;
        bindIndicatorManager(mgr);
        field<void*>(thingWeapon,4)=&weaponHandle;field<void*>(thingWeapon,0x70)=base;
        CIntelligentPointer<CThing>* attached=new(particle+0x1c/4) CIntelligentPointer<CThing>(static_cast<CThing*>(0));
        CCharString* attachedName=new(particle+0x28/4) CCharString("");
        objectCreations=deviceBuilds=activations=0;
#endif
        if(caseID==0)exerciseIndicatorOwners(parent,combat,carry);
        meleeCalls=defCalls=carryingCalls=creates=attachments=0;
        reinterpret_cast<CTCAICreatureWillPowerIndicator*>(state)->CTCAICreatureWillPowerIndicator::FrameUpdate();
        bool ticking=hasCombat&&inMelee&&!powered, search=ticking&&timer<=3&&(!hasOld||deadOld)&&show;
        bool carryQuery=search&&hasDef&&hasEffect&&hasCarry, create=carryQuery&&weaponLive, attach=create&&spawn;
#ifndef FABLE_TEST_WITH_INDICATOR_OWNERS
        check(meleeCalls==unsigned(hasCombat) && carryingCalls==unsigned(carryQuery),1);
#endif
        check(defCalls==unsigned(search)&&creates==unsigned(create)&&attachments==unsigned(attach),1);
        check(field<bool>(state,0xc)==(powered||(ticking&&timer<=0)),2);
        check(field<long>(state,0x10)==timer-(ticking&&timer>0),3);
        check(field<void*>(state,0x1d)==(attach?&newLink:(hasOld?&oldLink:0)),4);
        check(oldLink.refs==4-unsigned(attach&&hasOld)&&newLink.refs==5+unsigned(attach),5);
#ifdef FABLE_TEST_WITH_INDICATOR_EMITTERS
        check(objectCreations==unsigned(attach)&&deviceBuilds==objectCreations&&activations==objectCreations,51);
        check(weaponHandle.refs==9+unsigned(attach),52);
        attached->~CIntelligentPointer<CThing>();attachedName->~CCharString();
        check(weaponHandle.refs==9,53);
#endif
        check(field<unsigned>(special,4)==6&&field<unsigned>(base,4)==4&&StringCount::live()==0,6);
        applied+=attach;reachedCreate+=create;lookups+=search;
    }
    check(applied&&reachedCreate>applied&&lookups>reachedCreate,7);
    printf("10240 cases, %u definition searches, %u create calls, %u attachments\n007e0f20_TEST PASS\n",lookups,reachedCreate,applied);
    return 0;
}

long CCharString::NoStrings = 0;
const char CCharString::NullChar = 0;
#ifndef FABLE_TEST_WITH_INDICATOR_OWNERS
inline CCharString::CCharString(const char* text,long length)
{
    ++NoStrings;
    PStringData = reinterpret_cast<CCharStringData*>(calloc(1, sizeof(CCharStringData)));
    field<const char*>(PStringData,0) = text;
    field<unsigned long>(PStringData,4) = length < 0 ? strlen(text) : length;
}
inline CCharString::~CCharString()
{
    free(PStringData);
    --NoStrings;
}
#endif
// Reflected CRC-32 table for the compiled CCRC::Calc.
extern const unsigned long CRC32TAB[256] = {
    0x00000000ul, 0x77073096ul, 0xee0e612cul, 0x990951baul, 0x076dc419ul, 0x706af48ful, 0xe963a535ul, 0x9e6495a3ul,
    0x0edb8832ul, 0x79dcb8a4ul, 0xe0d5e91eul, 0x97d2d988ul, 0x09b64c2bul, 0x7eb17cbdul, 0xe7b82d07ul, 0x90bf1d91ul,
    0x1db71064ul, 0x6ab020f2ul, 0xf3b97148ul, 0x84be41deul, 0x1adad47dul, 0x6ddde4ebul, 0xf4d4b551ul, 0x83d385c7ul,
    0x136c9856ul, 0x646ba8c0ul, 0xfd62f97aul, 0x8a65c9ecul, 0x14015c4ful, 0x63066cd9ul, 0xfa0f3d63ul, 0x8d080df5ul,
    0x3b6e20c8ul, 0x4c69105eul, 0xd56041e4ul, 0xa2677172ul, 0x3c03e4d1ul, 0x4b04d447ul, 0xd20d85fdul, 0xa50ab56bul,
    0x35b5a8faul, 0x42b2986cul, 0xdbbbc9d6ul, 0xacbcf940ul, 0x32d86ce3ul, 0x45df5c75ul, 0xdcd60dcful, 0xabd13d59ul,
    0x26d930acul, 0x51de003aul, 0xc8d75180ul, 0xbfd06116ul, 0x21b4f4b5ul, 0x56b3c423ul, 0xcfba9599ul, 0xb8bda50ful,
    0x2802b89eul, 0x5f058808ul, 0xc60cd9b2ul, 0xb10be924ul, 0x2f6f7c87ul, 0x58684c11ul, 0xc1611dabul, 0xb6662d3dul,
    0x76dc4190ul, 0x01db7106ul, 0x98d220bcul, 0xefd5102aul, 0x71b18589ul, 0x06b6b51ful, 0x9fbfe4a5ul, 0xe8b8d433ul,
    0x7807c9a2ul, 0x0f00f934ul, 0x9609a88eul, 0xe10e9818ul, 0x7f6a0dbbul, 0x086d3d2dul, 0x91646c97ul, 0xe6635c01ul,
    0x6b6b51f4ul, 0x1c6c6162ul, 0x856530d8ul, 0xf262004eul, 0x6c0695edul, 0x1b01a57bul, 0x8208f4c1ul, 0xf50fc457ul,
    0x65b0d9c6ul, 0x12b7e950ul, 0x8bbeb8eaul, 0xfcb9887cul, 0x62dd1ddful, 0x15da2d49ul, 0x8cd37cf3ul, 0xfbd44c65ul,
    0x4db26158ul, 0x3ab551ceul, 0xa3bc0074ul, 0xd4bb30e2ul, 0x4adfa541ul, 0x3dd895d7ul, 0xa4d1c46dul, 0xd3d6f4fbul,
    0x4369e96aul, 0x346ed9fcul, 0xad678846ul, 0xda60b8d0ul, 0x44042d73ul, 0x33031de5ul, 0xaa0a4c5ful, 0xdd0d7cc9ul,
    0x5005713cul, 0x270241aaul, 0xbe0b1010ul, 0xc90c2086ul, 0x5768b525ul, 0x206f85b3ul, 0xb966d409ul, 0xce61e49ful,
    0x5edef90eul, 0x29d9c998ul, 0xb0d09822ul, 0xc7d7a8b4ul, 0x59b33d17ul, 0x2eb40d81ul, 0xb7bd5c3bul, 0xc0ba6cadul,
    0xedb88320ul, 0x9abfb3b6ul, 0x03b6e20cul, 0x74b1d29aul, 0xead54739ul, 0x9dd277aful, 0x04db2615ul, 0x73dc1683ul,
    0xe3630b12ul, 0x94643b84ul, 0x0d6d6a3eul, 0x7a6a5aa8ul, 0xe40ecf0bul, 0x9309ff9dul, 0x0a00ae27ul, 0x7d079eb1ul,
    0xf00f9344ul, 0x8708a3d2ul, 0x1e01f268ul, 0x6906c2feul, 0xf762575dul, 0x806567cbul, 0x196c3671ul, 0x6e6b06e7ul,
    0xfed41b76ul, 0x89d32be0ul, 0x10da7a5aul, 0x67dd4accul, 0xf9b9df6ful, 0x8ebeeff9ul, 0x17b7be43ul, 0x60b08ed5ul,
    0xd6d6a3e8ul, 0xa1d1937eul, 0x38d8c2c4ul, 0x4fdff252ul, 0xd1bb67f1ul, 0xa6bc5767ul, 0x3fb506ddul, 0x48b2364bul,
    0xd80d2bdaul, 0xaf0a1b4cul, 0x36034af6ul, 0x41047a60ul, 0xdf60efc3ul, 0xa867df55ul, 0x316e8eeful, 0x4669be79ul,
    0xcb61b38cul, 0xbc66831aul, 0x256fd2a0ul, 0x5268e236ul, 0xcc0c7795ul, 0xbb0b4703ul, 0x220216b9ul, 0x5505262ful,
    0xc5ba3bbeul, 0xb2bd0b28ul, 0x2bb45a92ul, 0x5cb36a04ul, 0xc2d7ffa7ul, 0xb5d0cf31ul, 0x2cd99e8bul, 0x5bdeae1dul,
    0x9b64c2b0ul, 0xec63f226ul, 0x756aa39cul, 0x026d930aul, 0x9c0906a9ul, 0xeb0e363ful, 0x72076785ul, 0x05005713ul,
    0x95bf4a82ul, 0xe2b87a14ul, 0x7bb12baeul, 0x0cb61b38ul, 0x92d28e9bul, 0xe5d5be0dul, 0x7cdcefb7ul, 0x0bdbdf21ul,
    0x86d3d2d4ul, 0xf1d4e242ul, 0x68ddb3f8ul, 0x1fda836eul, 0x81be16cdul, 0xf6b9265bul, 0x6fb077e1ul, 0x18b74777ul,
    0x88085ae6ul, 0xff0f6a70ul, 0x66063bcaul, 0x11010b5cul, 0x8f659efful, 0xf862ae69ul, 0x616bffd3ul, 0x166ccf45ul,
    0xa00ae278ul, 0xd70dd2eeul, 0x4e048354ul, 0x3903b3c2ul, 0xa7672661ul, 0xd06016f7ul, 0x4969474dul, 0x3e6e77dbul,
    0xaed16a4aul, 0xd9d65adcul, 0x40df0b66ul, 0x37d83bf0ul, 0xa9bcae53ul, 0xdebb9ec5ul, 0x47b2cf7ful, 0x30b5ffe9ul,
    0xbdbdf21cul, 0xcabac28aul, 0x53b39330ul, 0x24b4a3a6ul, 0xbad03605ul, 0xcdd70693ul, 0x54de5729ul, 0x23d967bful,
    0xb3667a2eul, 0xc4614ab8ul, 0x5d681b02ul, 0x2a6f2b94ul, 0xb40bbe37ul, 0xc30c8ea1ul, 0x5a05df1bul, 0x2d02ef8dul,
};
#ifndef FABLE_TEST_WITH_INDICATOR_OWNERS
inline CBaseIntelligentPointer::~CBaseIntelligentPointer()
{
    Link* p=field<Link*>(this,4);
    if (p) --p->refs;
}
inline CBaseIntelligentPointer::CBaseIntelligentPointer(){field<Link*>(this,4)=0;}
template<> inline CIntelligentPointer<CThing>::CIntelligentPointer(CThing* p)
{
    Link* h=p ? field<Link*>(p,4) : 0;
    field<Link*>(this,4)=h;
    if (h) ++h->refs;
}
template<> inline CIntelligentPointer<CThing>& CIntelligentPointer<CThing>::operator=(const CIntelligentPointer<CThing>& rhs)
{
    Link*& before=field<Link*>(this,4);
    Link* after=field<Link*>(const_cast<CIntelligentPointer<CThing>*>(&rhs),4);
    if (after) ++after->refs;
    if (before) --before->refs;
    before=after;
    return *this;
}
inline const C3DVector& CThing::GetPos() const
{
    return field<C3DVector>(field<void*>(const_cast<CThing*>(this),0x60),12);
}

#endif

struct IndicatorDefinitionAccess : CDefinitionManager { using CDefinitionManager::GetPDefFromGlobalIndex; };
static void exerciseIndicatorOwners(void* parent,void* combat,void* carrying) {
    CTCCombat& stats=*static_cast<CTCCombat*>(combat);
    check(stats.IsInMelee()==inMelee,31);
    CTCCarrying& slots=*static_cast<CTCCarrying*>(carrying);
    check(slots.GetThingInPrimarySlot()==weapon,32);
    const C3DVector& origin=static_cast<CThing*>(parent)->GetPos();
    check(origin.X==pos.X && origin.Y==pos.Y && origin.Z==pos.Z,33);
    {
        CDefPointer<CDefClassBase> def=static_cast<IndicatorDefinitionAccess*>(manager)->GetPDefFromGlobalIndex(41);
        check(field<void*>(&def,0)==specialDef,39);
    }
    CCharString attachName("weapon_pos_a");
    check(!strcmp(attachName.GetAsCharArray(),"weapon_pos_a"),34);
#ifndef FABLE_TEST_WITH_INDICATOR_EMITTERS
    check(CTCDParticleEmitter::Create(257,pos,false)==(spawn?emitter:0),35);
    static_cast<CTCDParticleEmitter*>(driver)->AttachToThing(*static_cast<CThing*>(weapon),12,attachName,0,0);
#endif
    unsigned long obj[128]={0};
    Link handle={obj,4};field<Link*>(obj,4)=&handle;
    {
        CIntelligentPointer<CThing> strong(reinterpret_cast<CThing*>(obj));check(handle.refs==5,36);
        CIntelligentPointer<CThing> another(static_cast<CThing*>(0));
        another=strong;
        check(handle.refs==6 && field<Link*>(&another,4)==&handle,37);
    }
    check(handle.refs==4,38);
}
