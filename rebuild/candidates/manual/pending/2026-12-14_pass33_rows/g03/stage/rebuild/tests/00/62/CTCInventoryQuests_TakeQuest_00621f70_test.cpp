#ifdef FABLE_TEST_WITH_QUEST_ACTIVATION
#define FABLE_TEST_WITH_QUEST_CAMERA
#endif
#ifdef FABLE_TEST_WITH_QUEST_CAMERA
#define FABLE_TEST_WITH_QUEST_UI
#endif
#ifdef FABLE_TEST_WITH_QUEST_UI
#define FABLE_TEST_WITH_QUEST_CARD_OWNERS
#endif
#ifdef FABLE_TEST_WITH_QUEST_CARD_OWNERS
#define FABLE_TEST_WITH_QUEST_SEARCH
#endif
#ifdef FABLE_TEST_WITH_QUEST_SEARCH
#define FABLE_TEST_WITH_QUEST_OWNERS
#include <new>
#endif
#define FABLE_TEST_LINK_SUBJECT
// Test the production quest-selection ABI against independent inventory, UI
// and camera services. The executable also links the original STL tree owners.
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

static unsigned currentCase;
#undef assert
#define assert(condition) do { if (!(condition)) { std::printf("case %u line %d: %s\n",currentCase,__LINE__,#condition); std::fflush(stdout); std::abort(); } } while (0)

#define FABLE_TEST_DECLARATIONS_00621F70
#include "00621f70.cpp"

struct Object { unsigned long word[128]; };
template<class T> T& field(Object& object, int offset) {
    return *reinterpret_cast<T*>(reinterpret_cast<unsigned char*>(&object)+offset);
}
template<class T> struct Vector { T* first; T* last; T* end; };
struct ComponentEntry { long type; Object* component; };
struct ObjectRecord { Object* item; unsigned refs; };
struct Handle { void** table; ObjectRecord* record; };
struct Counted { Object* item; void* info; };
struct Pos { float x,y,z; };
struct Node { unsigned colour; Node* parent; Node* left; Node* right; Object* key; Object* value; };
struct Map { Node* header; unsigned count; unsigned char compare; };

static Object inventory,building,centre,questManager,world,searchTools,hero,door,physics,camera,manager;
static Object things[4],cards[4],entries[4],lastChild[4];
static ComponentEntry components[5];
static ObjectRecord records[5]; static Handle handles[5]; static void* handleTable[1];
static void* inventoryTable[96],*cameraTable[24],*physicsTable[90],*menuTable[100],*childTable[100];
static Counted children[4][2]; static Vector<Counted> childVectors[4];
static Pos heroPosition,doorPosition;
static Node header; static Node* allocated[4];
#ifdef FABLE_TEST_WITH_QUEST_OWNERS
static Object doorPhysics,thingContext;
extern "C" void* questThingManager(){return &thingContext;}
long CCharString::NoStrings=0;const char CCharString::NullChar=0;
struct QuestStringStats : CCharString {static long count(){return NoStrings;}};
#endif
static unsigned flags,orientation,chosen,layout,cardsRead,lookups,activations,featActivations,strings,stringsDestroyed;
static unsigned removed,reset,turned,checked,menuRemovals,disabled,closed,refreshed,releases,searches,childQueries;
extern "C" { Object* questSingleton=&questManager; unsigned long unusedFixtureData[64]; }
static int indexOf(Object* thing, Object* array) {
    for(int i=0;i<4;++i) if(thing==array+i) return i;
    assert(false);return -1;
}
extern "C" Object* __fastcall getBuilding(Object* self,void*) {
    assert(self==&inventory);
    return lookups++ && (flags&8) ? 0 : &building;
}
extern "C" bool __fastcall getCards(Object* self,void*,Vector<Handle>* result) {
    assert(self==&centre && result->first==0 && result->last==0 && result->end==0);
    ++cardsRead;
    unsigned n=flags&1 ? 0 : 5;
    if(n) {
        result->first=(Handle*)malloc(n*sizeof(Handle));assert(result->first);
        result->last=result->end=result->first+n;
        memcpy(result->first,handles,n*sizeof(Handle));
    }
    return n!=0;
}
extern "C" void* __fastcall releaseItem(Handle* ptr,void*,unsigned destroy) {
    assert(!destroy && ptr->table==handleTable);++releases;
#ifdef FABLE_TEST_WITH_QUEST_CARD_OWNERS
    if(ptr->record){--ptr->record->refs;ptr->record=0;}
#endif
    return ptr;
}
extern "C" bool __fastcall feat(Object* self,void*,Object* thing) {
    assert(self==&questManager && thing==things+chosen && (flags&16));
#ifdef FABLE_TEST_WITH_QUEST_OWNERS
    if(flags&8)field<void*>(inventory,0xb8)=0;
#endif
    ++featActivations;++activations;return !(flags&32);
}
extern "C" bool __fastcall quest(Object* self,void*,Object* thing,bool load) {
    assert(self==&questManager && thing==things+chosen && !(flags&16) && !load);
#ifdef FABLE_TEST_WITH_QUEST_OWNERS
    if(flags&8)field<void*>(inventory,0xb8)=0;
#endif
    ++activations;return !(flags&32);
}
extern "C" void __fastcall removeQuest(Object* self,void*,Object* thing) {
    assert(self==&centre && thing==things+chosen && !(flags&8));++removed;
}
extern "C" char** __fastcall stringInit(char** self,void*,char* value,long length) {
    assert(length==-1 && !strcmp(value,"GuildDoors"));*self=value;++strings;return self;
}
extern "C" char** __fastcall stringCopy(char** self,void*,char* const* value) {
    assert(!strcmp(*value,"GuildDoors"));*self=*value;++strings;return self;
}
extern "C" void __fastcall destroyString(char** self,void*) {
    assert(!strcmp(*self,"GuildDoors"));*self=0;++stringsDestroyed;
}
extern "C" Object* __fastcall getWorld(Object* self,void*) { assert(self==&inventory);return &world; }
extern "C" bool __fastcall firstThing(Object* search,void*,const char** filter,Object** out) {
#ifdef FABLE_TEST_WITH_QUEST_OWNERS
    const char* text=reinterpret_cast<const CCharString*>(filter)->GetAsCharArray();
#else
    const char* text=*filter;
#endif
    assert(search==&searchTools && !strcmp(text,"GuildDoors") && !*out);
    ++searches;if(flags&64) return false;
    *out=&door;return true;
}
extern "C" Pos* __fastcall position(Object* self,void*) {
    assert(self==&door || self==&hero);return self==&door ? &doorPosition : &heroPosition;
}
extern "C" void __fastcall facing(Object* self,void*,float angle) {
    assert(self==&physics && fabs(double(angle)-double(orientation*0.125f))<0.00001);++turned;
}
extern "C" bool __fastcall cameraManager(Object* self,void*,Object** out) {
    assert(self==&camera && !*out);*out=&manager;return true;
}
extern "C" void __fastcall resetCamera(Object* self,void*) { assert(self==&manager);++reset; }
extern "C" bool __fastcall available(Object* self,void*,Object* card) {
    int i=indexOf(card,cards);
    assert(self==&inventory && !(checked&(1u<<i)));checked|=1u<<i;
    return ((i+orientation)%4)==0;
}
extern "C" Vector<Counted>* __fastcall getChildren(Object* self,void*) {
    int i=indexOf(self,entries);++childQueries;return childVectors+i;
}
extern "C" int __fastcall type(Object* self,void*) {int i=indexOf(self,lastChild);return ((i+layout)%3) ? 8:6;}
extern "C" void __fastcall removeChild(Object* self,void*,unsigned long index) {
    int i=indexOf(self,entries);Vector<Counted>& v=childVectors[i];
    assert(v.last==v.first+index+1 && v.last!=v.first);--v.last;menuRemovals|=1u<<i;
}
extern "C" void __fastcall unavailable(Object* self,void*) {
    int i=indexOf(self,entries);assert(menuRemovals&(1u<<i));disabled|=1u<<i;
}
extern "C" void __fastcall closeEvent(Object* self,void*) {assert(self==&inventory);++closed;}
extern "C" void __fastcall initialise(Object* self,void*) {assert(self==&inventory);++refreshed;}

static void attach(Object& thing,ComponentEntry& e,long type,Object* tc) {
    Vector<ComponentEntry>& v=field<Vector<ComponentEntry> >(thing,0x44);
    e.type=type;e.component=tc;v.first=&e;v.last=v.end=&e+1;
    field<unsigned long>(thing,0x2c)=1ul<<(type-96);
}
#ifdef FABLE_TEST_WITH_QUEST_UI
static Object cardDefinitions[4];
static void* secondaryUI[5];
extern "C" void questUIStrings(char*,unsigned);
extern "C" bool questStarted(const void* manager,const char* name) {
    assert(manager==&questManager && strlen(name)==2 && name[0]=='q' && name[1]>='0' && name[1]<='3');
    unsigned card=name[1]-'0';assert(!(checked&(1u<<card)));checked|=1u<<card;return (card+orientation)%4!=0;
}
static bool __fastcall questInventoryScreen(void* self,void*) {
    assert(self==reinterpret_cast<char*>(&inventory)+0x130);++refreshed;return false;
}
static bool __fastcall questInventoryEnabled(void* self,void*){assert(self==&inventory);return false;}
static void setupQuestUI() {
    static char data[4][8]={{0,0,0,0,'q','0',0},{0,0,0,0,'q','1',0},{0,0,0,0,'q','2',0},{0,0,0,0,'q','3',0}};
    questUIStrings(data[0],sizeof(data));
    for(unsigned i=0;i<4;++i) {
        field<void*>(cards[i],0xc)=cardDefinitions+i;
        field<unsigned>(cardDefinitions[i],4)=7;
        field<long>(cardDefinitions[i],0x38)=8*i;
    }
    secondaryUI[3]=reinterpret_cast<void*>(&questInventoryScreen);field<void*>(inventory,0x130)=secondaryUI;
    inventoryTable[75]=reinterpret_cast<void*>(&questInventoryEnabled);
}
#endif
#ifdef FABLE_TEST_WITH_QUEST_CAMERA
static Object cameraMain,gamePlayer,players,display,renderer;
static ObjectRecord controlRecord={&hero,5};
static unsigned cameraStages;
static void* managerTable[32],*rendererTable[60],*roster[1];
static unsigned long locationNode[3];
extern "C" void* questCameraMain(){return &cameraMain;}
static void __fastcall questCameraFollow(void* self,void*,void* actor){assert(self==&manager&&actor==&hero&&cameraStages==0);cameraStages=1;}
static void __fastcall questCameraLook(void* self,void*,void* actor){assert(self==&manager&&actor==&hero&&cameraStages==1);cameraStages=2;}
extern "C" void questModeUpdated(const void* self,unsigned action){
    assert(self==&manager && cameraStages==1+action);++cameraStages;
    assert(field<float>(manager,0xf8)==heroPosition.z&&field<float>(manager,0xfc)==heroPosition.z+10);
    assert(field<unsigned char>(manager,0xb0)&&field<unsigned char>(manager,0xbc));
}
static void __fastcall questInvalidate(void* self,void*){assert(self==&renderer&&cameraStages==4);++cameraStages;}
static void __fastcall questCameraMoved(void* self,void*,bool fast,bool moved){assert(self==&renderer&&!fast&&moved&&cameraStages==5);++cameraStages;++reset;}
static void setupQuestCamera(){
    managerTable[27]=reinterpret_cast<void*>(&questCameraFollow);managerTable[28]=reinterpret_cast<void*>(&questCameraLook);
    rendererTable[56]=reinterpret_cast<void*>(&questCameraMoved);rendererTable[58]=reinterpret_cast<void*>(&questInvalidate);
    field<void*>(manager,0)=managerTable;field<void*>(renderer,0)=rendererTable;
    field<void*>(display,0x2c)=&renderer;field<void*>(cameraMain,0x28)=&display;field<void*>(cameraMain,0x1c)=&players;
    roster[0]=&gamePlayer;field<void*>(players,0xc)=roster;field<void*>(players,0x10)=roster+1;
    field<void*>(gamePlayer,0x30)=&controlRecord;
    locationNode[0]=locationNode[1]=reinterpret_cast<unsigned long>(locationNode);field<void*>(manager,0xac)=locationNode;
}
#endif
#ifdef FABLE_TEST_WITH_QUEST_ACTIVATION
static Object activationWorld,activationGUI,definitionManager;
static void* cardTable[32],*thingTable[20];
static Node prereqHeader;
static unsigned activationStages,events;
static unsigned char* raw(Object& o){return reinterpret_cast<unsigned char*>(&o);}
extern "C" void* questManagerInstance(){return &questManager;}
extern "C" void* questPlayerGUI(){return &activationGUI;}
extern "C" bool questScript(const void* self,const CCharString* script,long id,bool start,bool load){
    assert(self==&questManager && start && !load && activationStages==((flags&16)?1u:2u));
    if(flags&16){assert(id==3 && !script);++featActivations;}
    else assert(id==-1 && script==reinterpret_cast<const CCharString*>(raw(cards[chosen])+0x28));
    ++activations;activationStages=3;
    if(flags&8)field<void*>(inventory,0xb8)=0;
    return !(flags&32);
}
extern "C" void questActivationStep(unsigned step,const void* self,long id,const void* parameter){
    if(step==0){assert(!activationStages && self==raw(questManager)+0x74);activationStages=1;return;}
    if(step==1){assert(activationStages==1 && self==&questManager && !(flags&16));activationStages=2;}
    if(step==3){assert(activationStages==3 && self==raw(questManager)+0x5c);const Handle& h=*static_cast<const Handle*>(parameter);
        assert(h.record==&records[3] && h.record->item==&things[chosen]);activationStages=4;return;}
    if(step==7){assert(activationStages==7 && self==&definitionManager && id==100+chosen);return;}
    if(step==8){
        assert(activationStages==7 && (field<unsigned char>(things[chosen],0x92)&0x20));activationStages=8;
        if(flags&16){assert(self==raw(questManager)+0x58 && id==3 && !parameter);return;}
        assert(self==&questManager);
        for(unsigned i=0;i<4;++i)assert(field<float>(activationWorld,0x154+4*i)==0.0f);
    }
    if(step==1 || step==8){const char* txt=static_cast<const char*>(parameter);assert(txt[0]=='q' && txt[1]=='0'+chosen && !txt[2]);return;}
    assert(step==9 && activationStages==8 && self==&activationGUI && !id);++activationStages;
}
static void __fastcall cardInLimbo(void* self,void*,bool value){assert(self==&cards[chosen] && value && activationStages==4);++activationStages;}
static void __fastcall thingInLimbo(void* self,void*,bool value){assert(self==&things[chosen] && value && activationStages==5);++activationStages;}
static void __fastcall cardMessage(void* self,void*,void* message){assert(self==&cards[chosen] && message && activationStages==6);++activationStages;}
static void setupActivation(){
    prereqHeader.left=prereqHeader.right=&prereqHeader;
    cardTable[16]=reinterpret_cast<void*>(&cardInLimbo);cardTable[27]=reinterpret_cast<void*>(&cardMessage);thingTable[14]=reinterpret_cast<void*>(&thingInLimbo);
    for(unsigned i=0;i<4;++i){field<void*>(cardDefinitions[i],0x5c)=&prereqHeader;field<void*>(cards[i],0)=cardTable;field<void*>(things[i],0)=thingTable;}
    field<void*>(thingContext,0x20)=&definitionManager;field<void*>(questManager,0x7c)=&activationWorld;
}
#endif
static void setup() {
    handleTable[0]=(void*)&releaseItem;
    inventoryTable[32]=(void*)&closeEvent;cameraTable[9]=(void*)&cameraManager;physicsTable[66]=(void*)&facing;
    menuTable[53]=(void*)&getChildren;menuTable[64]=(void*)&removeChild;menuTable[92]=(void*)&unavailable;
    childTable[65]=(void*)&type;
    field<void**>(inventory,0)=inventoryTable;field<Object*>(inventory,4)=&hero;
    field<void**>(camera,0)=cameraTable;field<void**>(physics,0)=physicsTable;
    field<Object*>(hero,0x60)=&physics;field<Object*>(world,0x20)=&searchTools;field<Object*>(world,0x34)=&camera;
    attach(building,components[4],106,&centre);
    for(int i=0;i<4;++i) {
        field<void**>(entries[i],0)=menuTable;field<void**>(lastChild[i],0)=childTable;
        children[i][0].item=children[i][1].item=lastChild+i;
    }
    for(int j=0;j<5;++j) handles[j].table=handleTable;
}
static unsigned makeMap() {
    unsigned mask=layout==0 ? 0 : layout==1 ? (1u<<chosen) : layout==2 ? 7u : (1u<<((chosen+1)%3));
    memset(&header,0,sizeof(header));header.left=header.right=&header;
    Map& m=field<Map>(inventory,0x16c);m.header=&header;m.count=0;
    for(unsigned i=0;i<3;++i) {
        allocated[i]=0;
        if(mask&(1u<<i)) {
            Node* n=allocated[i]=(Node*)calloc(1,sizeof(Node));assert(n);
            n->key=things+i;n->value=entries+i;n->colour=1;++m.count;
            n->parent=&header;header.parent=header.left=header.right=n;
        }
    }
    if(mask==7) {
        Node* root=allocated[1];header.parent=root;header.left=allocated[0];header.right=allocated[2];
        root->left=allocated[0];root->right=allocated[2];root->left->colour=root->right->colour=0;
        root->left->parent=root->right->parent=root;
    }
    return mask;
}
static void runCase(unsigned variant) {
    currentCase=variant;
    flags=variant&127;orientation=(variant>>7)&7;chosen=(variant>>10)%3;layout=(variant>>12)&3;
    cardsRead=lookups=activations=featActivations=strings=stringsDestroyed=removed=reset=turned=0;
    checked=menuRemovals=disabled=closed=refreshed=releases=searches=childQueries=0;
    for(unsigned i=0;i<4;++i) {
        attach(things[i],components[i],108,cards+i);
        field<unsigned short>(things[i],0x8c)=static_cast<unsigned short>(100+i);
        field<unsigned char>(things[i],0x91)=i==3;
        field<long>(cards[i],0x14)=flags&16 ? 3 : -1;
        Vector<Counted>& v=childVectors[i];v.first=children[i];v.last=v.end=v.first+(i+orientation)%3;
    }
    if(flags&4) field<unsigned long>(things[chosen],0x2c)=0;
    handles[0].record=0;records[1].item=things+3;records[2].item=things+((chosen+1)%3);
    records[3].item=things+chosen;records[4].item=things+chosen;
    for(int handle=1;handle<5;++handle) { records[handle].refs=4; handles[handle].record=records+handle; }
    static const long x[]={0,1,1,1,0,-1,-1,-1}, y[]={1,1,0,-1,-1,-1,0,1};
    heroPosition.x=3;heroPosition.y=6;heroPosition.z=-9;
    doorPosition.x=3+x[orientation];doorPosition.y=6+y[orientation];doorPosition.z=4;
#ifdef FABLE_TEST_WITH_QUEST_OWNERS
    field<Object*>(inventory,0xb8)=&building;
    field<Object*>(thingContext,0x24)=&world;
#ifdef FABLE_TEST_WITH_QUEST_SEARCH
    field<unsigned char>(door,0x91)=(flags&64)?0x0d:0x0c;
#endif
    field<Pos>(physics,12)=heroPosition;field<Object*>(door,0x60)=&doorPhysics;field<Pos>(doorPhysics,12)=doorPosition;
#endif
#ifdef FABLE_TEST_WITH_QUEST_CARD_OWNERS
    handles[4].record=&records[3];
    for(unsigned record=1;record<=3;++record)field<ObjectRecord*>(*records[record].item,4)=&records[record];
    Vector<Handle>& source=field<Vector<Handle> >(centre,0x18);
    source.first=handles;source.last=source.end=handles+((flags&1)?0:5);
    Handle* previousEnd=source.last;
#endif
#ifdef FABLE_TEST_WITH_QUEST_UI
    field<long>(inventory,0x150)=-1;
#endif
#ifdef FABLE_TEST_WITH_QUEST_CAMERA
    cameraStages=0;field<unsigned char>(manager,0xb0)=field<unsigned char>(manager,0xbc)=0;
    for(int ci=0;ci<0x38;++ci)field<unsigned char>(manager,4+ci)=(unsigned char)(variant+ci);
#endif
#ifdef FABLE_TEST_WITH_QUEST_ACTIVATION
    activationStages=0;field<unsigned char>(questManager,0x8f)=0;
    for(unsigned k=0;k<4;++k){field<unsigned char>(things[k],0x92)=0;field<float>(activationWorld,0x154+4*k)=float(variant+1);};
#endif
    unsigned mask=makeMap(),bit=1u<<chosen;
    reinterpret_cast<CTCInventoryQuests*>(&inventory)->TakeQuest((flags&2) ? 2048 : 100+chosen);
    bool found=(flags&7)==0,success=found && !(flags&32);
#ifdef FABLE_TEST_WITH_QUEST_CARD_OWNERS
    bool cardWasRemoved=success && !(flags&8);
    assert(source.first==handles && source.last==previousEnd-unsigned(cardWasRemoved));
    assert(records[1].refs==4 && records[2].refs==4 && records[3].refs==4-unsigned(cardWasRemoved));
    assert(releases==unsigned(cardWasRemoved));
#else
    assert(cardsRead==1 && releases==(flags&1 ? 0u:5u));
#endif
    assert(activations==found && featActivations==(found && (flags&16)));
#ifdef FABLE_TEST_WITH_QUEST_OWNERS
#ifndef FABLE_TEST_WITH_QUEST_CARD_OWNERS
    assert(removed==unsigned(success && !(flags&8)));
#endif
#else
    assert(lookups==1+unsigned(success) && removed==(success && !(flags&8)));
#endif
#ifdef FABLE_TEST_WITH_QUEST_OWNERS
#ifdef FABLE_TEST_WITH_QUEST_SEARCH
    assert(QuestStringStats::count()==2);
#else
    assert(searches==unsigned(success) && QuestStringStats::count()==0);
#endif
#else
    assert(searches==success && strings==2*unsigned(success) && stringsDestroyed==strings);
#endif
    assert(turned==(success && !(flags&64)) && reset==turned);
#ifdef FABLE_TEST_WITH_QUEST_UI
    assert(field<long>(inventory,0x150)==(success?0:-1));for(unsigned i=0;i<4;++i)assert(field<unsigned>(cardDefinitions[i],4)==7);
#endif
#ifdef FABLE_TEST_WITH_QUEST_CAMERA
    assert(cameraStages==6*reset && controlRecord.refs==5);
    if(reset)assert(!memcmp(reinterpret_cast<char*>(&manager)+4,reinterpret_cast<char*>(&manager)+0x3c,0x38));
#endif
#ifdef FABLE_TEST_WITH_QUEST_ACTIVATION
    assert(activationStages==(success?9u:found?3u:0u));
    assert(bool(field<unsigned char>(questManager,0x8f))==(success&&bool(flags&16)));
    assert(bool(field<unsigned char>(things[chosen],0x91)&0x20)==success);
    assert(bool(field<unsigned char>(things[chosen],0x92)&0x20)==success);
#endif
    unsigned remaining=success ? mask&~bit : mask;
    assert(checked==(success ? remaining:0) && refreshed==success && closed==(success && !remaining));
    unsigned expect=0,queries=0,count=0;
    for(unsigned j=0;j<3;++j) if(remaining&(1u<<j)) {
        ++count;
        if(success && (j+orientation)%4) {
            ++queries;
            if((j+orientation)%3) {++queries;if((j+layout)%3) expect|=1u<<j;}
        }
        free(allocated[j]);
    }
    assert(field<Map>(inventory,0x16c).count==count && disabled==expect && menuRemovals==expect && childQueries==queries);
}
const float DELTA_NOTIONAL_ZERO = 0.0001f;
#ifndef FABLE_TEST_WITH_QUEST_ACTIVATION
static CCountedPointer<CQuestManager> fixtureQuestSingleton()
{
    CCountedPointer<CQuestManager> pointer;
    *reinterpret_cast<CQuestManager**>(&pointer)=reinterpret_cast<CQuestManager*>(&questManager);
    return pointer;
}
template<> CCountedPointer<CQuestManager> CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass = fixtureQuestSingleton();
#endif
#ifndef FABLE_TEST_WITH_QUEST_OWNERS
inline CCharString::CCharString(const char* text,long length){stringInit(reinterpret_cast<char**>(this),0,const_cast<char*>(text),length);}
inline CCharString::CCharString(const CCharString& value){stringCopy(reinterpret_cast<char**>(this),0,reinterpret_cast<char* const*>(&value));}
inline CCharString::~CCharString(){destroyString(reinterpret_cast<char**>(this),0);}

#endif
#ifndef FABLE_TEST_WITH_QUEST_UI
inline void CTCInventoryQuests::InitialiseQuestCardList(){initialise(reinterpret_cast<Object*>(this),0);}
inline bool CTCInventoryQuests::IsQuestCardAvailable(const CTCQuestCard& c)const{
    return available(reinterpret_cast<Object*>(const_cast<CTCInventoryQuests*>(this)),0,reinterpret_cast<Object*>(const_cast<CTCQuestCard*>(&c)));
}
#endif
#ifndef FABLE_TEST_WITH_QUEST_CAMERA
inline void CGameCameraManager::ResetCamera(){resetCamera(reinterpret_cast<Object*>(this),0);}
#endif
#ifndef FABLE_TEST_WITH_QUEST_OWNERS
inline const C3DVector& CThing::GetPos()const{
    return *reinterpret_cast<const C3DVector*>(position(reinterpret_cast<Object*>(const_cast<CThing*>(this)),0));
}
#endif
#ifndef FABLE_TEST_WITH_QUEST_SEARCH
template<> inline bool CThingSearchTools::GetPFirstThing(const CThingFilter_HasScriptName& name,CThing** out)const{
    return firstThing(reinterpret_cast<Object*>(const_cast<CThingSearchTools*>(this)),0,
        reinterpret_cast<const char**>(const_cast<CThingFilter_HasScriptName*>(&name)),reinterpret_cast<Object**>(out));
}
#endif
#ifndef FABLE_TEST_WITH_QUEST_OWNERS
inline CWorld& CTCBase::GetWorld()const{return *reinterpret_cast<CWorld*>(getWorld(reinterpret_cast<Object*>(const_cast<CTCBase*>(this)),0));}
#endif
#ifndef FABLE_TEST_WITH_QUEST_CARD_OWNERS
inline void CTCHeroCentre::RemoveQuestCard(CThing* c){removeQuest(reinterpret_cast<Object*>(this),0,reinterpret_cast<Object*>(c));}
#endif
#ifndef FABLE_TEST_WITH_QUEST_ACTIVATION
inline bool CQuestManager::ActivateQuestCard(CThing* c,bool load){return quest(reinterpret_cast<Object*>(this),0,reinterpret_cast<Object*>(c),load);}
inline bool CQuestManager::ActivateFeatCard(CThing* c){return feat(reinterpret_cast<Object*>(this),0,reinterpret_cast<Object*>(c));}
#endif
#ifndef FABLE_TEST_WITH_QUEST_CARD_OWNERS
inline bool CTCHeroCentre::GetQuestCards(std::vector<CIntelligentPointer<CThing> >& result)const{
    return getCards(reinterpret_cast<Object*>(const_cast<CTCHeroCentre*>(this)),0,reinterpret_cast<Vector<Handle>*>(&result));
}
#endif
#ifndef FABLE_TEST_WITH_QUEST_OWNERS
inline CThing* NInventory::CTCInventoryBase::GetBuildingThing()const{
    return reinterpret_cast<CThing*>(getBuilding(reinterpret_cast<Object*>(const_cast<CTCInventoryBase*>(this)),0));
}
template<> inline std::_Rb_tree_node_base* __cdecl std::_Rb_global<bool>::_Rebalance_for_erase(std::_Rb_tree_node_base* item,std::_Rb_tree_node_base*& root,std::_Rb_tree_node_base*& left,std::_Rb_tree_node_base*& right)
{
    Node* erased=reinterpret_cast<Node*>(item);
    Node* nodes[3];unsigned count=0;
    for(unsigned i=0;i<3;++i)if(allocated[i]&&allocated[i]!=erased)nodes[count++]=allocated[i];
    assert(count<=2);Node* first=count?nodes[0]:&header;
    Node* last=count?nodes[count-1]:&header;
    root=count?reinterpret_cast<std::_Rb_tree_node_base*>(first):0;
    left=reinterpret_cast<std::_Rb_tree_node_base*>(first);
    right=reinterpret_cast<std::_Rb_tree_node_base*>(last);
    if(count){first->parent=&header;first->left=0;first->right=count==2?last:0;first->colour=1;}
    if(count==2){last->parent=first;last->left=last->right=0;last->colour=0;}
    return item;
}

#endif
struct QuestServiceAccess:CTCInventoryQuests {using CTCBase::GetWorld;};
static void checkQuestServices() {
    QuestServiceAccess& inv=*reinterpret_cast<QuestServiceAccess*>(&inventory);
    assert(inv.GetBuildingThing()==reinterpret_cast<CThing*>(&building));
    inv.InitialiseQuestCardList();
    assert(inv.IsQuestCardAvailable(*reinterpret_cast<CTCQuestCard*>(cards)));
    assert(&inv.GetWorld()==reinterpret_cast<CWorld*>(&world));
    flags=8|1;
    assert(!inv.GetBuildingThing());
    flags=1;chosen=0;
    CTCHeroCentre& board=*reinterpret_cast<CTCHeroCentre*>(&centre);
    Vector<Handle> empty={0,0,0};
    assert(!board.GetQuestCards(reinterpret_cast<std::vector<CIntelligentPointer<CThing> >&>(empty)));
    board.RemoveQuestCard(reinterpret_cast<CThing*>(things));
    CQuestManager& q=*reinterpret_cast<CQuestManager*>(&questManager);
    assert(q.ActivateQuestCard(reinterpret_cast<CThing*>(things),false));
    flags=16;assert(q.ActivateFeatCard(reinterpret_cast<CThing*>(things)));
    assert(&reinterpret_cast<CThing*>(&door)->GetPos()==reinterpret_cast<C3DVector*>(&doorPosition));
    reinterpret_cast<CGameCameraManager*>(&manager)->ResetCamera();
    {
        CCharString name("GuildDoors");
        CThingFilter_HasScriptName filter(name);
        CThing* found=0;
        assert(reinterpret_cast<CThingSearchTools*>(&searchTools)->GetPFirstThing(filter,&found));
        assert(found==reinterpret_cast<CThing*>(&door));
    }
    Node victim={0};std::_Rb_tree_node_base *root=0,*first=0,*last=0;
    std::_Rb_tree_node_base* erased=reinterpret_cast<std::_Rb_tree_node_base*>(&victim);
    assert(std::_Rb_global<bool>::_Rebalance_for_erase(erased,root,first,last)==erased);
    assert(!root && first==last);
}
int main() {
    setup();
#ifdef FABLE_TEST_WITH_QUEST_UI
    setupQuestUI();
#endif
#ifdef FABLE_TEST_WITH_QUEST_CAMERA
    setupQuestCamera();
#endif
#ifdef FABLE_TEST_WITH_QUEST_ACTIVATION
    setupActivation();
#endif
#ifdef FABLE_TEST_WITH_QUEST_SEARCH
    Object decoy={0};
    unsigned long searchHead[3]={0},firstNode[3]={0},secondNode[3]={0};
    field<void*>(searchTools,8)=&thingContext;
    field<void*>(thingContext,0x18)=searchHead;
    searchHead[0]=reinterpret_cast<unsigned long>(firstNode);searchHead[1]=reinterpret_cast<unsigned long>(secondNode);
    firstNode[0]=reinterpret_cast<unsigned long>(secondNode);firstNode[1]=reinterpret_cast<unsigned long>(searchHead);
    secondNode[0]=reinterpret_cast<unsigned long>(searchHead);secondNode[1]=reinterpret_cast<unsigned long>(firstNode);
    firstNode[2]=reinterpret_cast<unsigned long>(&decoy);secondNode[2]=reinterpret_cast<unsigned long>(&door);
    field<unsigned char>(decoy,0x91)=0x0c;
    CCharString* decoyName=new(decoy.word+0x74/4) CCharString("TownBell");
    CCharString* guildName=new(door.word+0x74/4) CCharString("GuildDoors");
#endif
#ifdef FABLE_TEST_WITH_QUEST_OWNERS
    {
        QuestServiceAccess& inv=*reinterpret_cast<QuestServiceAccess*>(&inventory);
#ifndef FABLE_TEST_WITH_QUEST_UI
        inv.InitialiseQuestCardList();
        assert(inv.IsQuestCardAvailable(*reinterpret_cast<CTCQuestCard*>(cards)));
#endif
        flags=1;chosen=0;Vector<Handle> empty={0,0,0};
        CTCHeroCentre& board=*reinterpret_cast<CTCHeroCentre*>(&centre);
#ifndef FABLE_TEST_WITH_QUEST_CARD_OWNERS
        assert(!board.GetQuestCards(reinterpret_cast<std::vector<CIntelligentPointer<CThing> >&>(empty)));
        board.RemoveQuestCard(reinterpret_cast<CThing*>(things));
#endif
#ifndef FABLE_TEST_WITH_QUEST_ACTIVATION
        CQuestManager& quest=*reinterpret_cast<CQuestManager*>(&questManager);
        assert(quest.ActivateQuestCard(reinterpret_cast<CThing*>(things),false));
        flags=16;assert(quest.ActivateFeatCard(reinterpret_cast<CThing*>(things)));
#endif
#ifndef FABLE_TEST_WITH_QUEST_CAMERA
        reinterpret_cast<CGameCameraManager*>(&manager)->ResetCamera();
#endif
#ifndef FABLE_TEST_WITH_QUEST_SEARCH
        CCharString name("GuildDoors");CThingFilter_HasScriptName filter(name);CThing* out=0;
        assert(reinterpret_cast<CThingSearchTools*>(&searchTools)->GetPFirstThing(filter,&out));
#endif
    }
#else
    checkQuestServices();
#endif
    for(unsigned i=0;i<16384;++i) runCase(i);
#ifdef FABLE_TEST_WITH_QUEST_SEARCH
    guildName->~CCharString();decoyName->~CCharString();assert(QuestStringStats::count()==0);
#endif
    std::puts("16384 quest activation, camera and menu cases");
    std::puts("00621f70_TEST PASS");
}

