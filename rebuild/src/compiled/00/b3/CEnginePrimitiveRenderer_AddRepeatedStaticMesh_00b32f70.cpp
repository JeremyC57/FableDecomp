// CEnginePrimitiveRenderer::AddRepeatedStaticMesh(const CAddMeshDesc& desc) -- create a repeated static mesh through the renderer's manager and return its handle
// Leaf: ?AddRepeatedStaticMesh@CEnginePrimitiveRenderer@@QAE?AVCEnginePrimitiveHandle@@ABUCAddMeshDesc@NEnginePrimitiveManagerRepeatedStaticMeshes@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B32F70, length 28 bytes (__fastcall, hidden result pointer).
// Name: Ego_r.pdb and FableWin.pdb; the catalog label GFPredicateAnd<...> is propagated. The twin for z sprites is 0x00B32FF0.
// Callee: CEnginePrimitiveManagerRepeatedStaticMeshes::AddRepeatedStaticMesh 0x00B9AB30 on RepeatedStaticMeshManager (+0x290, hidden result, desc).
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_MEMBERS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_UPDATEREPEATED
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_ADDREPEATED
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDSTATICMESHES_REPEATEDMESH_DECLS
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CEnginePrimitiveRenderer.h"
#include "engine/CEnginePrimitiveManagerRepeatedStaticMeshes.h"

CEnginePrimitiveHandle CEnginePrimitiveRenderer::AddRepeatedStaticMesh(const NEnginePrimitiveManagerRepeatedStaticMeshes::CAddMeshDesc& desc)
{
    return RepeatedStaticMeshManager->AddRepeatedStaticMesh(desc);
}
