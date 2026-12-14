#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_MAP_VALIDATE
#define FABLE_RETAIL_CTHINGMAPMANAGER_PLACE_PASS27
#define FABLE_RETAIL_CTHINGMAPMANAGER
#define FABLE_RETAIL_CTHINGMAPMANAGER_GETALLACTIVETHINGMAPSINAREA
#include "rebuild_abi.h"
#include "engine/CThingMapManager.h"
#include <cstdio>
#include <cstdlib>

using NThingMap::CThingMap;
using NThingMap::CThingMapManager;
template<class T> union Image {
    unsigned long alignment;
    unsigned char data[sizeof(T)];
    T* get(){return reinterpret_cast<T*>(data);}
};
struct Info { CThingMap* map; long refs; };
struct Active { Info** first; Info** last; Info** limit; };
static Image<CThingMapManager> manager;
static Image<CThingMap> maps[12];
static Info entries[12];
static Info* items[12];

// The retail centre and half-size calculation drops the last unit of an odd span.
static bool intersects(long left,long right,long from,long to)
{
    return left<=to-((to-from)%2) && from<=right-((right-left)%2);
}

int main()
{
    Active& active=*reinterpret_cast<Active*>(manager.data+0x14);
    active.first=items;
    active.limit=items+12;
    for(unsigned i=0;i<12;++i){
        entries[i].map=maps[i].get();
        entries[i].refs=1;
        C2DBoxI& b=*reinterpret_cast<C2DBoxI*>(maps[i].data+0x20);
        b.TLX=long(i%4)*4-7;
        b.TLY=long(i/4)*5-6;
        b.BRX=b.TLX+i%7;
        b.BRY=b.TLY+(i+3)%6;
    }
    unsigned cases=0;
    std::vector<CThingMap*> answer;
    for(unsigned n=0;n<=12;++n) for(unsigned j=0;j<2048;++j){
        active.last=items+n;
        C2DBoxI box;
        box.TLX=long(j%19)-10;
        box.TLY=long((j/19)%17)-9;
        box.BRX=box.TLX+(j/13)%12;
        box.BRY=box.TLY+(j/7)%11;
        CThingMap* expected[12];
        unsigned hits=0;
        for(unsigned i=0;i<n;++i){
            items[i]=entries+((j%3==0?i/2:i)+j)%12;
            C2DBoxI& b=*reinterpret_cast<C2DBoxI*>(reinterpret_cast<char*>(items[i]->map)+0x20);
            if(intersects(b.TLX,b.BRX,box.TLX,box.BRX) && intersects(b.TLY,b.BRY,box.TLY,box.BRY))
                expected[hits++]=items[i]->map;
        }
        manager.get()->GetAllActiveThingMapsInArea(box,answer);
        if(answer.size()!=hits)return 1;
        for(unsigned i=0;i<hits;++i)if(answer[i]!=expected[i])return 2;
        ++cases;
    }
    std::printf("006384b0_TEST PASS %u active sets, odd extents, repeated entries, ordering and destination reuse\n",cases);
    return 0;
}
