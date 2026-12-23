// CEnginePrimitiveManagerRepeatedStaticMeshes::AddRepeatedStaticMesh(const CAddMeshDesc&) -- allocate a repeated static mesh primitive, adopt it into a temporary handle, fill it from the description, mark it non-persistent unless the description asks for persistence, add it to the scene and return a counted copy of the handle
// Leaf: ?AddRepeatedStaticMesh@CEnginePrimitiveManagerRepeatedStaticMeshes@@QAE?AVCEnginePrimitiveHandle@@ABUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B9AB30, length 256 bytes (`ret 8`: hidden result + the description).
// Callees: operator new @ 0x00BFEA1A, CEngineInternalPrimitiveBase::CEngineInternalPrimitiveBase(0x2a, 8) @ 0x00B8FF00, the
// primitive-handle base CBaseClass ctor/dtor @ 0x0099A2D0 / 0x0099A2E0, UpdateRepeatedStaticMesh(const CEnginePrimitiveHandle&,
// const CAddMeshDesc&) @ 0x00B991D0, CEngineScene::AddPrimitive(CEngineInternalPrimitiveBase*, unsigned long) @ 0x00B94D30.
// Vtables: 0x012A3F4C CEngineInternalPrimitiveRepeatedStaticMesh, 0x0122F598 the primitive handle.
// Classes: shared headers only, on the define set of the landed CEnginePrimitiveManagerStaticMeshesBase::AddStaticMesh 0x00BA0FC0.
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_SETDATA_FORCEINLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH        // the occlusion base constructor and SetNonPersistent of the shared bases
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE_RESETOCCLUSIONINFO
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEREPEATEDSTATICMESH
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEREPEATEDSTATICMESH_BOUNDS
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDSTATICMESHES
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDSTATICMESHES_REPEATEDMESH_DECLS
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGER_SUBPRIMITIVE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CEngineInternalPrimitiveRepeatedStaticMesh.h"
#include "engine/CEnginePrimitiveManagerRepeatedStaticMeshes.h"
class CEngineScene { public:                                       // kept from the landed row: the self spelling of 0x00B94D30
    void AddPrimitive(CEngineInternalPrimitiveBase* primitive, unsigned long flags);
};
namespace NEnginePrimitiveManagerRepeatedStaticMeshes {
struct CAddMeshDesc {
    unsigned char _pad[0x58];
    bool          Persistent;                       // +0x58
};
}
inline CEngineInternalPrimitiveRepeatedStaticMesh::CEngineInternalPrimitiveRepeatedStaticMesh() : CEngineInternalPrimitiveOcclusionBase(0x2a, 8) { }

CEnginePrimitiveHandle CEnginePrimitiveManagerRepeatedStaticMeshes::AddRepeatedStaticMesh(const NEnginePrimitiveManagerRepeatedStaticMeshes::CAddMeshDesc& desc)
{
    CEngineInternalPrimitiveRepeatedStaticMesh* primitive = new CEngineInternalPrimitiveRepeatedStaticMesh;
    CEnginePrimitiveHandle handle;
    handle.SetData(primitive);
    UpdateRepeatedStaticMesh(handle, desc);
    primitive->SetNonPersistent(!desc.Persistent);
    SceneList[1]->AddPrimitive(primitive, 1);
    return handle;
}
