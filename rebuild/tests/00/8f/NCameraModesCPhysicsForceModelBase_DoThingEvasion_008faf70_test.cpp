// Exercise the production virtual method with actual engine layouts and STLport lists.
#include <math.h>
#include <stdio.h>
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS
#define FABLE_RETAIL_STLP_REMOVE_COPY_IF
#define FABLE_RETAIL_STLP_NOT1
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_LIST_REMOVE_IF_NOINLINE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_GETPOSITION_INLINE
#define FABLE_RETAIL_CGAMECAMERAMANAGER_WORLD
#define FABLE_RETAIL_CGAMECAMERAMANAGER_CAMTOOLS_TYPED
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_STANDARDTHINGS
#define FABLE_RETAIL_CPHYSICSCOLLISIONPOINTSOBJECT_POINTS
#define FABLE_RETAIL_CPHYSICSFORCEMODELBASE_MESH_CALLER_PASS30
#define FABLE_RETAIL_CGAMECAMERAMANAGER_WORLD_CTOR_PASS30
#include "engine/NCameraModes_CPhysicsForceModelBase.h"
extern const C3DVector UnitSet[4] = {
    C3DVector(0,0,0), C3DVector(1,0,0), C3DVector(0,1,0), C3DVector(0,0,1)
};
static int thing_count, mask, point_count, queries, predicates, meshes_built, scans, gathers, failures;
static C3DVector origin;
static C3DVector point(int i)
{
    return origin + C3DVector(1.5f + i, -2.0f + i * .25f, 4.75f - i);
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
    for (int i=0; i<thing_count; ++i) out.push_back(0);
}
bool CGetThingsWithCollisionMesh::operator()(const CThing*) const
{
    return (mask & (1 << predicates++)) != 0;
}
const CPhysicsMeshObject CGetMeshObject::operator()(const CThing*) const
{
    ++meshes_built;
    return CPhysicsMeshObject();
}
template<> void CPhysicsForceModelBase::UpdateScan(CPhysicsCollisionPointsObject& points, std::list<CPhysicsMeshObject>& meshes,
        const C3DVector& position, long mode, float radius)
{
    ++scans;
    if (mode != 1 || radius != 50 || (int)meshes.size() != meshes_built ||
        position.X != origin.X || position.Y != origin.Y || position.Z != origin.Z) ++failures;
}
void CPhysicsCollisionPointsObject::GetPointsList()
{
    if (scans != 1) ++failures;
    ++gathers;
    for (int i=0; i<point_count; ++i) Points.push_back(point(i));
}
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

    C3DVector DoThingEvasion(){return CPhysicsForceModelBase::DoThingEvasion();}
    C3DVector DoThemeEvasion(){return C3DVector(0,0,0);}
    C3DVector DoGroundEvasion(){return C3DVector(0,0,0);}
    C3DVector DoCreatureEvasion(){return C3DVector(0,0,0);}
    C3DVector DoAttractToPoint(){return C3DVector(0,0,0);}
    C3DVector DoVelocityDamping(){return C3DVector(0,0,0);}
};
}
namespace std {
template<class Input, class Output, class Op>
Output FABLE_FASTCALL transform(Input first, Input end, Output out, Op op)
{
    while (first != end) *out++ = op(*first++);
    return out;
}
typedef list<const CThing*> ThingList;
typedef back_insert_iterator<list<CPhysicsMeshObject> > MeshBack;
template MeshBack FABLE_FASTCALL transform(ThingList::iterator, ThingList::iterator, MeshBack, NCameraModes::CGetMeshObject);
template void ThingList::remove_if(unary_negate<NCameraModes::CGetThingsWithCollisionMesh>);
// These two dependencies are independently linked and tested as their own retail owners.
template<> _List_base<const CThing*,allocator<const CThing*> >::~_List_base()
{
    clear();
    _M_node.deallocate(_M_node._M_data,1);
}
template<> void _List_base<CPhysicsMeshObject,allocator<CPhysicsMeshObject> >::clear()
{
    _List_node<CPhysicsMeshObject>* node=(_List_node<CPhysicsMeshObject>*)_M_node._M_data->_M_next;
    while (node!=_M_node._M_data) {
        _List_node<CPhysicsMeshObject>* next=(_List_node<CPhysicsMeshObject>*)node->_M_next;
        node->_M_data.~CPhysicsMeshObject();
        _M_node.deallocate(node,1);
        node=next;
    }
    _M_node._M_data->_M_prev=_M_node._M_data->_M_next=_M_node._M_data;
}
}
int main()
{
    using namespace NCameraModes;
    // Use both fixture collaborators directly so VC7.1 emits the specialization bodies.
    { std::list<const CThing*> things; things.push_back(0); }
    { std::list<CPhysicsMeshObject> meshes; meshes.clear(); }
    const C3DVector origins[]={C3DVector(0,0,0),C3DVector(5,-3,8),C3DVector(-.5f,7,.25f)};
    int cases=0;
    for(int loc=0;loc<3;++loc) for(thing_count=0;thing_count<=5;++thing_count)
    for(mask=0;mask<(1<<thing_count);++mask) for(point_count=0;point_count<=7;++point_count) {
        queries=predicates=meshes_built=scans=gathers=failures=0;
        CWorld world; EvasionOwner owner; CGameCameraManager camera(world); CPhysicsState state;
        state.Position=origin=origins[loc]; ScanFixture model(owner,camera,state);
        C3DVector result=model.DoThingEvasion();
        double potentials[4]={0,0,0,0};
        for(int p=0;p<point_count;++p) for(int k=0;k<4;++k) {
            C3DVector sample=point(p);
            double x=origin.X-sample.X+(k==1?.1:0);
            double y=origin.Y-sample.Y+(k==2?.1:0);
            double z=origin.Z-sample.Z+(k==3?.1:0);
            potentials[k]+=5.0/sqrt(x*x+y*y+z*z);
        }
        const float actual[]={result.X,result.Y,result.Z};
        for(int j=0;j<3;++j) if(fabs(actual[j]-10*(potentials[j+1]-potentials[0]))>0.0001) return 1;
        int kept=0;
        for(int i=0;i<thing_count;++i) if(mask & (1<<i)) ++kept;
        if(failures || predicates!=thing_count || kept!=meshes_built || queries!=1 || scans!=1 || gathers!=1) return 2;
        ++cases;
    }
    printf("008faf70_TEST PASS %d cases\n",cases);
    return 0;
}
