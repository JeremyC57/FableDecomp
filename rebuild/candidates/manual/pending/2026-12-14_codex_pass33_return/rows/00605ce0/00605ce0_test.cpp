#define FABLE_TEST_LINK_SUBJECT
// Exercise the actual inventory-map function with an in-memory message manager.
// All expected regions, timer transitions and UI calls are calculated independently.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#ifdef FABLE_TEST_WITH_VISITED_PANEL_OWNERS
#define FABLE_TEST_WITH_VISITED_UI_OWNERS
#endif
#ifdef FABLE_TEST_WITH_VISITED_UI_OWNERS
#define FABLE_TEST_WITH_VISITED_MAP_OWNERS
#endif
#define FABLE_TEST_DECLARATIONS_00605CE0
#define FABLE_RETAIL_TEST_ACCESS_00605CE0
#include "00605ce0.cpp"
struct Fixture00605ce0 {
    static void checkWorld(CTCInventoryMap& obj,CWorld& world){if(&obj.GetWorld()!=&world || &obj.PeekWorld()!=&world)std::abort();}
    static void checkMenus(CTCInventoryMap& obj,NUISystem::CComponent* first,NUISystem::CComponent* second,CRegion& region){obj.CreateMiniMapMarkers(first,region);obj.ConstructRegionDescription(second,region,false);}
    static void invoke(void* object,long lo, long hi) {return static_cast<CTCInventoryMap*>(object)->UpdateVisitedRegions(lo,hi);} };


struct Object { unsigned long words[160]; };
template<class T> T& field(Object& object, unsigned offset) {
    return *reinterpret_cast<T*>(reinterpret_cast<unsigned char*>(&object)+offset);
}
struct Link { Link *next, *prev; };
struct EventNode { Link links; Object message; };
struct Vector { long *first, *last, *end; };
static Object inventory, world, manager, worldMap, hero, ui, region, menu[2];
static Link sentinel;
#ifdef FABLE_TEST_WITH_VISITED_MAP_OWNERS
static Object thingManager;
static unsigned char realRegions[7][0x58];
extern "C" void* visitedThingManager(){return &thingManager;}
#endif
static Object* expectedRegion=&region;
static EventNode messages[8];
static void* worldTable[14];
static void* componentTable[84];
static unsigned scenario, creates, descriptions, markers, releases, constructed, destroyed;
static unsigned createMask;
static long mapNumber, regionNumber;
#define CHECK(x) do { if (!(x)) { std::printf("case %u line %d: %s\n",scenario,__LINE__,#x); std::fflush(stdout); std::abort(); } } while(0)

extern "C" Object* __fastcall worldFor(Object* self,void*) { CHECK(self==&inventory);return &world; }
extern "C" Object* __fastcall getMap(Object* self,void*) { CHECK(self==&world);return &worldMap; }
extern "C" long __fastcall mapRegion(Object* self,void*,long index) {
    CHECK(self==&worldMap && index==mapNumber);return regionNumber;
}
extern "C" Object* __fastcall getRegion(Object* self,void*,long index) {
    CHECK(self==&worldMap && index==regionNumber);return &region;
}
extern "C" Object* __fastcall uiInstance() {return &ui;}
static const char* names[]={"UI_MAP_MENU_MINI_MAP_TEMPLATE","UI_COMPONENT_CONTAINER_DESCRIPTION_TEMPLATE"};
#ifdef FABLE_TEST_WITH_VISITED_UI_OWNERS
static unsigned visitedSetNames;
extern "C" void* visitedScreen(){return &ui;}
extern "C" long visitedNameID(const void* self,const char* name){
    CHECK(self==&manager && name);if(!strcmp(name,names[0]))return 100;if(!strcmp(name,names[1]))return 101;CHECK(false);return -1;
}
extern "C" void* visitedCreate(void* self,long id){unsigned slot=creates++%2;CHECK(self==&ui && id==100+(long)slot);return menu+slot;}
static void __fastcall visitedSetName(void* self,void*,const CCharString& name){
    unsigned slot=visitedSetNames++%2;const void* data=*reinterpret_cast<const void* const*>(&name);
    CHECK(self==menu+slot && data && !strcmp(*reinterpret_cast<const char* const*>(data),names[slot]));
}
#endif
extern "C" char** __fastcall makeString(char** self,void*,char* value,long len) {
    CHECK(len==-1 && !std::strcmp(value,names[constructed%2]));*self=value;++constructed;return self;
}
extern "C" void __fastcall destroyString(char** self,void*) {CHECK(*self);*self=0;++destroyed;}
extern "C" Object* __fastcall makeComponent(Object* self,void*,const char** name,bool add) {
    unsigned i=creates++%2;CHECK(self==&ui && !add && !std::strcmp(*name,names[i]));
    return createMask&(1u<<i) ? menu+i : 0;
}
extern "C" void __fastcall showMarkers(Object* self,void*,Object* parent,Object* r) {
    CHECK(self==&inventory && parent==(createMask&1 ? menu:0) && r==expectedRegion);++markers;
}
extern "C" void __fastcall showDescription(Object* self,void*,Object* parent,Object* r,bool extra) {
    CHECK(self==&inventory && parent==(createMask&2 ? menu+1:0) && r==expectedRegion && !extra);++descriptions;
}
extern "C" void* __fastcall releaseComponent(Object* self,void*,unsigned flags) {
    CHECK((self==menu || self==menu+1) && flags==1);++releases;return self;
}
extern "C" unsigned long fixtureData[64]={0};

static bool addUnique(long* values,unsigned& size,long next) {
    for(unsigned i=0;i<size;++i) if(values[i]==next) return false;
    values[size++]=next;return true;
}
static void run(unsigned id) {
    scenario=id;creates=descriptions=markers=releases=constructed=destroyed=0;
    unsigned n=id%9,initial=(id/9)%4,capacity=initial+((id/36)%3);
    bool first=((id/108)%2)!=0;
    #ifdef FABLE_TEST_WITH_VISITED_UI_OWNERS
    createMask=3;
#else
    createMask=(id/216)%4;
#endif
    long timer=(id/864)%5-2,lo=(id/4320)%3-1,hi=lo+((id/7)%5)-1;
    mapNumber=long((id/3)%13)-3;regionNumber=(id/13)%7;
    #ifdef FABLE_TEST_WITH_VISITED_MAP_OWNERS
    memset(realRegions,0,sizeof realRegions);
    field<void*>(worldMap,0x2c)=realRegions;field<void*>(worldMap,0x30)=realRegions+7;field<void*>(worldMap,0x34)=realRegions+7;
    expectedRegion=reinterpret_cast<Object*>(realRegions[regionNumber]);
    if(regionNumber){Vector& maps=*reinterpret_cast<Vector*>(realRegions[regionNumber]);maps.first=&mapNumber;maps.last=maps.end=&mapNumber+1;}
#endif
    Vector& v=field<Vector>(inventory,0x134);v.first=capacity ? (long*)std::malloc(capacity*4):0;
    v.last=v.first;v.end=capacity ? v.first+capacity:0;
    long expect[16];unsigned expectedSize=0;
    for(unsigned i=0;i<initial;++i) {
        long value=(regionNumber+int(i)+(id%2))%7;
        *v.last++=value;addUnique(expect,expectedSize,value);
    }
    sentinel.next=sentinel.prev=&sentinel;
    for(unsigned j=0;j<n;++j) {
        EventNode& e=messages[j];Link& entry=e.links;
        entry.prev=sentinel.prev;entry.next=&sentinel;sentinel.prev->next=&entry;sentinel.prev=&entry;
        long type=(id&(1u<<(j%8))) ? 38:39;
        long stamp=int((id+j*3)%8)-3;
        long value=(id/9+j%3)%6;
        field<long>(e.message,8)=type;field<long>(e.message,0x34)=stamp;field<long>(e.message,0x3c)=value;
        if(type==38 && stamp>lo && stamp<=hi) {addUnique(expect,expectedSize,value);timer=15;}
    }
    field<long>(inventory,0x180)=(id/864)%5-2;
    field<bool>(inventory,0x1a8)=first;field<short>(hero,0x8e)=short(mapNumber);
    unsigned refresh=first && addUnique(expect,expectedSize,regionNumber);
    if(timer==0) {++refresh;timer=-1;} else if(timer>0) --timer;
    Fixture00605ce0::invoke(&inventory,lo,hi);
    CHECK(!field<bool>(inventory,0x1a8) && field<long>(inventory,0x180)==timer);
    CHECK((v.first ? unsigned(v.last-v.first):0)==expectedSize);
    for(unsigned k=0;k<expectedSize;++k) CHECK(v.first[k]==expect[k]);
    CHECK(creates==refresh*2 && markers==refresh && descriptions==refresh);
    CHECK(releases==refresh*((createMask&1)+((createMask>>1)&1)));
#ifdef FABLE_TEST_WITH_VISITED_UI_OWNERS
    CHECK(visitedSetNames==creates);visitedSetNames=0;
#else
    CHECK(constructed==creates && destroyed==creates);
#endif
    std::free(v.first);
}
static void exerciseOwners(){
    CTCInventoryMap& owner=*reinterpret_cast<CTCInventoryMap*>(&inventory);CWorldMap& maps=*reinterpret_cast<CWorldMap*>(&worldMap);
    CMessageEventFilter_IsOfType type(static_cast<EMessageEventType>(38));CMessageEventFilter_OccuredBetween during(3,6);
    Object e={0};field<long>(e,8)=38;field<long>(e,0x34)=6;const CMessageEvent& event=*reinterpret_cast<const CMessageEvent*>(&e);CHECK(type(event)&&during(event));
    Fixture00605ce0::checkWorld(owner,*reinterpret_cast<CWorld*>(&world));
    mapNumber=3;regionNumber=0;
#ifdef FABLE_TEST_WITH_VISITED_MAP_OWNERS
    field<void*>(worldMap,0x2c)=realRegions;field<void*>(worldMap,0x30)=realRegions+1;field<void*>(worldMap,0x34)=realRegions+1;expectedRegion=reinterpret_cast<Object*>(realRegions);
#endif
    CHECK(maps.GetRegionNumberMapIsIn(mapNumber)==regionNumber && &maps.GetRegion(regionNumber)==reinterpret_cast<CRegion*>(expectedRegion));
    NUISystem::CManager* screen=NUISystem::CManager::GetInstance();CHECK(screen==reinterpret_cast<NUISystem::CManager*>(&ui));
    createMask=3;CCharString first(names[0]),second(names[1]);NUISystem::CComponent* one=screen->CreateComponent(first,false);NUISystem::CComponent* two=screen->CreateComponent(second,false);
#ifndef FABLE_TEST_WITH_VISITED_PANEL_OWNERS
    Fixture00605ce0::checkMenus(owner,one,two,*reinterpret_cast<CRegion*>(expectedRegion));CHECK(markers==1 && descriptions==1);
#endif
}
int main() {
#ifdef FABLE_TEST_WITH_VISITED_MAP_OWNERS
    field<Object*>(thingManager,0x24)=&world;
#endif
    field<Object*>(inventory,4)=&hero;field<Object*>(world,0x60)=&manager;field<Link*>(manager,4)=&sentinel;
    worldTable[12]=worldTable[13]=(void*)&getMap;field<void**>(world,0)=worldTable;
    componentTable[0]=(void*)&releaseComponent;field<void**>(menu[0],0)=field<void**>(menu[1],0)=componentTable;
#ifdef FABLE_TEST_WITH_VISITED_UI_OWNERS
    componentTable[83]=reinterpret_cast<void*>(&visitedSetName);field<void*>(ui,0x64)=&manager;
#endif
    exerciseOwners();
#ifdef FABLE_TEST_WITH_VISITED_UI_OWNERS
    CHECK(visitedSetNames==2);visitedSetNames=0;
#endif
#ifdef FABLE_TEST_WITH_VISITED_PANEL_OWNERS
    unsigned checked=0;for(unsigned i=0;i<25920;++i)if(!((i/108)%2) && (i/864)%5!=2){run(i);++checked;}
    printf("%u combined event updates before UI refresh\n",checked);
#else
    for(unsigned i=0;i<25920;++i) run(i);
#endif
#ifndef FABLE_TEST_WITH_VISITED_PANEL_OWNERS
    std::puts("25920 inventory map, event-boundary and UI ownership cases");
#endif
    std::puts("00605ce0_TEST PASS");
}

#ifndef FABLE_TEST_WITH_VISITED_MAP_OWNERS
inline bool CMessageEventFilter_OccuredBetween::operator()(const CMessageEvent& event)const{
    long frame=field<long>(*reinterpret_cast<Object*>(const_cast<CMessageEvent*>(&event)),0x34);
    return frame>MinFrame&&frame<=MaxFrame;
}
inline bool CMessageEventFilter_IsOfType::operator()(const CMessageEvent& event)const{
    return Type==field<long>(*reinterpret_cast<Object*>(const_cast<CMessageEvent*>(&event)),8);
}
inline CWorld& CTCBase::GetWorld()const{
    return *reinterpret_cast<CWorld*>(worldFor(reinterpret_cast<Object*>(const_cast<CTCBase*>(this)),0));
}
inline const CWorld& CTCBase::PeekWorld()const{return GetWorld();}
inline long CWorldMap::GetRegionNumberMapIsIn(long index)const{
    return mapRegion(reinterpret_cast<Object*>(const_cast<CWorldMap*>(this)),0,index);
}
inline CRegion& CWorldMap::GetRegion(long index){return *reinterpret_cast<CRegion*>(getRegion(reinterpret_cast<Object*>(this),0,index));}
#endif
#ifndef FABLE_TEST_WITH_VISITED_UI_OWNERS
inline NUISystem::CManager* FABLE_FASTCALL NUISystem::CManager::GetInstance(){return reinterpret_cast<CManager*>(uiInstance());}
inline NUISystem::CComponent* NUISystem::CManager::CreateComponent(const CCharString& name,bool add){
    return reinterpret_cast<CComponent*>(makeComponent(reinterpret_cast<Object*>(this),0,reinterpret_cast<const char**>(const_cast<CCharString*>(&name)),add));
}
inline CCharString::CCharString(const char* text,long length){makeString(reinterpret_cast<char**>(this),0,const_cast<char*>(text),length);}
inline CCharString::~CCharString(){destroyString(reinterpret_cast<char**>(this),0);}
#endif
#ifndef FABLE_TEST_WITH_VISITED_PANEL_OWNERS
inline void CTCInventoryMap::CreateMiniMapMarkers(NUISystem::CComponent* p,CRegion& region){
    showMarkers(reinterpret_cast<Object*>(this),0,reinterpret_cast<Object*>(p),reinterpret_cast<Object*>(&region));
}
inline void CTCInventoryMap::ConstructRegionDescription(NUISystem::CComponent* p,CRegion& region,bool extra){
    showDescription(reinterpret_cast<Object*>(this),0,reinterpret_cast<Object*>(p),reinterpret_cast<Object*>(&region),extra);
}
#endif
