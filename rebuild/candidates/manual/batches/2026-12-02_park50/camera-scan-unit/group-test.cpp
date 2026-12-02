// End-to-end invocation of the five reconstructed retail methods and the existing point flattener.
#include <math.h>
#include <stdio.h>
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CGAMECAMERAMANAGER_CAMTOOLS_TYPED
#define FABLE_RETAIL_CGAMECAMERAMANAGER_WORLD
#define FABLE_RETAIL_CGAMECAMERAMANAGER_WORLD_CTOR_PASS30
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CPHYSICSCOLLISIONPOINTSOBJECT_POINTS
#define FABLE_RETAIL_CPHYSICSFORCEMODELBASE_MESH_CALLER_PASS30
#define FABLE_RETAIL_CPHYSICSMESHOBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_GETPOSITION_INLINE
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_STANDARDTHINGS
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REMOVE_IF_NOINLINE
#define FABLE_RETAIL_STLP_NOT1
#define FABLE_RETAIL_STLP_REMOVE_COPY_IF
#include "engine/CPhysicsMesh.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/NCameraModes_CPhysicsForceModelBase.h"
#include "engine/CMeshIntersectionData.h"
#include <string.h>
extern const float DELTA_NOTIONAL_ZERO=0.0001f;
extern const double TWO_PI=(double)6.2831855f;
static unsigned long frame;
long FABLE_FASTCALL CWorld::GetFrame() {return (long)frame;}
extern const C3DVector UnitSet[4] = {
    C3DVector(0,0,0), C3DVector(1,0,0), C3DVector(0,1,0), C3DVector(0,0,1)
};
static int thing_count, mask, point_count, queries, predicates, meshes_built, scans, gathers, failures;
static C3DVector origin;
static int hit_mesh, ray_calls, traced[16], mesh_queries;
union ThingImage { double align; unsigned char data[sizeof(CThing)]; };
union PhysicsImage { double align; unsigned char data[sizeof(CTCPhysicsBase)]; };
static ThingImage things[4];
static PhysicsImage physics[4];
CPhysicsMeshObject CTCPhysicsBase::GetPhysicsMeshObject() const
{
    int i=0;
    while(i<4 && (const void*)this!=physics[i].data) ++i;
    if(i==4) { ++failures; i=0; }
    ++mesh_queries;
    CPhysicsMeshObject result;
    float id=(float)i;
    memcpy((unsigned char*)&result+0x38,&id,4);
    return result;
}
bool CPhysicsMeshObject::GetPointIntersectionFromTo(const C3DVector& from,const C3DVector& to,CMeshIntersectionData& hit) const
{
    float value; memcpy(&value,(const unsigned char*)this+0x38,4);
    int id=(int)value;
    if(ray_calls>=16 || from.X!=origin.X || from.Y!=origin.Y || from.Z!=origin.Z) {++failures; return false;}
    traced[ray_calls++]=id;
    if(id!=hit_mesh) return false;
    hit.IntersectionPosition=origin+C3DVector(2+id,4,-1);
    return true;
}
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CPhysicsMeshObject::~CPhysicsMeshObject() {}
CGameCameraManager::CGameCameraManager(const CWorld& world) : World(world) {}
namespace NCameraModes {
CBase::~CBase() {}
class EvasionOwner : public CBase {
public:
    void Update() {}
    EMode GetModeType() const { return (EMode)0; }
};
void CTools::GetStandardThings(std::list<const CThing*>& out, const C3DVector& pos, float radius) const
{
    ++queries;
    if (radius != 50 || pos.X != origin.X || pos.Y != origin.Y || pos.Z != origin.Z) ++failures;
    for (int i=0; i<thing_count; ++i) out.push_back((CThing*)things[i].data);
}
bool CGetThingsWithCollisionMesh::operator()(const CThing*) const
{
    return (mask & (1 << predicates++)) != 0;
}
CPhysicsCollisionPointsObject::CPhysicsCollisionPointsObject(long density, float start, float delta,
                                                           long r, long g, long b)
    : ScanDensity(density),StartTheta(start),DeltaTheta(delta),DebugGraphicsRed(r),DebugGraphicsGreen(g),DebugGraphicsBlue(b) {}
CPhysicsForceModelBase::CPhysicsForceModelBase(CBase& owner, const CGameCameraManager& camera, CPhysicsState& state)
    : LinkedState(state),Things(16,.25f,.5f,0,0,0),Themes(16,0,.25f,0,0,0),Ground(16,0,.25f,0,0,0),
      TriggerFrame(-200),Owner(owner),CameraManager(camera) {
        std::pair<float,std::list<C3DVector> > band;
        band.first=.25f;
        Things.SmartPointList.push_back(band);
      }
void CPhysicsForceModelBase::FrameUpdate() {}
void CPhysicsForceModelBase::Reset() {}
class ScanFixture : public CPhysicsForceModelBase {
public:
    ScanFixture(CBase& owner, const CGameCameraManager& camera, CPhysicsState& state)
        : CPhysicsForceModelBase(owner,camera,state) {}

    C3DVector DoThingEvasion(){return CPhysicsForceModelBase::DoThingEvasion();}
    C3DVector DoThemeEvasion(){return C3DVector(0,0,0);}
    C3DVector DoGroundEvasion(){return C3DVector(0,0,0);}
    C3DVector DoCreatureEvasion(){return C3DVector(0,0,0);}
    C3DVector DoAttractToPoint(){return C3DVector(0,0,0);}
    C3DVector DoVelocityDamping(){return C3DVector(0,0,0);}
};
}
namespace std {
typedef list<const CThing*> ThingList;
template void ThingList::remove_if(unary_negate<NCameraModes::CGetThingsWithCollisionMesh>);
}
using namespace NCameraModes;
static int run_case(int where,int phase)
{
        frame=2*phase; origin=C3DVector(float(where),2.5f-where,-3);
        queries=predicates=ray_calls=failures=mesh_queries=0;
        CWorld world; EvasionOwner owner; CGameCameraManager camera(world); CPhysicsState state;
        state.Position=origin; ScanFixture model(owner,camera,state);
        C3DVector result=model.DoThingEvasion();
        int k,got[4],n=0,kept=0;bool hit=false;
        for(int i=0;i<thing_count;++i) if(mask&(1<<i)) {
            ++kept;
            if(!hit) { got[n++]=i; if(i==hit_mesh)hit=true; }
        }
        if(failures || mesh_queries!=kept || queries!=1 || predicates!=thing_count || ray_calls!=n) return 1;
        for(k=0;k<n;++k) if(traced[k]!=got[k]) return 2;
        double angle=double(frame)*TWO_PI/16;
        double x=hit?2+hit_mesh:50*sin(angle),y=hit?4:50*cos(angle),z=hit?-1:50*cos(.25*TWO_PI);
        double f[4];for(k=0;k<4;++k){
            double dx=x-(k==1?.1:0),dy=y-(k==2?.1:0),dz=z-(k==3?.1:0);
            f[k]=5/sqrt(dx*dx+dy*dy+dz*dz);
        }
        const float actual[]={result.X,result.Y,result.Z};
        for(k=0;k<3;++k) if(fabs(actual[k]-10*(f[k+1]-f[0]))>.0001) return 3;
    return 0;
}
int main()
{

    for(int j=0;j<4;++j) {
        CTCPhysicsBase* p=(CTCPhysicsBase*)physics[j].data;
        memcpy(things[j].data+0x60,&p,4);
    }
    int cases=0;
    for(int where=0;where<3;++where) for(int phase=0;phase<8;++phase)
    for(thing_count=0;thing_count<=4;++thing_count) for(mask=0;mask<(1<<thing_count);++mask)
    for(hit_mesh=-1;hit_mesh<thing_count;++hit_mesh) {
        int result=run_case(where,phase); if(result) return result;
        ++cases;
    }
    printf("Camera integration PASS %d scenarios\n",cases);
    return 0;
}
