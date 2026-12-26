// CEngineInternalPrimitiveRepeatedStaticMesh::IsInsideFrustum(const CEngineCamera& camera, bool ignoreFrustum) -- false when the bounding box is farther from the
//   camera than the draw distance times the renderer's factor for repeated meshes; else the box against the four side planes, unless the caller ignores the frustum
// Leaf: ?IsInsideFrustum@CEngineInternalPrimitiveRepeatedStaticMesh@@UAE_NABVCEngineCamera@@_N@Z
// Retail-asm: 0x00B99BE5..0x00B99C2F `movss xmm0,[ecx+8] ; movhps xmm0,[ecx] ; ... ; maxps xmm2,xmm0 ; minps xmm2,xmm1 ; subps xmm2,xmm3 ; mulps xmm2,xmm2 ; shufps xmm2,xmm2,0B0h ; addps xmm2,xmm3 ; shufps xmm2,xmm2,3 ; addss xmm2,xmm3 ; movss [esp+0Ch],xmm2` -- C3DBoundingBox::CalcShortestDistanceToPointSquared's hand SSE kernel behind GEnableSIMD 0x013D2880 (the box and point pointers spilled to [esp+8] / the dead camera slot [esp+30h] and reloaded into ecx/edx because the asm names them), the same kernel as landed 0x00BF7DF0; the x87 branch is the C++ fallback.
// Helper: the retail inline-asm block is the shared engine/C3DBoundingBoxSSE.h (byte-matching path + FABLE_PORTABLE twin); the row has no asm of its own.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B99BB0, 475 bytes, `ret 8`, slot 20 of the class table 0x012A3F4C. Name: Ego_r.pdb and FableWin.pdb.
// Globals: NEngineInternal::GPPrimitiveRenderer 0x01436E80 (RepeatedMeshDrawDistanceFactor +0x88), GEnableSIMD 0x013D2880.
// Expanded: C3DBoundingBox::CalcShortestDistanceToPoint and ...Squared, CEngineCamera::ClipWorldSpaceBoundingBox (all three names in FableWin.pdb).
#include "fable_compiler.h"
#include "engine/C3DBoundingBoxSSE.h"
#include <math.h>
#pragma intrinsic(sqrt)
#define FABLE_RETAIL_CENGINECAMERADESC_STRUCT
#define FABLE_RETAIL_CENGINECAMERA_POSITION
#define FABLE_RETAIL_CENGINECAMERA_CLIPWORLDSPACEBOUNDINGBOX_BOX
#define FABLE_RETAIL_CPLANE_ACCESSORS
#define FABLE_RETAIL_C3DBOUNDINGBOX_PASS22_DISTANCE
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERERSHAREDDATA_RENDERSETTINGS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEREPEATEDSTATICMESH
#include "engine/CEnginePrimitiveRenderer.h"
#include "engine/CEngineInternalPrimitiveRepeatedStaticMesh.h"
#include "engine/CEngineCamera.h"

extern bool GEnableSIMD;                             // 0x013D2880
namespace NEngineInternal { extern CEnginePrimitiveRenderer* GPPrimitiveRenderer; }

FABLE_FORCEINLINE float C3DBoundingBox::CalcShortestDistanceToPointSquared(const C3DVector& point) const
{
    if (GEnableSIMD) {
        float result;
        GF_SSE_BOX_DISTANCE_SQUARED(this, point, result);
        return result;
    }
    C3DVector closest(point);
    if (closest.X < MinCoord.X)
        closest.X = MinCoord.X;
    else if (closest.X > MaxCoord.X)
        closest.X = MaxCoord.X;
    if (closest.Y < MinCoord.Y)
        closest.Y = MinCoord.Y;
    else if (closest.Y > MaxCoord.Y)
        closest.Y = MaxCoord.Y;
    if (closest.Z < MinCoord.Z)
        closest.Z = MinCoord.Z;
    else if (closest.Z > MaxCoord.Z)
        closest.Z = MaxCoord.Z;
    return (point - closest).GetSquaredMagnitude();
}
FABLE_FORCEINLINE float C3DBoundingBox::CalcShortestDistanceToPoint(const C3DVector& point) const
{
    return (float)sqrt(CalcShortestDistanceToPointSquared(point));
}

bool CEngineInternalPrimitiveRepeatedStaticMesh::IsInsideFrustum(const CEngineCamera& camera, bool ignoreFrustum)
{
    float maxDistance = NEngineInternal::GPPrimitiveRenderer->GetRepeatedMeshDrawDistanceFactor() * FadeDistance.MaxDrawDistance;

    if (BoundingBox.CalcShortestDistanceToPoint(camera.PeekCameraPos()) > maxDistance)
        return false;
    if (ignoreFrustum)
        return true;
    return camera.ClipWorldSpaceBoundingBox(BoundingBox);
}
