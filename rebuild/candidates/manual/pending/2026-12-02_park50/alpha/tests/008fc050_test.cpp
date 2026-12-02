#define FABLE_SCAN_LINK_PRODUCTION
// Boundary fixtures use the 32-bit retail layouts. The scan, collision-point class,
// trig wrappers and STLport containers are included from the selected engine headers.
#include <stdio.h>
#include <math.h>
#include <string.h>
#include "rebuild_abi.h"
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CPHYSICSCOLLISIONPOINTSOBJECT_POINTS
#define FABLE_RETAIL_MATH_TRIG_TWO_PI
#ifdef FABLE_SCAN_LINK_PRODUCTION
#define FABLE_RETAIL_CPHYSICSFORCEMODELBASE_MESH_SCAN_DECL_PASS30
#else
#define FABLE_RETAIL_CPHYSICSFORCEMODELBASE_MESH_SCAN_PASS30
#endif
#include "engine/C3DVector.h"
#include "engine/CMeshIntersectionData.h"

extern const float DELTA_NOTIONAL_ZERO = 0.0001f;
extern const double TWO_PI = (double)6.2831855f;
extern const C3DVector UnitSet[4] = {
    C3DVector(0,0,0), C3DVector(1,0,0), C3DVector(0,1,0), C3DVector(0,0,1)
};
static unsigned long current_frame;
static int hits_at, mesh_trace[40], mesh_calls, bad_ray;
static C3DVector ray_end[40], expected_origin;
#define FABLE_RETAIL_CGAMECAMERAMANAGER_WORLD
#define FABLE_RETAIL_CGAMECAMERAMANAGER_WORLD_CTOR_PASS30
#define FABLE_RETAIL_NCAMERAMODES_CBASE_POSITION
#include "engine/CWorld.h"
#include "engine/CGameCameraManager.h"
#include "engine/NCameraModes_CBase.h"
#include "engine/CPhysicsMeshObject.h"
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CPhysicsMeshObject::~CPhysicsMeshObject() {}
CGameCameraManager::CGameCameraManager(const CWorld& world) : World(world) {}
long FABLE_FASTCALL CWorld::GetFrame() { return (long)current_frame; }
static const CPhysicsMeshObject* mesh_at[3];
namespace NCameraModes {
CBase::~CBase() {}
#ifndef FABLE_SCAN_LINK_PRODUCTION
const C3DVector& CBase::GetPosition() const {
    static const C3DVector position(9,10,11);
    return position;
}
#endif
class ScanOwner : public CBase {
public:
    void Update() {}
    EMode GetModeType() const { return (EMode)0; }
};
}
static bool near(float a, float b) { return fabs((double)a-b) < 0.00002; }
static bool near(const C3DVector& a, const C3DVector& b)
{
    return near(a.X,b.X) && near(a.Y,b.Y) && near(a.Z,b.Z);
}
bool CPhysicsMeshObject::GetPointIntersectionFromTo(const C3DVector& from, const C3DVector& to,
                                                  CMeshIntersectionData& hit) const
{
    int id=0;
    while (id<3 && mesh_at[id]!=this) ++id;
    if (id==3 || mesh_calls >= 40 || !near(from,expected_origin)) { ++bad_ray; return false; }
    mesh_trace[mesh_calls] = id;
    ray_end[mesh_calls++] = to;
    if (id != hits_at) return false;
    hit.IntersectionPosition = C3DVector(float(id), to.Y + 5, -9);
    return true;
}
#include "engine/NCameraModes_CPhysicsForceModelBase.h"
namespace NCameraModes {
CPhysicsCollisionPointsObject::CPhysicsCollisionPointsObject(long density, float start, float delta,
                                                           long r, long g, long b)
    : ScanDensity(density),StartTheta(start),DeltaTheta(delta),DebugGraphicsRed(r),DebugGraphicsGreen(g),DebugGraphicsBlue(b) {}
CPhysicsForceModelBase::CPhysicsForceModelBase(CBase& owner, const CGameCameraManager& camera, CPhysicsState& state)
    : LinkedState(state),Things(16,0,.25f,0,0,0),Themes(16,0,.25f,0,0,0),Ground(16,0,.25f,0,0,0),
      TriggerFrame(-200),Owner(owner),CameraManager(camera) {}
void CPhysicsForceModelBase::FrameUpdate() {}
void CPhysicsForceModelBase::Reset() {}
class ScanFixture : public CPhysicsForceModelBase {
public:
    ScanFixture(CBase& owner, const CGameCameraManager& camera, CPhysicsState& state)
        : CPhysicsForceModelBase(owner,camera,state) {}
    using CPhysicsForceModelBase::UpdateScan;
    C3DVector DoThingEvasion(){return C3DVector(0,0,0);}
    C3DVector DoThemeEvasion(){return C3DVector(0,0,0);}
    C3DVector DoGroundEvasion(){return C3DVector(0,0,0);}
    C3DVector DoCreatureEvasion(){return C3DVector(0,0,0);}
    C3DVector DoAttractToPoint(){return C3DVector(0,0,0);}
    C3DVector DoVelocityDamping(){return C3DVector(0,0,0);}
};
}
using namespace NCameraModes;

static long quota(float theta, long density)
{
    double difference = (double)theta - .25;
    return (long)((1.0 - 14.300000190734863 * difference * difference)*density);
}
static C3DVector sample(float theta, long density, float radius)
{
    const double phase = double(current_frame % density)/density * TWO_PI;
    const double latitude = theta * TWO_PI;
    return C3DVector(float(expected_origin.X+radius*sin(phase)*sin(latitude)),
                     float(expected_origin.Y+radius*cos(phase)*sin(latitude)),
                     float(expected_origin.Z+radius*cos(latitude)));
}
static C3DVector old_point(int ring,int index) {return C3DVector(float(100+ring), float(index), 2);}
static bool run(unsigned long frame, int density, float radius, int hit, int meshes,
                int initial_size, int selection)
{
    current_frame=frame; hits_at=hit; mesh_calls=0; bad_ray=0;
    CWorld world; ScanOwner owner; CGameCameraManager manager(world); CPhysicsState state;
    ScanFixture model(owner,manager,state); expected_origin=C3DVector(4,-2,.375f);
    // One latitude or five per frame. A missing band exercises fallback to the last node.
    const int count=selection<2?5:1;
    CPhysicsCollisionPointsObject points(density, selection==2?.625f:0, .125f, 1,2,3);
    std::list<CPhysicsMeshObject> objects;
    for(int i=0;i<3;++i) mesh_at[i]=0;
    for(int n=0;n<meshes;++n) {
        CPhysicsMeshObject m;
        objects.push_back(m);
        std::list<CPhysicsMeshObject>::iterator last=objects.end();
        mesh_at[n]=&*--last;
    }
    typedef std::pair<float,std::list<C3DVector> > Band;
    typedef std::list<Band>::iterator Iterator;
    int initial[5], expected_count[5], removed[5]={0}, writes[5]={0};
    C3DVector added[5][5]; int expected_meshes=0;
    for(int b=0;b<count;++b) {
        Band row; row.first=selection==1?1+b*.125f:b*.125f;
        points.SmartPointList.push_back(row);
        Iterator it=points.SmartPointList.end(); --it;
        initial[b]=int(quota(b*.125f,density))+initial_size;
        expected_count[b]=initial[b];
        for(int n=0;n<initial[b];++n) it->second.push_back(old_point(b,n));
    }
    if((unsigned int)frame < (unsigned int)(frame+density) && selection!=2) {
        for(int b=0;b<5;++b) {
            float theta=b*.125f;
            long q=quota(theta,density);
            if(frame%(density/q)) continue;
            int dest=selection==1?count-1:b;
            if(expected_count[dest]==q){++removed[dest]; --expected_count[dest];}
            C3DVector e=sample(theta,density,radius);
            if(hit>=0 && hit<meshes) { expected_meshes+=hit+1; e=C3DVector(float(hit),e.Y+5,-9); }
            else expected_meshes+=meshes;
            added[dest][writes[dest]++]=e; ++expected_count[dest];
        }
    }
    model.UpdateScan(points,objects,expected_origin,9,radius);
    if(sizeof(void*)==4) {
        unsigned int actual;
        memcpy(&actual,(const unsigned char*)&model+0x9c,sizeof(actual));
        if(actual!=(unsigned int)frame)return false;
    }
    if(mesh_calls!=expected_meshes||bad_ray)return false;
    int band=0;
    for(Iterator it=points.SmartPointList.begin();it!=points.SmartPointList.end();++it,++band) {
        if((int)it->second.size()!=expected_count[band])return false;
        int n=0; int old=initial[band]-removed[band];
        for(std::list<C3DVector>::iterator j=it->second.begin();j!=it->second.end();++j,++n) {
            C3DVector e=n<old?old_point(band,n+removed[band]):added[band][n-old];
            if(!near(*j,e))return false;
        }
    }
    int k=0;
    if((unsigned int)frame < (unsigned int)(frame+density) && selection!=2)
        for(int ring=0;ring<5;++ring) if(frame%(density/quota(ring*.125f,density))==0) {
            C3DVector e=sample(ring*.125f,density,radius);
            for(int n=0;n<meshes;++n){if(mesh_trace[k]!=n||!near(ray_end[k],e))return false;++k;if(n==hit)break;}
        }
    return band==count && k==mesh_calls;
}
int main()
{
    const unsigned long frames[]={0,1,2,7,16,31,0xfffffff1UL,0xffffffffUL};
    const float radii[]={0,-3,2.5f};
    for(int f=0;f<8;++f)for(int d=16;d<=32;d+=16)for(int r=0;r<3;++r)
        for(int m=0;m<=3;++m)for(int h=-1;h<m;++h)for(int fill=-1;fill<=1;++fill)for(int selection=0;selection<3;++selection)
            if(!run(frames[f],d,radii[r],h,m,fill,selection)){
                printf("FAIL frame=%lu density=%d radius=%g mesh=%d hit=%d fill=%d case=%d\n",frames[f],d,radii[r],m,h,fill,selection);
                return 1;
            }
    puts("008fc050_TEST PASS");
    return 0;
}
