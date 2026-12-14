#define FABLE_RETAIL_CTHINGMAPMANAGER
#define FABLE_RETAIL_CTHINGMAPMANAGER_GETALLACTIVETHINGMAPSINAREA
#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_BOUND_SCAN_FILTER_INLINE
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_STATTYPEFLAGS
#define FABLE_RETAIL_MELEE_TRAP_SEARCH_COPIES_PASS33
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_TCSINROUGHAREA_BODY
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_STATTYPE
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_BITSET_TEST_SPEED_BODY

#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE

#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_STATTYPEFLAGS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_C2DBOXI

#include "fable_string.h"
namespace NThingMap {class CThingMap;}
class CThing;
#include "stlport/fable_containers.h"

#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CThingGameObject.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CTCMapwho.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingMapManager.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingFilter_None.h"
#include "engine/CThingFilter_IsThingAbleToBeEngagedInCombat.h"
#include "engine/CFilter_Bind2.h"
#include "engine/C2DBoxI.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef CFilter_Bind2<CThingFilter_None,CThingFilter_IsThingAbleToBeEngagedInCombat> CombatFilter;
typedef std::vector<CIntelligentPointer<CThing> > Results;

template<class T> union Image { unsigned long align; unsigned char data[sizeof(T)]; T* get(){ return reinterpret_cast<T*>(data); } };
template<class T> struct Range { T* first; T* last; T* limit; };
template<class T> static Range<T>& range(void* data) {return *reinterpret_cast<Range<T>*>(data);}
template<class T> static T& at(void* obj,unsigned offset) { return *reinterpret_cast<T*>(static_cast<unsigned char*>(obj)+offset); }
static Image<CThingSearchTools> search;
static Image<NThingMap::CThingMapManager> manager;
static Image<NThingMap::CThingMap> fixtureMap;
static Image<CTCMapwho> components[8];
static Image<CThingCreatureBase> actors[8];
static NThingMap::CMapwhoNode nodes[8];
static NThingMap::CMapwhoLevelInfo level;
static NThingMap::CThingMapCell cell;
static Range<NThingMap::CThingMapCell> cellRow;
static unsigned seed,starts,sets,drops,probes,clipped;
static NThingMap::CThingMap* maps[2];
unsigned long CThingSearchTools::NoLookups,CThingSearchTools::NoThingsScanned,CThingSearchTools::SearchID;
namespace NThingMap {
    long MaxLayers=1;
    extern const CLayerInfo LayerInfo[1]={};
}
void NThingMap::CThingMapManager::GetAllActiveThingMapsInArea(const C2DBoxI& box,std::vector<NThingMap::CThingMap*>& out) const {
    assert(this==manager.get() && box.TLX==-1 && box.BRY==3);
    Range<NThingMap::CThingMap*>& r=range<NThingMap::CThingMap*>(&out);
    assert(r.first==r.last);
    r.first=maps;r.last=maps+seed%3;r.limit=maps+2;
}
C2DBoxI CThingSearchTools::ClipAndConvertWorldMapAreaToLocalArea(const NThingMap::CThingMap& m,const C2DBoxI&) const {
    assert(this==search.get() && &m==fixtureMap.get());
    ++clipped;
    C2DBoxI box;box.TLX=box.TLY=0;
    box.BRX=(seed&32)?0:1;box.BRY=(seed&64)?0:1;
    return box;
}
namespace NCreatureMode {
bool __fastcall IsAbleToBeEngagedInCombat(const CThing& object) {
    ++probes;
    for (unsigned i=0;i<8;++i)
        if (actors[i].get()==&object) return ((seed>>7)+i)%3!=0;
    assert(false);return false;
}
}
CBaseIntelligentPointer::CBaseIntelligentPointer() {at<void*>(this,4)=0;++starts;}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {++drops;}
void CBaseIntelligentPointer::SetPItem(CBaseObject* obj) {at<CBaseObject*>(this,4)=obj;++sets;}
CBaseObject* CBaseIntelligentPointer::GetPItem() const {return at<CBaseObject*>(const_cast<CBaseIntelligentPointer*>(this),4);}
namespace std {
template<> void vector<CIntelligentPointer<CThing> >::_M_insert_overflow(iterator,const CIntelligentPointer<CThing>&,const __false_type&,size_type,bool) { assert(false); }
}
int main() {
    at<NThingMap::CThingMapManager*>(search.data,4)=manager.get();
    maps[0]=maps[1]=fixtureMap.get();
    level.Extents.X=level.Extents.Y=1;
    Range<NThingMap::CMapwhoLevelInfo>& levels=range<NThingMap::CMapwhoLevelInfo>(fixtureMap.data+4);
    levels.first=&level;levels.last=levels.limit=&level+1;
    Range<Range<NThingMap::CThingMapCell> >& rows=range<Range<NThingMap::CThingMapCell> >(fixtureMap.data+0x14);
    rows.first=&cellRow;rows.last=rows.limit=&cellRow+1;
    cellRow.first=&cell;cellRow.last=cellRow.limit=&cell+1;
    for (seed=0;seed<8192;++seed) {
        starts=sets=drops=probes=clipped=0;
        const unsigned count=(seed/3)%9;
        cell.PFirstNode=count?nodes:0;
        NThingMap::MaxLayers=(seed&16)?0:1;
        unsigned wanted=0,eligible=0;
        CThing* expected[8];
        for(unsigned i=0;i<count;++i) {
            nodes[i].PMapwho=components[i].get();nodes[i].PNext=i+1<count?nodes+i+1:0;
            at<CThing*>(components[i].data,4)=actors[i].get();
            bool creature=(i+seed)%4!=0;
            at<unsigned long>(actors[i].data,0x6c)=creature?15:7;
            if(seed%3 && !(seed&112) && creature) {
                ++eligible;
                if (((seed>>7)+i)%3!=0) expected[wanted++]=actors[i].get();
            }
        }
        C2DBoxI box;box.TLX=box.TLY=-1;box.BRX=box.BRY=3;
        CThingFilter_None all;CThingFilter_IsThingAbleToBeEngagedInCombat engaged;
        CombatFilter filter(all,engaged);
        Image<Results> output;
        unsigned long objects[16];
        Range<CIntelligentPointer<CThing> >& out=range<CIntelligentPointer<CThing> >(output.data);
        out.first=out.last=reinterpret_cast<CIntelligentPointer<CThing>*>(objects);out.limit=out.first+8;
        search.get()->GetAllThingsInRoughArea<CThingCreatureBase>(box,filter,*output.get());
        assert(clipped==seed%3 && probes==eligible && unsigned(out.last-out.first)==wanted);
        assert(starts==2*wanted && sets==starts && drops==wanted);
        for (unsigned j=0;j<wanted;++j) {
            assert(at<CThing*>(out.first+j,4)==expected[j]);
            out.first[j].CBaseIntelligentPointer::~CBaseIntelligentPointer();
        }
        assert(starts==drops);
    }
    puts("0078954d_TEST PASS 8192 empty, duplicate map, clipped bounds, type, combat and intelligent pointer cases");
    return 0;
}
