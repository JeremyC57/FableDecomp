#define FABLE_TEST_LINK_SUBJECT
#ifdef FABLE_TEST_WITH_CHARGE_OWNERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#endif
#define FABLE_TEST_BATTLE_CHARGE_ACCESS
#define FABLE_RETAIL_DEFINITION_INDEX_OWNER
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATESUBDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATEDEF
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CDEFPOINTER_POINTER_CTOR_ADOPT

// CTCBattleCharge::CreateStartUpEffect() -- set up battle charge particles and sound.
// Linked target: ?CreateStartUpEffect@CTCBattleCharge@@AAEXXZ
// Retail: 0x007A76F0, 1239 bytes, thiscall.
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_GFDEBUGDYNAMICCAST
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE
#define FABLE_RETAIL_CTCBATTLECHARGE_STARTUP_PASS24
#define FABLE_RETAIL_CSPECIALABILITIESBATTLECHARGEDEF_STARTUP_PASS24
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_STLP_BITSET_INDEX
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/ThingAlive.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CTCBattleCharge.h"
#include "engine/_quarantine/CSpecialAbilitiesBattleChargeDef.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct ChargeTestAccess { static void run(CTCBattleCharge& c){c.CreateStartUpEffect();} };
template<class T> static T& at(void* p,unsigned o){return *reinterpret_cast<T*>(static_cast<unsigned char*>(p)+o);}
struct Blob{unsigned char data[512];};
struct Record{void* item;unsigned refs;};
struct Pair{ETCInterfaceType id; CTCDParticleEmitter* driver;};
struct Node{unsigned color;Node *parent,*left,*right;unsigned long key;long value;};
static Blob self,parent,target,old,base,special,manager,physics,emitters[3];
#ifdef FABLE_TEST_WITH_CHARGE_OWNERS
struct ChargeDriverStorage {
    unsigned prefix[7];
    CIntelligentPointer<CThing> attachedThing;
    unsigned attachmentFlags;
    CCharString attachmentName;
    unsigned rest[117];
    ChargeDriverStorage():attachedThing(static_cast<CThing*>(0)),attachmentFlags(0){
        memset(prefix,0,sizeof(prefix));memset(rest,0,sizeof(rest));
    }
};
static ChargeDriverStorage* drivers;
#else
static Blob drivers[3];
#endif
static Record rec[5];static Pair components[3];static unsigned cases,cfg,available,created,live,level,noises,loads,lookups,spawns,attached,oriented,enabled,facings;
static unsigned char info[16],entry[16];static void* rows[2];static void* physicsTable[71];static void* baseTable[15];
static C3DVector parentPos(0,0,0),targetPos(0,0,0),facing(0,0,0),over(0,0,0),expected(0,0,0);
static void verify(bool ok,int line){if(!ok){printf("case %u flags %u,%u,%u,%u level %u assertion %d\n",cases,cfg,available,created,live,level,line);exit(1);}}
#define CHECK(x) verify((x),__LINE__)
static bool same(const C3DVector& a,const C3DVector& b){return a.X==b.X&&a.Y==b.Y&&a.Z==b.Z;}
static Record* getRecord(void* object){if(!object)return 0;for(int i=0;i<5;++i)if(rec[i].item==object)return rec+i;CHECK(false);return 0;}
#ifndef FABLE_TEST_WITH_CHARGE_OWNERS
inline CBaseIntelligentPointer::CBaseIntelligentPointer(){at<Record*>(this,4)=0;}
inline CBaseIntelligentPointer::~CBaseIntelligentPointer(){Record* p=at<Record*>(this,4);if(p)--p->refs;}
inline void CBaseIntelligentPointer::SetPItem(CBaseObject* object){Record*& dest=at<Record*>(this,4);Record* next=getRecord(object);if(next)++next->refs;if(dest)--dest->refs;dest=next;}
#endif
long CCharString::NoStrings=0;
const char CCharString::NullChar=0;
#ifndef FABLE_TEST_WITH_CHARGE_OWNERS
inline const CCharString& CCharString::operator=(const char* text){at<const char*>(PStringData,0)=text;at<unsigned>(PStringData,4)=strlen(text);return *this;}
inline CCharString::CCharString(const char* text,long length){++NoStrings;PStringData=reinterpret_cast<CCharStringData*>(calloc(1,sizeof(CCharStringData)));at<const char*>(PStringData,0)=text;at<unsigned>(PStringData,4)=length<0?strlen(text):length;}
inline CCharString::~CCharString(){free(PStringData);--NoStrings;}
#endif
struct StringCount:CCharString{static long count(){return NoStrings;}};
#ifndef FABLE_TEST_WITH_CHARGE_OWNERS
inline const C3DVector& CThing::GetPos()const{if(this==reinterpret_cast<CThing*>(&parent))return parentPos;CHECK(this==reinterpret_cast<CThing*>(&target));return targetPos;}
inline void CThingCreatureBase::MakeNoise(const CCharString& name){CHECK(this==reinterpret_cast<CThingCreatureBase*>(&parent)&&!strcmp(name.GetAsCharArray(),"SIMPLE_NOISE"));++noises;}
inline void CDefinitionManager::LoadDef(unsigned long ix)const{CHECK(this==reinterpret_cast<CDefinitionManager*>(&manager)&&ix==1);++loads;}
inline CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index) {
    LoadDef(index);
    return InstantiatedDefs[index]->PDef;
}
#endif
static const void* __fastcall definition(void* object,void*,const CCharString& type){
#ifdef FABLE_TEST_WITH_CHARGE_OWNERS
    if(!strcmp(type.GetAsCharArray(),"CEntitySoundDef")){CHECK(object==&base);return 0;}
#endif
    CHECK(object==&base && !strcmp(type.GetAsCharArray(),"CSpecialEffectsDef"));++lookups;return cfg&16?info:0;}
static C3DVector* __fastcall getFacing(void* object,void*,C3DVector* out){CHECK(object==&physics);++facings;*out=facing;return out;}
static int emitterID(CTCDParticleEmitter* self){for(int i=0;i<3;++i)if(self==reinterpret_cast<CTCDParticleEmitter*>(drivers+i))return i;CHECK(false);return -1;}
#ifndef FABLE_TEST_WITH_CHARGE_OWNERS
inline CThing* FABLE_FASTCALL CTCDParticleEmitter::Create(long effect,const C3DVector& where,bool initial){
    unsigned index=unsigned(effect-91);CHECK(index<3 && same(where,parentPos)&&!initial && !(spawns&(1u<<index)));spawns|=1u<<index;
    return created&(1u<<index)?reinterpret_cast<CThing*>(emitters+index):0;
}
inline void CTCDParticleEmitter::AttachToThing(CThing& object,long type,const CCharString& tag,long slot,float offset){
    int id=emitterID(this);CHECK(&object==reinterpret_cast<CThing*>(&parent)&&type==(id?8:40)&&!*tag.GetAsCharArray()&&slot==0&&offset==0);
    CHECK(!(attached&(1u<<id)));attached|=1u<<id;
}
inline void CTCDParticleEmitter::SetEmitterOrientation(const CRightHandedSet& set){
    int id=emitterID(this);CHECK((attached&(1u<<id))&&!(oriented&(1u<<id))&&same(set.GetForward(),expected)&&same(set.GetUp(),C3DVector(0,0,1)));oriented|=1u<<id;
}
inline void CTCDParticleEmitter::SetAlwaysUpdate(bool b){int id=emitterID(this);CHECK(b&&(oriented&(1u<<id))&&!(enabled&(1u<<id)));enabled|=1u<<id;}
#endif
static unsigned long hash(const char* p){unsigned long v=0;while(*p){v^=(unsigned char)*p++;for(int bit=0;bit<8;++bit)v=(v>>1)^(v&1?0xedb88320ul:0ul);}return v;}
#ifndef FABLE_TEST_WITH_CHARGE_OWNERS
struct ChargeDefinitionAccess:CDefinitionManager {using CDefinitionManager::LoadDef;using CDefinitionManager::GetPDefFromGlobalIndex;};
struct ChargeHandleAccess:CBaseIntelligentPointer {using CBaseIntelligentPointer::SetPItem;};
static void checkChargeFixtures(){
    { ChargeHandleAccess handle;handle.SetPItem(0); }
    { CCharString name("SIMPLE_NOISE");reinterpret_cast<CThingCreatureBase*>(&parent)->MakeNoise(name);
      name="changed";CHECK(!strcmp(name.GetAsCharArray(),"changed")); }
    CHECK(&reinterpret_cast<CThing*>(&target)->GetPos()==&targetPos);
    reinterpret_cast<ChargeDefinitionAccess*>(&manager)->LoadDef(1);
    {CDefPointer<CDefClassBase> def=reinterpret_cast<ChargeDefinitionAccess*>(&manager)->GetPDefFromGlobalIndex(1);CHECK(def.Object==reinterpret_cast<CDefClassBase*>(&special));}
    created=1;CHECK(CTCDParticleEmitter::Create(91,parentPos,false)==reinterpret_cast<CThing*>(emitters));
    CTCDParticleEmitter& e=*reinterpret_cast<CTCDParticleEmitter*>(drivers);
    CCharString tag("");e.AttachToThing(*reinterpret_cast<CThing*>(&parent),40,tag,0,0.0f);
    C3DVector axes[2]={C3DVector(0,0,1),expected};e.SetEmitterOrientation(*reinterpret_cast<const CRightHandedSet*>(axes));e.SetAlwaysUpdate(true);
}
#endif
#ifdef FABLE_TEST_WITH_CHARGE_OWNERS
#include <new>
static Blob game,world,worldMap,things,targetPhysics,parameters[3],noiseBlob,chargeTracker;
struct ChargeTrackerNode {ChargeTrackerNode* next; ChargeTrackerNode* previous; void* table; Record* data;};
static ChargeTrackerNode trackHead;
static Pair trackerComponent;
static unsigned totalAttachedParticles;
static Record parentRecord={&parent,17};
static unsigned activeEmitter,spawnedObjects,compiledDrivers,activatedObjects,noiseObjects,noiseOwners;
static void* worldTable[14],*mapTable[17];
extern "C" void* indicatorMainComponent(){return &game;}
extern "C" void* indicatorThingContext(){return &things;}
extern "C" void bindIndicatorManager(void*);
static const void* __fastcall peekChargeMap(const void* self,void*){CHECK(self==&world);return &worldMap;}
static long __fastcall chargeMapNumber(const void* self,void*,const C3DVector& pos){
    CHECK(self==&worldMap && same(pos,parentPos));unsigned remainder=available&~spawns;
    CHECK(remainder);activeEmitter=(remainder&1)?0:(remainder&2)?1:2;
    spawns|=1u<<activeEmitter;return (created&(1u<<activeEmitter))?5:0;
}
extern "C" long indicatorDefinitionIndex(const void* self,const char* name){
    CHECK(self==&manager);
    if(!strcmp(name,"SIMPLE_NOISE")){++noises;return 35;}
    CHECK(!strcmp(name,"PARTICLE_EMITTER_NORMAL"));return 65;
}
extern "C" void* chargeNoiseCreate(long id,const C3DVector& pos,float radius){
    CHECK(id==35 && same(pos,parentPos) && radius==-1.0f);++noiseObjects;return &noiseBlob;
}
extern "C" void chargeNoiseCreator(const void* noise,const void* creator){CHECK(noise==&noiseBlob && creator==&parent);++noiseOwners;}
extern "C" void* indicatorCreateThing(long id,long category,long map,bool on){
    CHECK(id==65 && category==4 && map==5 && on && (created&(1u<<activeEmitter)));spawnedObjects|=1u<<activeEmitter;return emitters+activeEmitter;
}
extern "C" void indicatorConstruct(void* obj,long id,const C3DVector& pos,bool load,bool force){
    CHECK(obj==drivers+activeEmitter && id==91+activeEmitter && same(pos,parentPos) && !load && !force);
    compiledDrivers|=1u<<activeEmitter;
}
extern "C" bool indicatorActivate(void* self){CHECK(self==emitters+activeEmitter);activatedObjects|=1u<<activeEmitter;return true;}
extern "C" void indicatorAttached(void* self,bool force,float blend){
    unsigned i=activeEmitter;
    CHECK(self==drivers+i && force && blend==1.0f && (at<unsigned char>(self,0x45)&1));
    CHECK(at<long>(self,0x24)==(i?8:40) && at<long>(self,0x2c)==0 && at<float>(self,0x30)==0.0f);
    CHECK(at<Record*>(self,0x20)==&parentRecord && !*at<CCharString>(self,0x28).GetAsCharArray());
    CHECK(!(attached&(1u<<i)));attached|=1u<<i;
}
extern "C" void* indicatorSoundDef(void* def){CHECK(def==&base);return 0;}
static void setupCharge(){
    static unsigned loader[16], queue[2], player[96], playerManager[16];
    static void* players[1]={player};
    queue[0]=reinterpret_cast<unsigned>(queue);at<void*>(loader,0x14)=queue;
    at<void*>(&worldMap,0xbc)=loader;at<void*>(&things,0x30)=playerManager;
    at<void*>(playerManager,0xc)=players;at<void*>(playerManager,0x10)=players+1;
    worldTable[13]=reinterpret_cast<void*>(&peekChargeMap);mapTable[16]=reinterpret_cast<void*>(&chargeMapNumber);
    at<void*>(&world,0)=worldTable;at<void*>(&worldMap,0)=mapTable;
    at<void*>(&game,0x24)=&world;at<void*>(&things,0x28)=&worldMap;at<void*>(&things,0x20)=&manager;
    at<void*>(&parent,4)=&parentRecord;at<void*>(&parent,0x70)=&base;at<void*>(&target,0x60)=&targetPhysics;bindIndicatorManager(&manager);
    trackerComponent.id=TCI_PARTICLE_ATTACHMENT_TRACKER;trackerComponent.driver=reinterpret_cast<CTCDParticleEmitter*>(&chargeTracker);
    at<void*>(&parent,0x44)=&trackerComponent;at<void*>(&parent,0x48)=&trackerComponent+1;at<void*>(&chargeTracker,0xc)=&trackHead;
    for(unsigned i=0;i<5;++i)at<Record*>(rec[i].item,4)=rec+i;
    for(unsigned j=0;j<3;++j){at<void*>(drivers+j,4)=emitters+j;at<void*>(emitters+j,0x5c)=drivers+j;at<unsigned>(emitters+j,0x28)|=1u<<11;}
}
#endif
int main(){
#ifdef FABLE_TEST_WITH_CHARGE_OWNERS
    ChargeDriverStorage storage[3];drivers=storage;
    CHECK(sizeof(ChargeDriverStorage)==sizeof(Blob));
#endif
    baseTable[14]=reinterpret_cast<void*>(&definition);physicsTable[70]=reinterpret_cast<void*>(&getFacing);at<void*>(&base,0)=baseTable;at<void*>(&physics,0)=physicsTable;
    at<void*>(&parent,0x60)=&physics;at<void*>(&self,4)=&parent;at<void*>(&self,0x14)=&base;at<void*>(&base,0x1c)=&manager;at<unsigned>(&base,4)=4;at<unsigned>(&special,4)=7;
    at<long>(info,0)=1;at<void*>(&manager,0xa4)=rows;rows[1]=entry;at<void*>(entry,0xc)=&special;
    rec[0].item=&old;rec[1].item=&target;
    for(int j=0;j<3;++j){rec[2+j].item=emitters+j;components[j].id=TCI_PARTICLE_EMITTER;components[j].driver=reinterpret_cast<CTCDParticleEmitter*>(drivers+j);
        at<Pair*>(emitters+j,0x44)=components+j;at<Pair*>(emitters+j,0x48)=components+j+1;at<unsigned>(emitters+j,0x20+4*(TCI_PARTICLE_EMITTER/32))=1u<<(TCI_PARTICLE_EMITTER%32);}
#ifndef FABLE_TEST_WITH_CHARGE_OWNERS
    checkChargeFixtures();
#else
    setupCharge();
#endif
    static const char* shield[]={"SHIELD_EFFECT_01","SHIELD_EFFECT_02","SHIELD_EFFECT_03","SHIELD_EFFECT_04"};
    for(level=0;level<5;++level)for(cfg=0;cfg<32;++cfg)for(available=0;available<8;++available)for(created=0;created<8;++created)for(live=0;live<8;++live){
        ++cases;unsigned shape=(cases>>8)&15;parentPos=C3DVector(2+float(shape),-3,1);targetPos=C3DVector(8,7+float(shape),4);facing=C3DVector(5,-2,4);over=C3DVector(-2,3,float(shape));
        at<unsigned char>(&target,0x91)=(cfg&1)?0:1;at<Record*>(&self,0x10)=(cfg&2)?rec+1:0;at<bool>(&self,0x2e)=(cfg&4)!=0;at<bool>(&self,0x88)=(cfg&8)!=0;at<C3DVector>(&self,0x2f)=over;at<long>(&self,0x40)=level;
        bool useOverride=(cfg&4)&&!(cfg&8),useTarget=(cfg&3)==3;expected=useOverride?over:useTarget?C3DVector(targetPos.X-parentPos.X,targetPos.Y-parentPos.Y,targetPos.Z-parentPos.Z):facing;
        Node header={0},nodes[3]={0};at<Node*>(&special,0x28)=&header;
        const char* names[]={shield[level<4?level:0],"LEFT_FEET_EFFECT","RIGHT_FEET_EFFECT"};
        for(int i=0;i<5;++i)rec[i].refs=10;
        for(int i=0;i<3;++i){
            at<Record*>(&self,0x54+8*i)=rec;at<bool>(emitters+i,0x91)=(live&(1u<<i))==0;
            if(available&(1u<<i)){Node& n=nodes[i];n.key=hash(names[i]);n.value=91+i;Node** loc=&header.parent;Node* p=&header;while(*loc){p=*loc;loc=n.key<p->key?&p->left:&p->right;}n.parent=p;*loc=&n;}
        }
        noises=loads=lookups=spawns=attached=oriented=enabled=facings=0;
#ifdef FABLE_TEST_WITH_CHARGE_OWNERS
        at<C3DVector>(&physics,12)=parentPos;at<C3DVector>(&targetPhysics,12)=targetPos;
        spawnedObjects=compiledDrivers=activatedObjects=noiseObjects=noiseOwners=0;
        bool hasTracker=(cfg&4)!=0;
        at<unsigned>(&parent,0x38)=hasTracker?1u<<24:0;trackHead.next=trackHead.previous=&trackHead;
        for(unsigned di=0;di<3;++di) {
            at<void*>(drivers+di,0x3c)=parameters+di;at<unsigned char>(drivers+di,0x44)=1;at<unsigned char>(drivers+di,0x45)=0;
            memset(parameters+di,0,sizeof(Blob));

        }
#endif
        ChargeTestAccess::run(*reinterpret_cast<CTCBattleCharge*>(&self));
        unsigned mask=cfg&16?available:0;
#ifdef FABLE_TEST_WITH_CHARGE_OWNERS
        CHECK(spawnedObjects==(mask&created) && compiledDrivers==spawnedObjects && activatedObjects==spawnedObjects);
        CHECK(noises==1 && noiseObjects==1 && noiseOwners==1 && lookups==1 && spawns==mask);
        CHECK(parentRecord.refs==17+unsigned((attached&1)!=0)+unsigned((attached&2)!=0)+unsigned((attached&4)!=0));
        for(unsigned device=0;device<3;++device){
            if(attached&(1u<<device)){
                const CRightHandedSet& pose=at<CRightHandedSet>(parameters+device,0x10);
                CHECK(same(pose.GetForward(),expected) && same(pose.GetUp(),C3DVector(0,0,1)));oriented|=1u<<device;
                CHECK((at<unsigned char>(drivers+device,0x45)&2) && at<bool>(parameters+device,3));enabled|=1u<<device;
            }else CHECK(!(at<unsigned char>(drivers+device,0x45)&2) && !at<bool>(parameters+device,3));
            drivers[device].attachedThing.SetPItem(0);
        }
        ChargeTrackerNode* node=trackHead.next;ChargeTrackerNode* previous=&trackHead;
        for(unsigned ti=0;ti<3;++ti)if(hasTracker && (attached&(1u<<ti))) {
            CHECK(node!=&trackHead && node->previous==previous && node->data==rec+2+ti);
            CHECK(node->data->item==emitters+ti && node->data->refs==12);++totalAttachedParticles;previous=node;node=node->next;
        }
        CHECK(node==&trackHead && trackHead.previous==previous);
        while(trackHead.next!=&trackHead){
            node=trackHead.next;trackHead.next=node->next;
            at<CBaseIntelligentPointer>(node,8).~CBaseIntelligentPointer();free(node);
        }
        CHECK(parentRecord.refs==17);
#else
        CHECK(noises==1&&lookups==1&&loads==unsigned((cfg&16)!=0)&&spawns==mask);
#endif
        CHECK(facings==unsigned((cfg&16)&&!useOverride&&!useTarget));CHECK(attached==(mask&created&live)&&oriented==attached&&enabled==attached);
        unsigned oldReferences=10;
        for(int i=0;i<3;++i){bool assigned=(mask&(1u<<i))!=0,exists=assigned&&(created&(1u<<i));Record* result=assigned?(exists?rec+2+i:0):rec;
            CHECK(at<Record*>(&self,0x54+8*i)==result && rec[2+i].refs==10u+unsigned(exists));if(assigned)--oldReferences;}
        CHECK(rec[0].refs==oldReferences&&rec[1].refs==10&&at<unsigned>(&base,4)==4&&at<unsigned>(&special,4)==7);
#ifdef FABLE_TEST_WITH_CHARGE_OWNERS
        CHECK(StringCount::count()==3);
#else
        CHECK(StringCount::count()==0);
#endif
    }
#ifdef FABLE_TEST_WITH_CHARGE_OWNERS
    CHECK(totalAttachedParticles>0);printf("%u real particle tracker insertions\n",totalAttachedParticles);
#endif
    printf("%u optimized battle-charge effect cases\n007a76f0_TEST PASS\n",cases);return 0;
}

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
