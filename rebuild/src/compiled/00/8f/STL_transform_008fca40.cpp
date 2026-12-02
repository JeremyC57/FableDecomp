// Leaf: ??$transform@U?$_List_iterator@PBVCThing@@U?$_Nonconst_traits@PBVCThing@@@std@@@std@@V?$back_insert_iterator@V?$list@VCPhysicsMeshObject@@V?$allocator@VCPhysicsMeshObject@@@std@@@std@@@2@VCGetMeshObject@NCameraModes@@@std@@YI?AV?$back_insert_iterator@V?$list@VCPhysicsMeshObject@@V?$allocator@VCPhysicsMeshObject@@@std@@@std@@@0@U?$_List_iterator@PBVCThing@@U?$_Nonconst_traits@PBVCThing@@@std@@@0@0V10@VCGetMeshObject@NCameraModes@@@Z
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_REMOVE_COPY_IF
#define FABLE_RETAIL_STLP_NOT1
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_CPHYSICSMESHOBJECT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CPHYSICSFORCEMODELBASE_MESH_CALLER_PASS30
#include "engine/CPhysicsMesh.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/NCameraModes_CPhysicsForceModelBase.h"
namespace NCameraModes {
inline const CPhysicsMeshObject CGetMeshObject::operator()(const CThing* thing) const
{
    return thing->GetPhysicsTC()->GetPhysicsMeshObject();
}
}
#define FABLE_RETAIL_STLP_TRANSFORM_PASS30
#include "stlport/fable_algorithm.h"
namespace std {
typedef list<const CThing*>::iterator ThingIterator;
typedef back_insert_iterator<list<CPhysicsMeshObject> > MeshInserter;
template MeshInserter FABLE_FASTCALL transform(ThingIterator, ThingIterator, MeshInserter, NCameraModes::CGetMeshObject);
}
