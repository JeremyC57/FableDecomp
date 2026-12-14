#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_C2DVECTOR_ORIGINAL_COPIES_PASS26
#define FABLE_RETAIL_C3DVECTOR_GETANGLEYZ
#define FABLE_RETAIL_C3DVECTOR_ADD_XY_GROUP
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COMPONENT_CTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_C3DVECTOR_ACCURATE_SQUARE_GROUPS_PASS23
#define FABLE_RETAIL_IS_THING_ALIVE

#define FABLE_RETAIL_SUMMONER_ORB_LIMIT_UPPER
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS_FIRST
#define FABLE_RETAIL_C3DVECTOR_ISNONZERO_ORIGINAL_YXZ
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_EGOD
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTHINGCREATUREBASE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_C3DVECTOR_NONZERO
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C3DVECTOR_ACCURATE_MAGNITUDE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_CROSSWITHUP
#define FABLE_RETAIL_PROJECTILE_PRESSURE_PASS28
#define FABLE_RETAIL_PROJECTILE_SETFOV_PASS28
#define FABLE_RETAIL_NCAMERAMODES_CBASE_SETPOSITION_INLINE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER_INPUT
#define FABLE_RETAIL_CCAMERAMODEDEF_CYLINDER
#define FABLE_RETAIL_CPROJECTILEWEAPON_INVERTY_PASS28
#define FABLE_RETAIL_PROJECTILE_UPDATE_PASS28
#define FABLE_RETAIL_NCAMERAMODES_CPROJECTILEWEAPON_HEIGHT
#define FABLE_RETAIL_CUSERPROFILEMANAGER_ORIGINAL_TARGETING_QUERY
#define FABLE_RETAIL_CTCTARGETINGPLAYER_MAXDISTANCE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_NCAMERAMODES_CBASE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_INLINE_ACCESSORS
#define FABLE_RETAIL_NCAMERAMODES_CBASE_INLINE_LEFTSTICK
#define FABLE_RETAIL_NCAMERAMODES_CBASE_INLINE_SETTERS
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CUSERPROFILEMANAGER
#define FABLE_RETAIL_CUSERPROFILEMANAGER_VIDEODEFAULTS
#define FABLE_RETAIL_CUSERPROFILEMANAGER_CAMERAINPUT
#define FABLE_RETAIL_CTCHERORANGEDATTACKS_ZLOCKPRESSURE_INLINE
#define FABLE_RETAIL_CTCTARGETINGPLAYER_MAXTARGETINGDISTANCE
#define FABLE_RETAIL_CTCHERORANGEDATTACKS
#define FABLE_RETAIL_CTCTARGETINGPLAYER
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C3DVECTOR_SQUARED_MAGNITUDE_ORIGINAL_EXPR_PASS23
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQRTF
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_C3DVECTOR_SQUARE_GROUPED_PASS23
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_GROUPED_CROSS_PASS22
#define FABLE_RETAIL_C3DVECTOR_CROSS_OPERATOR_PASS29
#include <math.h>
#include <float.h>
struct CameraFixture;
#define private private: friend struct ::CameraFixture; private
#define protected protected: friend struct ::CameraFixture; protected
#include "fable_assert.h"
#include "engine/GFLimit.h"
#include "engine/CAnimSet.h"
#include "rebuild_abi.h"
#include "engine/ThingAlive.h"
#include "engine/C2DExtentsI.h"
#include "engine/CThing.h"
class CTCMapwho;
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingSearchTools.h"
#include "engine/C2DBoxI.h"
#include "engine/CThingFilter_IsNot.h"

#include "engine/C2DBoxF.h"
class CThing;
#include "engine/NCameraModes_CProjectileWeapon.h"
#include "engine/CCameraModeDef.h"
#include "engine/NCameraModes_CTools.h"
#include "engine/CThingPhysical.h"
#include "engine/CThingGameObject.h"
#include "engine/CTCHitLocations.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CTCTargetingPlayer.h"
#include "engine/CTCHeroRangedAttacks.h"
#include "engine/C2DBoxI.h"
#include "engine/C2DCoordI.h"
#include "engine/CThingSearchTools.h"
#include "engine/CWorld.h"
#include "engine/CThingFilter_IsNot.h"
#include "fable_user_profile.h"
#undef protected
#undef private
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define CHECK(x) do { if (!(x)) { printf("trial %d: check failed at %d: %s\n",trial,__LINE__,#x); fflush(stdout); exit(2); } } while (0)
static int trial, lookups, spheres, targets, sight, maps, zoomCalls, distanceCalls;
static bool locked, show, analogue, noDirection, hasRange;
static int contact;
static float zoom, lastHeight, lastPhi, radius;
static unsigned profileImage[512], managerImage[160];
static unsigned observer[512], victim[512], hit[512], component[512], user[512], world[512], tools[512], spatial[512];
static const C3DVector centre(0,0,0);
static C3DVector sphere;
static CThing* current;
template<class T> static T& at(void* p,int n)
{
    return *reinterpret_cast<T*>(static_cast<unsigned char*>(p)+n);
}
static bool near(float a,float b) { return fabs(a-b)<.00005; }
static float limit(float x) {return x<0 ? 0 : x>1 ? 1 : x;}
extern const float DELTA_NOTIONAL_ZERO=.0001f;
#ifndef FABLE_TEST_WITH_CAMERA_OWNERS
namespace std {
template<class I,class O> O FABLE_FASTCALL __uninitialized_copy(I a,I b,O dest,const __true_type&)
{
    while (a!=b) *dest++=*a++;
    return dest;
}
template float* FABLE_FASTCALL __uninitialized_copy<const float*,float*>(const float*,const float*,float*,const __true_type&);
}
#endif
namespace NThingMap {
extern const CLayerInfo LayerInfo[1]={};
long MaxLayers=0;
}
unsigned long CThingSearchTools::SearchID, CThingSearchTools::NoLookups, CThingSearchTools::NoThingsScanned;
inline void CThingSearchTools::GetAllThingMapsInArea(const C2DBoxI&,std::vector<NThingMap::CThingMap*>& output) const
{
    CHECK(this==reinterpret_cast<CThingSearchTools*>(spatial));
    CHECK(output.size()==0);
    ++maps;
}
inline C2DBoxI CThingSearchTools::ClipAndConvertWorldMapAreaToLocalArea(const NThingMap::CThingMap&,const C2DBoxI& box) const
{
    CHECK(false);
    return box;
}
inline bool CThingFilter_IsNot::operator()(const CThing&) const { CHECK(false); return false; }
inline CUserProfileManager& FABLE_FASTCALL CUserProfileManager::Get()
{
    ++lookups;
    // The first targeting query is mandatory. A later range lookup is optional.
    if (!hasRange) at<unsigned>(observer,32)=0;
    return *reinterpret_cast<CUserProfileManager*>(user);
}
#ifndef FABLE_TEST_WITH_CAMERA_OWNERS
inline const C3DVector& CThing::GetPos()const { CHECK(this==reinterpret_cast<CThing*>(observer)); return centre; }
#endif
inline void C3DVector::Rotate(const C3DVector&,float)
{
    // A fixed turn makes the observed point and lateral displacement independently measurable.
    *this=noDirection ? centre : C3DVector(0,2,0);
}
inline C3DVector& C3DVector::AccurateNormalise()
{
    float n=(float)sqrt((double)X*X+(double)Y*Y+(double)Z*Z);
    if(n>0) { X/=n;Y/=n;Z/=n; }
    return *this;
}
#ifndef FABLE_TEST_WITH_CAMERA_OWNERS
inline bool CTCHeroRangedAttacks::IsUsingProjectileTargetingAnalogueZoom()const {return analogue;}
inline float CTCHeroRangedAttacks::GetProjectileTargetingZoomParameter()const {++zoomCalls;return zoom;}
#endif
inline float CTCTargetingPlayer::GetMaxTargetingDistance()const {++distanceCalls;return 7;}
inline void CTCHitLocations::GetBoundingSphere(C3DVector& pos,float& r,bool full)const
{
    ++spheres;
    CHECK(locked && full);
    pos=sphere;
    r=radius;
}
namespace NCameraModes {
bool CProjectileWeapon::InvertY;
#ifndef FABLE_TEST_WITH_CAMERA_OWNERS
inline const CThingGameObject* CBase::GetObservedThing()const {return reinterpret_cast<CThingGameObject*>(observer);}
#endif
inline const CTools& CBase::GetCamTools()const {return *reinterpret_cast<CTools*>(tools);}
inline const CWorld& CBase::GetWorld()const {return *reinterpret_cast<CWorld*>(world);}
inline C3DVector CProjectileWeapon::GetPosFromParams(float phi,float h)const
{
    lastPhi=phi;
    lastHeight=h;
    return C3DVector(0,-1,1.6f);
}
inline C3DVector CProjectileWeapon::GetLookDirectionXYFromParams(float,float)const { return C3DVector(0,1,0); }
inline float CProjectileWeapon::GetPhiForTargetedThing(const CThing& thing) const
{
    ++targets;
    CHECK(&thing==current);
    return .125f;
}
inline float CProjectileWeapon::GetHeightParamForTargetedThingWithPhi(const CThing& thing,float phi)const
{
    CHECK(&thing==current && phi==.125f);
    return .625f;
}
inline bool CTools::IsLineOfSight(const std::vector<const CThing*>& list,const C3DVector& start,const C3DVector& end,
    C3DVector& pos,C3DVector& normal,float& r,const CThing** thing,ELOSTest test,bool flag)const
{
    ++sight;
    CHECK(!flag && this==reinterpret_cast<CTools*>(tools));
    r=.5f;
    normal=C3DVector(0,0,1);
    if ((int)test==15) {
        CHECK(locked && list.size()==1 && list[0]==current && sight==1);
        CHECK(near(start.Y,-1) && near(end.X,0));
        *thing=contact==0 ? 0 : reinterpret_cast<CThing*>(hit);
        return contact==3;
    }
    CHECK((int)test==8 && list.size()==0 && maps==1);
    CHECK(near(start.X,0) && near(start.Y,0) && near(start.Z,end.Z));
    *thing=0;
    pos=C3DVector(12,13,14);
    return show;
}
}
typedef NCameraModes::CProjectileWeapon Camera;
static bool* reverse;
template<bool* value> struct Bind {
    Bind(){reverse=value;}
    static Bind instance;
};
template<bool* value> Bind<value> Bind<value>::instance;
template struct Bind<&Camera::InvertY>;
static CThing* FABLE_FASTCALL best(const CTCTargetingBase*) {return current;}
struct Entry { unsigned key; void* address; };
static void install(unsigned* thing,Entry* entries,int n)
{
    at<Entry*>(thing,0x44)=entries;
    at<Entry*>(thing,0x48)=entries+n;
    at<Entry*>(thing,0x4c)=entries+n;
}
static void exercise()
{
    unsigned frame[72]={0},definition[64]={0},base[64]={0},locations[64]={0};
    typedef CThing* (FABLE_FASTCALL *Query)(const CTCTargetingBase*);
    Query methods[31]={0};
    methods[30]=best;
    at<Query*>(base,0)=methods;
    Entry observed[]={{8,base},{129,component}};
    Entry enemy[]={{127,locations}};
    install(observer,observed,2);
    install(victim,enemy,1);
    at<unsigned>(observer,32)=256;
    at<unsigned>(observer,48)=2;
    at<void*>(world,0x20)=spatial;
    at<void*>(frame,0x44)=definition;
    at<C3DVector>(frame,0xa9)=C3DVector(1,0,0);
    at<C3DVector>(frame,0xb5)=C3DVector(0,1,0);
    at<C3DVector>(frame,0xc1)=C3DVector(0,0,1);
    const int mode=trial%6;
    current=mode ? reinterpret_cast<CThing*>(victim) : 0;
    at<bool>(victim,0x91)=mode==1;
    at<unsigned>(victim,0x2c)=mode==3 ? 0 : (1u<<31);
    at<float>(component,0x3c)=mode==2 ? 0 : .75f;
    locked=mode>=4;
    contact=(trial/6)%4;
    at<bool>(hit,0x91)=contact==1;
    radius=.125f+.25f*(trial%4);
    sphere=trial&1 ? C3DVector(5,1,2) : C3DVector(0,4,1);
    show=(trial/24)%2!=0;
    analogue=(trial/48)%2!=0;
    noDirection=trial%19==0;
    hasRange=trial<1536;
    const bool other=(trial/96)%2!=0, invX=(trial/192)%2!=0, invY=(trial/384)%2!=0;
    *reverse=(trial/768)%2!=0;
    at<bool>(user,0xc)=other;
    at<bool>(user,other ? 0xd1:0x11)=invX;
    at<bool>(user,other ? 0xd2:0x12)=invY;
    float sensitivity=(trial%11-3)*.25f;
    at<float>(user,other ? 0x130:0x7c)=sensitivity;
    bool fovZoom=(trial/3)%2!=0;
    zoom=(trial%7-2)*.25f;
    struct Link {void* object; unsigned refs;} link={observer,2};
    unsigned physics[16]={0};
    at<void*>(observer,0x60)=physics;
    at<void*>(frame,0x40)=managerImage;
    at<void*>(managerImage,0x104)=&link;
    at<void*>(component,0x10)=profileImage;
    at<bool>(profileImage,0x136)=analogue;
    at<float>(component,0x40)=zoom;
    at<bool>(definition,0x98)=fovZoom;
    at<float>(definition,0x9c)=.3f;
    at<float>(definition,0xa0)=10;
    at<float>(definition,0x78)=.8f;
    at<float>(definition,0x7c)=.1f;
    at<float>(definition,0x88)=1.5f;
    at<float>(definition,0x8c)=.2f;
    at<float>(frame,0x98)=.375f;
    at<float>(frame,0x9c)=-.75f;
    float* x=&at<float>(frame,0xd0);
    float h=(trial%13-2)*.125f;
    x[0]=.25f; x[1]=h; x[2]=.01f; x[3]=.02f;
    x[4]=(trial%3-1)*.2f; x[5]=(trial%5-2)*.25f;
    x[6]=.25f; x[7]=-.5f;
    float lx=x[4],ly=x[5];
    at<float>(frame,0xfc)=.11f;
    at<float>(frame,0x104)=.2f;
    lookups=spheres=targets=sight=maps=zoomCalls=distanceCalls=0;
    reinterpret_cast<Camera*>(frame)->NCameraModes::CProjectileWeapon::Update();
    CHECK(lookups==3 && maps==1 && spheres==int(locked) && targets==int(locked) && sight==1+locked);
#ifndef FABLE_TEST_WITH_CAMERA_OWNERS
    CHECK(zoomCalls==int(analogue));
#endif
    CHECK(distanceCalls==int(!noDirection && hasRange));
    float factor=.2f/(80.f/360)*(limit(sensitivity)+.5f);
    float u=invX ? -.375f : .375f;
    float v=invY!=*reverse ? -.75f : .75f;
    if (locked) {
        CHECK(near(x[0],.21875f) && near(x[1],limit((3*h+.625f)*.25f)));
        CHECK(x[2]==0 && x[3]==0);
        if (contact==2) {
            CHECK(near(x[6],.25f+.2f*(.8f*factor*u-.025f)));
            CHECK(near(x[7],-.5f+.2f*(1.5f*factor*v+.1f)));
        } else CHECK(x[4]==lx && x[5]==ly && x[6]==0 && x[7]==0);
    } else {
        float dx=.01f+.2f*(.8f*factor*u-.001f);
        float dy=.02f+.2f*(1.5f*factor*v-.004f);
        CHECK(near(x[0],.25f+lx+.2f*dx) && near(x[1],limit(h+ly+.2f*dy)));
        CHECK(near(x[2],dx) && near(x[3],dy));
        CHECK(x[4]==0 && x[5]==0 && x[6]==0 && x[7]==0);
    }
    CHECK(near(lastPhi,x[0]+x[4]) && near(lastHeight,limit(x[1]+x[5])));
    float expected=80.f/360, blend=analogue?zoom:1;
    if (blend>=0) expected+=(.11f-expected)*blend;
    CHECK(near(at<float>(frame,0x104),(.6f+expected)/4) && near(at<float>(frame,0x84),(.6f+expected)/4));
    const C3DVector& look=at<C3DVector>(frame,0x10);
    CHECK(near(look.X,0) && near(look.Y,noDirection?-1.f:hasRange?6.f:0.f) && near(look.Z,1.6f));
    const C3DVector& pos=at<C3DVector>(frame,0x54);
    if (!show) CHECK(pos.X==12 && pos.Y==13 && pos.Z==14);
    else {
        float distance=locked ? (float)sqrt(sphere.X*sphere.X+sphere.Y*sphere.Y+sphere.Z*sphere.Z) : .3f;
        CHECK(near(pos.X,noDirection?0.f:(float)(.25*exp(-2*lastHeight*lastHeight))));
        CHECK(near(pos.Y,noDirection?-1.f:-1.f+(fovZoom?.3f:distance)) && near(pos.Z,1.6f));
    }
}
struct CameraFixture {
    template<class T> static void require(T method) { CHECK(method != 0); }
    static void checkBindings() {
        using namespace NCameraModes;
        require(&CThingSearchTools::GetAllThingMapsInArea);
        require(&CThingSearchTools::ClipAndConvertWorldMapAreaToLocalArea);
        require(&CThingFilter_IsNot::operator());
        require(&CUserProfileManager::Get);
        require(&CThing::GetPos);
        require(static_cast<void (C3DVector::*)(const C3DVector&,float)>(&C3DVector::Rotate));
        require(&C3DVector::AccurateNormalise);
        require(&CTCHeroRangedAttacks::IsUsingProjectileTargetingAnalogueZoom);
        require(&CTCHeroRangedAttacks::GetProjectileTargetingZoomParameter);
        require(&CTCTargetingPlayer::GetMaxTargetingDistance);
        require(&CTCHitLocations::GetBoundingSphere);
        require(&CBase::GetObservedThing);
        require(&CBase::GetCamTools);
        require(&CBase::GetWorld);
        require(&Camera::GetPosFromParams);
        require(&Camera::GetLookDirectionXYFromParams);
        require(&Camera::GetPhiForTargetedThing);
        require(&Camera::GetHeightParamForTargetedThingWithPhi);
        typedef bool (CTools::*Sight)(const std::vector<const CThing*>&,const C3DVector&,const C3DVector&,
                                      C3DVector&,C3DVector&,float&,const CThing**,CTools::ELOSTest,bool) const;
        require(static_cast<Sight>(&CTools::IsLineOfSight));
    }
};
int main()
{
    CameraFixture::checkBindings();
    // The debug wrapper forwards to operator^. Check both forms, including
    // orientation, parallel arguments, and component rounding.
    for (int i=0; i<4096; ++i) {
        C3DVector a((i%13-6)*0.27f,(i%11-5)*0.47f,(i%7-3)*0.15f);
        C3DVector b((i%5-2)*0.12f,(i%17-8)*0.39f,(i%19-9)*0.34f);
        if (i%9==0) b=a;
        C3DVector viaCall=a.Cross(b), viaOperator=a^b;
        CHECK(viaCall.X==viaOperator.X && viaCall.Y==viaOperator.Y && viaCall.Z==viaOperator.Z);
        CHECK(near(viaOperator.X,a.Y*b.Z-a.Z*b.Y));
        CHECK(near(viaOperator.Y,a.Z*b.X-a.X*b.Z));
        CHECK(near(viaOperator.Z,a.X*b.Y-a.Y*b.X));
    }
    CHECK(reverse);
    for (trial=0;trial<3072;++trial) exercise();
    puts("3072 camera frames");
    puts("00879900_TEST PASS");
    return 0;
}
