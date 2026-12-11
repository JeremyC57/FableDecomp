#ifndef FABLE_ENGINE_CSHADOWCLIPVOLUME_H
#define FABLE_ENGINE_CSHADOWCLIPVOLUME_H
// CShadowClipVolume (chunk 727): Ego_r.pdb class, 0x98 bytes -- ClipPlanes[8] +0x00, ClipPlaneCount +0x80, BoundingSphere +0x84,
// ClipToSphere +0x94 (struct_layouts_egor.tsv; retail agrees: 0x00B4CE20 / 0x00B4BCC0 write +0x80 / +0x94 of the volumes at
// CEngineShadowRenderer +0x11C / +0x1B4). Reset / AddPlane / SetSphere: FableWin ?Reset@CShadowClipVolume@@QAEXXZ,
// ?AddPlane@CShadowClipVolume@@QAEXABVCPlane@@@Z, ?SetSphere@CShadowClipVolume@@QAEXABVC3DBoundingSphere@@@Z, inline in retail
// (0x00B4BF59: count 0 and the flag cleared; 0x00B4C07B: the plane copied to ClipPlanes[count], then count + 1; 0x00B4C510: the
// sphere copied, then the flag set).
#include <stddef.h>
#include "rebuild_abi.h"
#include "engine/CPlane.h"
#ifndef FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#endif
#include "engine/C3DBoundingSphere.h"
#ifdef FABLE_RETAIL_CSHADOWCLIPVOLUME_CLIPBOUNDINGBOX
#include "engine/C3DBoundingBox.h"   // needs FABLE_RETAIL_C3DBOUNDINGBOX
#endif
class C3DBoundingBox;
class CShadowClipVolume {
public:
#ifdef FABLE_RETAIL_CSHADOWCLIPVOLUME_CTOR
    // Retail opt-in (Codex pass 24): FableWin donor 0x02D748E0, expanded
    // in the shadow-renderer construction at 0x00B50382.
    CShadowClipVolume() : ClipPlaneCount(0), ClipToSphere(false) { }
#endif
    CPlane            ClipPlanes[8];                                     // +0x00
    long              ClipPlaneCount;                                    // +0x80
    C3DBoundingSphere BoundingSphere;                                    // +0x84
    bool              ClipToSphere;                                      // +0x94

#ifdef FABLE_RETAIL_PASS22_STATIC_MESH_RENDER
// Original Ego_r/FableWin TPI and module916 call sites; private evidence in00ba115c.
 bool ClipSphere(const C3DVector&,float)const;
#endif
    void Reset()
    {
        ClipPlaneCount = 0;
        ClipToSphere = false;
    }
    void AddPlane(const CPlane& plane)
    {
        ClipPlanes[ClipPlaneCount] = plane;
        ClipPlaneCount++;
    }
    void SetSphere(const C3DBoundingSphere& sphere)
    {
        BoundingSphere = sphere;
        ClipToSphere = true;
    }
#ifdef FABLE_RETAIL_CSHADOWCLIPVOLUME_CLIPSPHERE
    // Retail opt-in (wfA6b, row 0x00BA6240 CEnginePrimitiveManagerStaticMeshesBase::RenderPrimitiveToShadowBuffer): FableWin.pdb
    // ?ClipSphere@CShadowClipVolume@@QBE_NABVC3DVector@@M@Z (0x02E1C2E0, 68i/201b; no retail out-of-line copy: expanded at 0x00BA635B..
    // 0x00BA63F0). Same sense as ClipBoundingBox (true = inside the volume): the bounding-sphere range test, then every plane.
    FABLE_FORCEINLINE bool ClipSphere(const C3DVector& centre, float radius) const
    {
        if (ClipToSphere) {
            C3DVector offset = centre - BoundingSphere.Center;
            float range = BoundingSphere.Radius + radius;
            if (offset.Dot(offset) > range * range)
                return false;
        }
        for (long i = 0; i < ClipPlaneCount; ++i) {
            if (centre.Dot(ClipPlanes[i].Normal) - radius > ClipPlanes[i].Distance)
                return false;
        }
        return true;
    }
#endif
#ifdef FABLE_RETAIL_CSHADOWCLIPVOLUME_CLIPBOUNDINGBOX
    // Retail opt-in (chunk 2028, row 0x00B9A4A0 CEnginePrimitiveManagerRepeatedStaticMeshes::RenderPrimitive): Ego_r.pdb / FableWin.pdb
    // ?ClipBoundingBox@CShadowClipVolume@@QBE_NABVC3DBoundingBox@@@Z, inline: expanded at 0x00B9A743..0x00B9A946 while this TU keeps an
    // unreferenced out-of-line copy (landed 0x00B9C2E0, whose body this is). C3DBoundingBox::CalcShortestDistanceToPointSquared (the
    // hand-SSE kernel, engine/C3DBoundingBoxSSE.h) is defined by the including row. FABLE_FORCEINLINE: the c2 inline score at the
    // row's site is 534 v the threshold 74 (plain inline leaves it called), and the TU's out-of-line copy has no caller.
    FABLE_FORCEINLINE bool ClipBoundingBox(const C3DBoundingBox& box) const
    {
#if defined(FABLE_RETAIL_CSHADOWCLIPVOLUME_ORIGINAL_BOX_TEST_PASS32)
        if (ClipToSphere) {
            if (box.CalcShortestDistanceToPointSquared(BoundingSphere.Center) > GFSqr(BoundingSphere.Radius))
                return false;
        }
        const C3DVector& lower = box.PeekMinCoord();
        const C3DVector& upper = box.PeekMaxCoord();
        for (long i = 0; i < ClipPlaneCount; ++i) {
            const CPlane& plane = ClipPlanes[i];
            C3DVector normal(ClipPlanes[i].GetNormal());
            float nx = normal.X, ny = normal.Y, nz = normal.Z;
            float x = nx > 0.0f ? lower.X : upper.X;
            float y = ny > 0.0f ? lower.Y : upper.Y;
            float z = nz > 0.0f ? lower.Z : upper.Z;
            if (x * nx + y * ny + z * nz > plane.Distance)
                return false;
        }
#else
        if (ClipToSphere) {
            if (box.CalcShortestDistanceToPointSquared(BoundingSphere.Center) > BoundingSphere.Radius * BoundingSphere.Radius)
                return false;
        }
        for (long i = 0; i < ClipPlaneCount; ++i) {
            const CPlane& plane = ClipPlanes[i];
            float nx = plane.Normal.X, ny = plane.Normal.Y, nz = plane.Normal.Z;
            float x = nx > 0.0f ? box.PeekMinCoord().X : box.PeekMaxCoord().X;
            float y = ny > 0.0f ? box.PeekMinCoord().Y : box.PeekMaxCoord().Y;
            float z = nz > 0.0f ? box.PeekMinCoord().Z : box.PeekMaxCoord().Z;
            if (x * nx + y * ny + z * nz > plane.Distance)
                return false;
        }
#endif
        return true;
    }
#endif
};
FABLE_STATIC_ASSERT_AT(66, sizeof(CShadowClipVolume) == 0x98);
FABLE_STATIC_ASSERT_AT(67, offsetof(CShadowClipVolume, ClipPlaneCount) == 0x80);
FABLE_STATIC_ASSERT_AT(68, offsetof(CShadowClipVolume, ClipToSphere) == 0x94);
#endif // FABLE_ENGINE_CSHADOWCLIPVOLUME_H
