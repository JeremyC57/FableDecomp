// CEngineInternalPrimitiveStaticMesh::PeekRenderInfoMeshBase() const: vftable slot of CEngineInternalPrimitiveStaticMesh (retail RTTI); returns &RenderInfo (+0xA0).
// Leaf: ?PeekRenderInfoMeshBase@CEngineInternalPrimitiveStaticMesh@@UBEPBVCEngineRenderInfoMeshBase@@XZ
// Naming (PLAN5 agent A, E3): was a stand-in member (?M@C_00ba80e0@@QAEPAUSub_00ba80e0@@XZ) on a local model; now the member declared in
// engine/CEngineInternalPrimitiveStaticMesh.h (retail opt-in, the define prefix of the landed 0x00BA6FF0).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH
#include "engine/CEngineInternalPrimitiveStaticMesh.h"

const CEngineRenderInfoMeshBase* CEngineInternalPrimitiveStaticMesh::PeekRenderInfoMeshBase() const
{
    return &RenderInfo;
}
