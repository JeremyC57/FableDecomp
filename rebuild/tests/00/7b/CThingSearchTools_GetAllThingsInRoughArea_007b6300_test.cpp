#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C2DCOORDI
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_STATTYPE
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_NTHINGMAP_LAYERINFO_ONLY
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_COUNTERS_PASS26
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_NOINLINE_PASS27
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE

#include "fable_string.h"
#include "fable_assert.h"
#include "engine/CThing.h"
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/C2DBoxI.h"
#include "engine/CThingSearchTools.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingFilter_HasDefGlobalIndex.h"
#include "engine/CThingFilter_In2DRange.h"


typedef CFilter_Bind2<CThingFilter_HasDefGlobalIndex, CThingFilter_In2DRange> WaterfallFilter;

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
namespace {
void require(bool ok, int line) {
    if (!ok) { printf("007b6300 check at %d\n",line); exit(1); }
}
#define CHECK(x) require((x),__LINE__)
enum { Things=6 };
union Storage { double alignment; unsigned char b[0x200]; };
Storage manager, worldMap, map, layer, cells, cell, objects[Things], nodes[Things], whos[Things];
C3DVector positions[Things], centre;
unsigned defMask, mapCount, clipCount, defCalls, rangeCalls;
bool noCells;
CThing* thing(unsigned index) { return reinterpret_cast<CThing*>(objects[index].b); }
unsigned indexOf(const CThing& t) { for (unsigned i=0;i<Things;++i) if (&t==thing(i)) return i; abort(); }
void put(unsigned char* p, unsigned off, const void* value) { memcpy(p+off,&value,sizeof(value)); }
void setLong(unsigned char* p, unsigned off, long value) { memcpy(p+off,&value,sizeof(value)); }
void range(unsigned char* p, const void* s, const void* e) { put(p,0,s);put(p,4,e);put(p,8,e); }
}
CThingSearchTools::CThingSearchTools(CThingManager& manager, CWorldMap& map)
    : WorldMap(map), PThingMapManager(0), ThingManager(manager) {}
CThingSearchTools::~CThingSearchTools() {}
unsigned long CThingSearchTools::NoThingsScanned, CThingSearchTools::NoLookups, CThingSearchTools::SearchID;
namespace NThingMap { long MaxLayers=1; const CLayerInfo LayerInfo[1]={}; }
void CThingSearchTools::GetAllThingMapsInArea(const C2DBoxI& box, std::vector<NThingMap::CThingMap*>& found) const {
    CHECK(found.empty() && box.TLX==-7 && box.BRY==13);
    for(unsigned i=0;i<mapCount;++i) found.push_back(reinterpret_cast<NThingMap::CThingMap*>(map.b));
}
C2DBoxI CThingSearchTools::ClipAndConvertWorldMapAreaToLocalArea(const NThingMap::CThingMap& m, const C2DBoxI& box) const {
    CHECK(&m==(const void*)map.b && box.TLY==3 && box.BRX==11); ++clipCount;
    C2DBoxI a; a.TLX=a.TLY=0; a.BRX=noCells?0:1; a.BRY=1; return a;
}
bool CThingFilter_HasDefGlobalIndex::operator()(const CThing& t) const {
    ++defCalls; CHECK(DefGlobalIndex==0x73f); return (defMask & (1u<<indexOf(t)))!=0;
}
bool CThingFilter_In2DRange::operator()(const CThing& t) const {
    ++rangeCalls; const C3DVector& p=positions[indexOf(t)];
    CHECK(Pos.X==centre.X&&Pos.Y==centre.Y&&Pos.Z==centre.Z&&Range==1.5f);
    float dx=p.X-Pos.X,dy=p.Y-Pos.Y;return dx*dx+dy*dy < Range*Range;
}
int main() {
    CThingSearchTools search(*reinterpret_cast<CThingManager*>(manager.b),*reinterpret_cast<CWorldMap*>(worldMap.b));
    range(map.b+4,layer.b,layer.b+20); setLong(layer.b,4,1);
    range(map.b+20,cells.b,cells.b+12); range(cells.b,cell.b,cell.b+4);
    put(cell.b,0,nodes[0].b);
    for(unsigned i=0;i<Things;++i) {
        put(nodes[i].b,0,whos[i].b); put(nodes[i].b,4,i+1<Things?nodes[i+1].b:0);
        put(whos[i].b,4,thing(i)); setLong(objects[i].b,0x6c,15);
    }
    C2DBoxI box;box.TLX=-7;box.TLY=3;box.BRX=11;box.BRY=13;
    unsigned count=0;
    for(unsigned repeat=0;repeat<2;++repeat)for(mapCount=0;mapCount<=2;++mapCount)
        for(unsigned empty=0;empty<2;++empty)for(defMask=0;defMask<64;++defMask) {
            noCells=empty!=0;centre=C3DVector(-2,3,repeat?41.0f:-9.0f);
            const float offsets[Things]={0.0f,0.5f,-1.4f,1.5f,2.0f,-1.0f};
            for(unsigned i=0;i<Things;++i) positions[i]=C3DVector(centre.X+offsets[(i+repeat)%Things],centre.Y,99);
            defCalls=rangeCalls=clipCount=0;
            std::vector<CThing*> output;
            output.push_back(0);
            WaterfallFilter filter=GFFilter_Bind2(CThingFilter_HasDefGlobalIndex(0x73f),CThingFilter_In2DRange(centre,1.5f));
            search.GetAllThingsInRoughArea<CThing>(box,filter,output);
            CHECK(!output[0] && clipCount==mapCount);
            unsigned expected=1,checked=0;
            for(unsigned i=0;i<Things && mapCount && !noCells;++i) if((defMask&(1u<<i))!=0) {
                ++checked;float distance=offsets[(i+repeat)%Things];
                if(distance>-1.5f && distance<1.5f) {CHECK(output.size()>expected&&output[expected]==thing(i));++expected;}
            }
            CHECK(defCalls==(mapCount&&!noCells?Things:0) && rangeCalls==checked && output.size()==expected);
            ++count;
        }
    CHECK(count==768); puts("007b6300_TEST PASS");return 0;
}
