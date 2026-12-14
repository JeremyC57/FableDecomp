#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
#include <cassert>
static unsigned stage;
static bool loaded;
static long level;
class CEngineManager {
public:
    void SetMapAsUnloaded(long);
};
template<class T> class CTBaseSingleton {
public: static T& __fastcall Get();
};
static CEngineManager engine;
template<> CEngineManager& __fastcall CTBaseSingleton<CEngineManager>::Get()
{
    assert(stage++==0);
    return engine;
}
void CEngineManager::SetMapAsUnloaded(long map)
{
    assert(this==&engine && level==map && stage++==1);
}
class CThingManager {public: void OnLevelUnload(long,bool);};
static CThingManager things;
void CThingManager::OnLevelUnload(long map,bool save)
{
    assert(this==&things && level==map && save && stage++==3);
}
class CNavigatorManager {
public:
    bool IsNavigationMapLoaded(long map) const;
    void RemoveNavigationMap(long map);
};
static CNavigatorManager navigator;
bool CNavigatorManager::IsNavigationMapLoaded(long map)const
{
    assert(this==&navigator && map==level && stage++==5);
    return loaded;
}
void CNavigatorManager::RemoveNavigationMap(long map)
{
    assert(this==&navigator && map==level && stage++==6 && loaded);
}
struct WorldProbe {
    virtual void slot0(){assert(false);}
    virtual void slot1(){assert(false);}
    virtual void slot2(){assert(false);}
    virtual CThingManager& GetThingManager(){ assert(stage++==2);return things;}
    unsigned pad[17]; CNavigatorManager* nav;
};
struct Info { long count;void (__fastcall *drop)(void*);void* data; };
struct Map {
    unsigned words[4]; void* value; Info* info;
    unsigned char before[14]; bool active; unsigned char after[33];
};
static Map maps[40];
static unsigned destroy;
static void __fastcall release(void* ptr)
{
    assert(ptr==maps+level && stage==4 && !maps[level].active && !destroy++);
}
namespace NThingMap {
class CThingMapManager {public:void RemoveGameMap(long);};
static CThingMapManager thingMaps;
void CThingMapManager::RemoveGameMap(long map)
{
    assert(this==&thingMaps && map==level && stage++==4);
    assert(!maps[level].active && !maps[level].value && !maps[level].info);
}
}
class CWorldMap {
protected:
    void UnloadLevel(long);
public:
    unsigned words[2]; WorldProbe* world; unsigned component;
    NThingMap::CThingMapManager* things;
    unsigned skip[3]; Map* entries; unsigned remainder[27];
    long *first,*last,*limit;
    void Call(long index){UnloadLevel(index);}
};
int main()
{
    assert(sizeof(Map)==72);
    WorldProbe world;
    world.nav=&navigator;
    CWorldMap tree={0};
    tree.world=&world;
    tree.things=&NThingMap::thingMaps;
    tree.entries=maps;
    for(unsigned i=0;i<8192;++i) {
        stage=destroy=0;
        loaded=(i&1)!=0;
        long n=1+i%39;
        level=(i/39)%n;
        long list[40];
        for(long j=0;j<n;++j) list[j]=j;
        tree.first=list;tree.last=list+n;tree.limit=list+40;
        Map& m=maps[level];
        m.active=true;
        long refs=(i/3)%3;
        Info* info=refs?new Info:0;
        m.value=refs?&m:0;m.info=info;
        if(info){info->count=refs;info->data=&m;info->drop=release;}
        tree.Call(level);
        assert(stage==(loaded?7U:6U) && destroy==(refs==1));
        if(refs==2){ assert(info->count==1);delete info; }
        assert(tree.first==list && tree.last==list+n-1 && tree.limit==list+40);
        for(long j=0;j<n-1;++j) assert(list[j]==j+(j>=level));
    }
    std::puts("004fede0_TEST PASS 8192 loaded-list erases, map releases and navigation calls");
    return 0;
}
