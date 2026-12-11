// Exercise the actual inventory-map function with an in-memory message manager.
// All expected regions, timer transitions and UI calls are calculated independently.
#include <cstdio>
#include <cstdlib>
#include <cstring>

struct Object { unsigned long words[160]; };
template<class T> T& field(Object& object, unsigned offset) {
    return *reinterpret_cast<T*>(reinterpret_cast<unsigned char*>(&object)+offset);
}
struct Link { Link *next, *prev; };
struct EventNode { Link links; Object message; };
struct Vector { long *first, *last, *end; };
static Object inventory, world, manager, worldMap, hero, ui, region, menu[2];
static Link sentinel;
static EventNode messages[8];
static void* worldTable[14];
static void* componentTable[1];
static unsigned scenario, creates, descriptions, markers, releases, constructed, destroyed;
static unsigned createMask;
static long mapNumber, regionNumber;
#define CHECK(x) do { if (!(x)) { std::printf("case %u line %d: %s\n",scenario,__LINE__,#x); std::fflush(stdout); std::abort(); } } while(0)

extern "C" void __fastcall visit(Object*,void*,long,long);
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
extern "C" char** __fastcall makeString(char** self,void*,char* value,long len) {
    CHECK(len==-1 && !std::strcmp(value,names[constructed%2]));*self=value;++constructed;return self;
}
extern "C" void __fastcall destroyString(char** self,void*) {CHECK(*self);*self=0;++destroyed;}
extern "C" Object* __fastcall makeComponent(Object* self,void*,const char** name,bool add) {
    unsigned i=creates++%2;CHECK(self==&ui && !add && !std::strcmp(*name,names[i]));
    return createMask&(1u<<i) ? menu+i : 0;
}
extern "C" void __fastcall showMarkers(Object* self,void*,Object* parent,Object* r) {
    CHECK(self==&inventory && parent==(createMask&1 ? menu:0) && r==&region);++markers;
}
extern "C" void __fastcall showDescription(Object* self,void*,Object* parent,Object* r,bool extra) {
    CHECK(self==&inventory && parent==(createMask&2 ? menu+1:0) && r==&region && !extra);++descriptions;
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
    createMask=(id/216)%4;
    long timer=(id/864)%5-2,lo=(id/4320)%3-1,hi=lo+((id/7)%5)-1;
    mapNumber=long((id/3)%13)-3;regionNumber=(id/13)%7;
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
    visit(&inventory,0,lo,hi);
    CHECK(!field<bool>(inventory,0x1a8) && field<long>(inventory,0x180)==timer);
    CHECK((v.first ? unsigned(v.last-v.first):0)==expectedSize);
    for(unsigned k=0;k<expectedSize;++k) CHECK(v.first[k]==expect[k]);
    CHECK(creates==refresh*2 && markers==refresh && descriptions==refresh);
    CHECK(releases==refresh*((createMask&1)+((createMask>>1)&1)));
    CHECK(constructed==creates && destroyed==creates);
    std::free(v.first);
}
int main() {
    field<Object*>(inventory,4)=&hero;field<Object*>(world,0x60)=&manager;field<Link*>(manager,4)=&sentinel;
    worldTable[12]=worldTable[13]=(void*)&getMap;field<void**>(world,0)=worldTable;
    componentTable[0]=(void*)&releaseComponent;field<void**>(menu[0],0)=field<void**>(menu[1],0)=componentTable;
    for(unsigned i=0;i<25920;++i) run(i);
    std::puts("25920 inventory map, event-boundary and UI ownership cases");
    std::puts("00605ce0_TEST PASS");
}
