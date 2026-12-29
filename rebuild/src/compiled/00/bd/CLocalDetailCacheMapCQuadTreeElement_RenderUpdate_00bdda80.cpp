// Leaf: ?RenderUpdate@CQuadTreeElement@CLocalDetailCacheMap@@QAEXMABVCEngineCamera@@K@Z
// CLocalDetailCacheMap::CQuadTreeElement::RenderUpdate(float lodDistance, const CEngineCamera& camera, unsigned long clipFlags) -- if the element needs a render update and its bounding sphere is inside the (video-option adjusted) fade distance and not clipped, render-update its object-cache groups with the near/far sphere distances and recurse into the four children
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BDDA80, length 269 bytes, `ret 0xc`.
// Callees: CEngineLocalDetailGenerator::ModifyFadeDistanceForVideoOptions(unsigned long, float) 0x00B597E0 (global
// 0x01436E88), CEngineCamera::ClipSphere(const C3DVector&, float, unsigned long*) 0x00B30480,
// CObjectCacheGroupCollection::RenderUpdate 0x00BDD930, itself for the children.
// Layout: Ego_r.pdb CQuadTreeElement (the landed 0x00BDE020 model): ObjectCacheGroupCollections +0x04, Children[4]
// +0x08, BoundingSphere +0x18 (radius +0x24), MaxFadeDistance +0x2c, PrimitiveTypeMask +0x30, RenderUpdateNeeded
// +0x48 bit 1; CEngineCamera position +0x54.
// Shape: the camera distance is the vector length taken into a DOUBLE local and narrowed (`double length =
// delta.GetLength(); float distance = (float)length;`): retail keeps the root on the FPU (`fstp st(2) ; fstp st(0) ;
// fst [slot]`); a float local stores and reloads it.
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_SUBOBJECTS
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_LOADSTATICCONTENTS
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_RENDERUPDATE
#include "stlport/fable_containers.h"
#include "engine/CLocalDetailCacheMap.h"

#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINECAMERA_POSITION
#define FABLE_RETAIL_CENGINECAMERA_CLIPSPHERE_FLAGS
#include "engine/CEngineCamera.h"
#define FABLE_RETAIL_CENGINELOCALDETAILGENERATOR_MODIFYFADEDISTANCE
#include "engine/CEngineLocalDetailGenerator.h"
namespace NEngineInternal { extern CEngineLocalDetailGenerator* GPLocalDetailGenerator; }   // 0x01436E88 (Ego_r, FableWin and Ego_d publics)

void CLocalDetailCacheMap::CQuadTreeElement::RenderUpdate(float lodDistance, const CEngineCamera& camera, unsigned long clipFlags)
{
    if (!RenderUpdateNeeded)
        return;
    C3DVector cameraPosition = camera.PeekCameraPos();
    C3DVector delta = BoundingSphere.Center - cameraPosition;
    double length = delta.GetMagnitude();
    float distance = (float)length;
    float nearDistance = distance - BoundingSphere.Radius;
    if (NEngineInternal::GPLocalDetailGenerator->ModifyFadeDistanceForVideoOptions(PrimitiveTypeMask, MaxFadeDistance) < nearDistance)
        return;
    camera.ClipSphere(BoundingSphere.Center, BoundingSphere.Radius, &clipFlags);
    if (clipFlags & 0x40)
        return;
    nearDistance = distance - BoundingSphere.Radius;
    float farDistance = distance + BoundingSphere.Radius;
    for (CObjectCacheGroupCollection* group = ObjectCacheGroupCollections; group; group = group->Next)
        group->RenderUpdate(camera, nearDistance, farDistance, clipFlags, lodDistance);
    for (int i = 0; i < 4; ++i)
        if (Children[i])
            Children[i]->RenderUpdate(lodDistance, camera, clipFlags);
}
