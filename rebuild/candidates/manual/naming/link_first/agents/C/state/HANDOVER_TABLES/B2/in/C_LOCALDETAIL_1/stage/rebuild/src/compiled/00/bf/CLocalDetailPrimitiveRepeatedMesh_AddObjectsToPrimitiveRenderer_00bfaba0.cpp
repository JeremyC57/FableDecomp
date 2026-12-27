// CLocalDetailPrimitiveRepeatedMesh::AddObjectsToPrimitiveRenderer() -- the handle takes a new primitive made from a fresh description
// Leaf: ?AddObjectsToPrimitiveRenderer@CLocalDetailPrimitiveRepeatedMesh@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BFABA0, 205 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: SetupPrimitiveDesc 0x00BF9BC0, CEnginePrimitiveRenderer::AddRepeatedStaticMesh 0x00B32F70, CBaseClass::~CBaseClass 0x0099A2E0.
// Source: engine_local_detail_primitives.cpp 151-154 (FableWin.pdb).
// Inline-budget: /d2inlS100 is the smallest N that is equal: 99 gives 124 bytes, 100 gives 205 (/d2inlT needs 105).
//   The assignment of CEnginePrimitiveHandle is expanded in Fable.exe at 0x00BFABC8 to 0x00BFAC1A; at the default limit VC7.1 calls it.
// Flags: /d2inlS100
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_LOCAL_DETAIL_RENDER_PASS29
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_PASS22_REPEATED_MESH_CLIP_SIMD
#define FABLE_RETAIL_REPEATED_MESH_LOAD_PASS30
#define FABLE_RETAIL_CLOCALDETAILPRIMITIVEREPEATEDMESH_SETUPPRIMITIVEDESC
#define FABLE_RETAIL_CENGINEFADEDISTANCE_INLINE_CTOR
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_UPDATEREPEATED
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_ADDREPEATED
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#include "engine/CLocalDetailPrimitiveRepeatedMesh.h"
#include "engine/CEnginePrimitiveRenderer.h"

namespace NEngineInternal { extern CEnginePrimitiveRenderer* GPPrimitiveRenderer; }   // 0x01436E80

void CLocalDetailPrimitiveRepeatedMesh::AddObjectsToPrimitiveRenderer()
{
    PrimitiveHandle = NEngineInternal::GPPrimitiveRenderer->AddRepeatedStaticMesh(SetupPrimitiveDesc());
}
