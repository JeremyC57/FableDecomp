#define FABLE_ONHIT_TEST_ACCESS
// Leaf: ?UpdateDynamicHitThings@CTCDExplosion@@AAEXMM@Z
// Flags: /Gr
// Inline-budget: 0080ECC0 and 0080EB80 both call the 82-byte 0080E480 filter; without its out-of-line boundary the rough-area body grows from 643 to 712 bytes. /Ob1 also leaves 712; /d2inlS50 loses one indexed copy, and /d2inlS200 makes the primary 862 bytes.
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGCREATUREBASE_STATTYPEFLAGS
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_EGOD
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_EXPLOSION_HITS_PASS29
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_COMPONENT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_TRANSFORM_PASS30
#define FABLE_RETAIL_STLP_NOT1
#define FABLE_RETAIL_STLP_REMOVE_COPY_IF
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_THINGFILTER_ISNOTLIST_INLINE_CTOR
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#define FABLE_RETAIL_CBASEOBJECT_ORIGINAL_ACCESS
#define FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C3DVECTOR_SUBTRACT_ASSIGN
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_MAP_VALIDATE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_DYNAMIC_EXPLOSION_PASS29
#define FABLE_RETAIL_CHITPARAMETERS_SPECIALABILITY
#define FABLE_RETAIL_CFILTER_BIND5_ONLY_PASS30
#define FABLE_RETAIL_CTCDEXPLOSION_DYNAMIC_HITS_PASS30
#define FABLE_RETAIL_CMODEBASE_ORIGINAL_GETTYPE_PASS26
#define FABLE_RETAIL_C3DVECTOR_TOCOORDI
#include "engine/CThing.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CTCMapwho.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_IsNot.h"
#include "engine/C2DBoxI.h"
#include "engine/CThingFilter_IsNotList.h"
#include "engine/CThingFilter_In2DRange.h"
#include "engine/TargetingPlayerSupport.h"
#include "engine/CThingCreatureBase.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCDExplosion.h"
#include "engine/tcd_explosion_filters.h"
#include "stlport/fable_algorithm.h"
#include "engine/CHitParameters.h"
#include "engine/EDamageAttribute.h"

void CTCDExplosion::UpdateDynamicHitThings(float inner_rad, float outer_rad)
{
    const C3DVector& base_pos = GetParentThing().GetPos();
    C2DBoxI area(base_pos.ToC2DCoordI(), (long)outer_rad);

    std::vector<const CThing*> things_to_ignore;
    std::transform(ImmuneThings.begin(), ImmuneThings.end(),
                   std::back_inserter(things_to_ignore), CGetThingFromIntelligentPointer());
    std::vector<const CThing*> specified_things_to_hit;
    std::transform(SpecifiedThingsToHit.begin(), SpecifiedThingsToHit.end(),
                   std::back_inserter(specified_things_to_hit), CGetThingFromIntelligentPointer());

    std::list<CThingCreatureBase*> creature_list;
    GetThingSearchTools().GetAllThingsInRoughArea<CThingCreatureBase>(
        area, GFFilter_Bind5(CThingFilter_IsNot(GetParentThing()), CThingFilter_IsNotList(things_to_ignore),
                             CThingFilter_In2DRange(base_pos, outer_rad),
                             std::not1(CThingFilter_In2DRange(base_pos, inner_rad)),
                             CThingFilter_IsAffectedByExplosions()), creature_list);

    for (std::list<CThingCreatureBase*>::iterator it = creature_list.begin(); it != creature_list.end(); ++it) {
        CThingCreatureBase* pcreature = *it;
        if (specified_things_to_hit.empty() ||
            std::find(specified_things_to_hit.begin(), specified_things_to_hit.end(), pcreature) != specified_things_to_hit.end()) {
            C3DVector hit_position(base_pos);
            C3DVector hit_direction = pcreature->GetPos() - base_pos;
            hit_direction.Z = 0.0f;
            if (hit_direction.IsNonZero())
                hit_direction.AccurateNormalise();
            CHitParameters hit_parameters(0, &GetParentThing(), 0, hit_position, hit_direction, false, false, false, false);
            hit_parameters.AddDamageWithAttribute(DAMAGE_EXPLOSION, MaxDamage);
            pcreature->OnHit(hit_parameters);
            HitThings.push_back(CIntelligentPointer<CThing>(pcreature));
        }
    }
}
// Exercise the stock STLport transform, lookup, five predicates and area traversal on one native map cell.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
namespace {
static void check(bool ok, int line) { if (!ok) { fprintf(stderr, "fixture line %d\n", line); exit(1); } }
#define CHECK(c) check((c),__LINE__)
enum { N=9 };
union Aligned { double align; unsigned char b[0x600]; };
static Aligned things[N],phys[N],whos[N],nodes[N],modes[N],keys[N],map,search,level,cellVector,cell,explosion;
static NThingMap::CThingMap* maps[1];
static void *vt[66],*modevt[2];
static C3DVector positions[N],lastPosition,lastDirection;
static int sent[N*2],count,normalizations,hitStage,modeIds[N],currentCount;
static float initDamage;static CHitParameters* active;static C2DBoxI observed;
static long rawLong(const void* p,unsigned off){long x;memcpy(&x,(const char*)p+off,4);return x;}
static void setLong(void* p,unsigned off,long x){memcpy((char*)p+off,&x,4);}
static void put(void* p,unsigned off,const void* v){memcpy((char*)p+off,&v,sizeof(v));}
static void vec(void* p,void* first,void* end,void* cap){put(p,0,first);put(p,4,end);put(p,8,cap);}
static CThing* thing(int i){return reinterpret_cast<CThing*>(things[i].b);}
static int which(const void* p){for(int i=0;i<N;++i)if(p==things[i].b)return i;CHECK(false);return -1;}
static bool near(float a,float b){return fabs(a-b)<0.00001;}
static C3DVector expectedPos,expectedDir;
struct Callbacks {
    void hit(CHitParameters& h){
        int i=which(this);CHECK(hitStage==2&&active==&h);hitStage=3;
        CHECK(lastPosition.X==expectedPos.X&&lastPosition.Y==expectedPos.Y&&lastPosition.Z==expectedPos.Z);
        float dx=positions[i].X-expectedPos.X,dy=positions[i].Y-expectedPos.Y;
        double distance=sqrt((double)dx*dx+(double)dy*dy);
        if(distance>0.0001){dx=(float)(dx/distance);dy=(float)(dy/distance);}
        CHECK(near(lastDirection.X,dx)&&near(lastDirection.Y,dy)&&lastDirection.Z==0.0f);
        CHECK(count<2*N);sent[count++]=i;
    }
    NCreatureMode::EMode getType()const{
        for(int i=0;i<N;++i)if(this==(const void*)modes[i].b)return (NCreatureMode::EMode)modeIds[i];
        CHECK(false);return (NCreatureMode::EMode)0;
    }
};
}
const float DELTA_NOTIONAL_ZERO=0.0001f;
CBaseIntelligentPointer::CBaseIntelligentPointer():PData(0){}
CBaseIntelligentPointer::~CBaseIntelligentPointer(){}
CBaseObject* CBaseIntelligentPointer::GetPItem()const{return reinterpret_cast<CBaseObject*>(PData);}
void CBaseIntelligentPointer::SetPItem(CBaseObject* p){PData=reinterpret_cast<CBaseObjectPointer*>(p);}
const C3DVector& CThing::GetPos()const{return positions[which(this)];}
C3DVector& C3DVector::AccurateNormalise(){++normalizations;double k=sqrt((double)X*X+(double)Y*Y+(double)Z*Z);CHECK(k>0);X=(float)(X/k);Y=(float)(Y/k);Z=(float)(Z/k);return *this;}
bool CThingFilter_IsNot::operator()(const CThing& t)const{return &t!=&Thing;}
bool CThingFilter_IsNotList::operator()(const CThing& t)const{
    CHECK(PNotList&&!PNotList2);
    for(std::vector<const CThing*>::const_iterator i=PNotList->begin();i!=PNotList->end();++i)if(*i==&t)return false;
    return true;
}
bool CThingFilter_In2DRange::operator()(const CThing& t)const{
    int i=which(&t);if(!rawLong(&t,0x60))return false;
    float x=positions[i].X-Pos.X,y=positions[i].Y-Pos.Y;return x*x+y*y<Range*Range;
}
CTCCreatureModeManager::CModeBase& CTCCreatureModeManager::GetCurrentMode()const{
    for(int i=0;i<N;++i)if(this==(const void*)whos[i].b)return *reinterpret_cast<CModeBase*>(modes[i].b);
    CHECK(false);return *reinterpret_cast<CModeBase*>(modes[0].b);
}
CThingSearchTools& CTCBase::GetThingSearchTools(){return *reinterpret_cast<CThingSearchTools*>(search.b);}
unsigned long CThingSearchTools::NoThingsScanned,CThingSearchTools::NoLookups,CThingSearchTools::SearchID;
namespace NThingMap {long MaxLayers=1;const CLayerInfo LayerInfo[1]={};}
void CThingSearchTools::GetAllThingMapsInArea(const C2DBoxI& box,std::vector<NThingMap::CThingMap*>& out)const{
    observed=box;maps[0]=reinterpret_cast<NThingMap::CThingMap*>(map.b);vec(&out,maps,maps+(currentCount?1:0),maps+1);
}
C2DBoxI CThingSearchTools::ClipAndConvertWorldMapAreaToLocalArea(const NThingMap::CThingMap&,const C2DBoxI&)const{
    C2DBoxI b;b.TLX=b.TLY=0;b.BRX=b.BRY=1;return b;
}
CHitParameters::CHitParameters(NHitLocations::CHitLocation* loc,CThing* hitter,CThing* weapon,const C3DVector& pos,const C3DVector& dir,bool down,bool block,bool flourish,bool counter){
    CHECK(hitter==thing(0)&&!loc&&!weapon&&!down&&!block&&!flourish&&!counter&&!active&&!hitStage);
    active=this;lastPosition=pos;lastDirection=dir;hitStage=1;
}
void CHitParameters::AddDamageWithAttribute(EDamageAttribute attr,float damage){CHECK(hitStage==1&&active==this&&attr==DAMAGE_EXPLOSION&&damage==initDamage);hitStage=2;}
CHitParameters::~CHitParameters(){CHECK(active==this&&hitStage==3);active=0;hitStage=0;}
class COnHitFixture {
public:
 static void run(){
    static const float off[N][2]={{0,0},{0,0},{0.00005f,0},{0.0002f,0},{0,2},{3,4},{-3,4},{5.5f,0},{-1,-1}};
    static const float bands[][2]={{0,0},{0,1},{0,2},{2,5},{0,5.5f},{0,6},{5,2},{-2,5},{0,-5.5f}};
    void(Callbacks::*hit)(CHitParameters&)=&Callbacks::hit;NCreatureMode::EMode(Callbacks::*get)()const=&Callbacks::getType;
    CHECK(sizeof(hit)==4&&sizeof(get)==4);memcpy(vt+65,&hit,4);memcpy(modevt+1,&get,4);
    vec(map.b+4,level.b,level.b+20,level.b+20);setLong(level.b,4,1);
    vec(map.b+20,cellVector.b,cellVector.b+12,cellVector.b+12);vec(cellVector.b,cell.b,cell.b+4,cell.b+4);put(cell.b,0,nodes[0].b);
    for(unsigned band=0;band<sizeof(bands)/sizeof(bands[0]);++band)for(unsigned mask=0;mask<256;++mask)for(unsigned list=0;list<5;++list){
        memset(explosion.b,0,sizeof(explosion.b));CTCDExplosion& e=*reinterpret_cast<CTCDExplosion*>(explosion.b);
        put(&e,4,thing(0));e.MaxDamage=initDamage=(mask&8)?-7.5f:12.25f;currentCount=mask==255?0:N;
        float x=(mask&1)?-1.75f:0,y=(mask&2)?2.25f:0,z=(mask&4)?-91.0f:37.0f;
        expectedPos=C3DVector(x,y,z);float inner=bands[band][0],outer=bands[band][1];
        for(int i=0;i<N;++i){
            positions[i]=C3DVector(x+off[i][0],y+off[i][1],z+17*i);
            modeIds[i]=(i==4&&(mask&4))?95:((i+mask)%3==0?-1:94);
            put(things[i].b,0,vt);setLong(things[i].b,0x6c,(i==7&&(mask&128))?7:15);
            put(things[i].b,0x60,(i==5&&(mask&16))?0:phys[i].b);setLong(things[i].b,0x24,modeIds[i]<0?0:0x20000);
            setLong(keys[i].b,0,0x31);put(keys[i].b,4,whos[i].b);vec(things[i].b+0x44,keys[i].b,keys[i].b+8,keys[i].b+8);
            put(modes[i].b,0,modevt);put(nodes[i].b,0,whos[i].b);put(nodes[i].b,4,i+1<N?nodes[i+1].b:0);
            put(whos[i].b,4,thing(i));setLong(whos[i].b,0x4c,0);
        }
        if(mask&32){e.ImmuneThings.push_back(thing(6));e.ImmuneThings.push_back(thing(6));e.ImmuneThings.push_back((CThing*)0);}
        if(list){for(int i=0;i<7;++i)e.SpecifiedThingsToHit.push_back((CThing*)0);
            if(list==1)e.SpecifiedThingsToHit[0].Set(thing(5));
            if(list==2)e.SpecifiedThingsToHit[6].Set(thing(5));
            if(list==3){e.SpecifiedThingsToHit[1].Set(thing(5));e.SpecifiedThingsToHit.push_back(thing(8));}}
        if(mask&64)e.HitThings.push_back(thing(5));
        count=normalizations=0;unsigned before=e.HitThings.size();e.UpdateDynamicHitThings(inner,outer);
        long cx=(long)x,cy=(long)y,r=(long)outer;
        CHECK(observed.TLX==cx-r&&observed.TLY==cy-r&&observed.BRX==cx+r&&observed.BRY==cy+r);
        unsigned expected=0;int units=0;
        for(int i=1;i<currentCount;++i){
            double dx=positions[i].X-x,dy=positions[i].Y-y,len=sqrt(dx*dx+dy*dy);
            if((i==5&&(mask&16))||(i==7&&(mask&128))||modeIds[i]==95||(i==6&&(mask&32))||len<fabs(inner)||len>=fabs(outer))continue;
            if(list&&!((i==5&&list<=3)||(i==8&&list==3)))continue;
            CHECK(expected<(unsigned)count&&sent[expected]==i&&before+expected<e.HitThings.size()&&e.HitThings[before+expected].Get()==thing(i));
            ++expected;if(len>0.0001)++units;
        }
        CHECK((unsigned)count==expected&&normalizations==units&&e.HitThings.size()==before+expected&&!hitStage&&!active);
        if(before)CHECK(e.HitThings[0].Get()==thing(5));
        typedef std::vector<CIntelligentPointer<CThing> > V;e.ImmuneThings.~V();e.SpecifiedThingsToHit.~V();e.HitThings.~V();
    }
 }
};
int main(){COnHitFixture::run();puts("0080c6d0_TEST PASS");return 0;}
