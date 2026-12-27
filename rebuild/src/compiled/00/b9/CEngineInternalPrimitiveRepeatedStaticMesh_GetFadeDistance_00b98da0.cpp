// CEngineInternalPrimitiveRepeatedStaticMesh::GetFadeDistance() const -- the two fade distances times the draw distance factor of repeated meshes
// Leaf: ?GetFadeDistance@CEngineInternalPrimitiveRepeatedStaticMesh@@UBE?AVCEngineFadeDistance@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B98DA0, 51 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: none. Slot 13 of the class table 0x012A3F4C. Global: NEngineInternal::GPPrimitiveRenderer 0x01436E80.
// Source: engine_primitive_manager_repeated_meshes.cpp 88-93 (FableWin.pdb).
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_CENGINEFADEDISTANCE_INLINE_CTOR
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEREPEATEDSTATICMESH
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERERSHAREDDATA_RENDERSETTINGS
#include "engine/CEngineInternalPrimitiveRepeatedStaticMesh.h"
#include "engine/CEngineFadeDistance.h"
#include "engine/CEnginePrimitiveRenderer.h"

namespace NEngineInternal { extern CEnginePrimitiveRenderer* GPPrimitiveRenderer; }   // 0x01436E80

CEngineFadeDistance CEngineInternalPrimitiveRepeatedStaticMesh::GetFadeDistance() const
{
    float factor = NEngineInternal::GPPrimitiveRenderer->GetRepeatedMeshDrawDistanceFactor();
    CEngineFadeDistance distance(FadeDistance.FadeBeginDistance * factor, FadeDistance.MaxDrawDistance * factor);
    return distance;
}
