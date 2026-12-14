#ifndef FABLE_ENGINE_CENGINEPRIMITIVE2DMORPHEDANIMATINGMESH_H
#define FABLE_ENGINE_CENGINEPRIMITIVE2DMORPHEDANIMATINGMESH_H

#include "engine/CEnginePrimitive2DAnimatingMesh.h"
#include "engine/CEngineTextureMorph.h"
#include "fable_string.h"
#include "stlport/fable_map.h"

// Ego_r and FableWin name this class and its destructor. Retail uses the
// STLport vector and set sizes for the two fields following the 0x80-byte base.
class CEnginePrimitive2DMorphedAnimatingMesh : public CEnginePrimitive2DAnimatingMesh
{
public:
    std::vector<CEngineTextureMorph> TextureMorphs;
    std::set<CCharString> HiddenMaterialNames;
#ifdef FABLE_RETAIL_CLOTHING_MANNEQUIN_DRAW
    CEnginePrimitive2DMorphedAnimatingMesh(unsigned __int64, unsigned long, const std::vector<CEngineTextureMorph>&,
        const std::set<CCharString>&, const C3DAnimationBlendState&, const C2DBoxF&, const C3DBoundingSphere&,
        const C3DOrientationInterpolator&, EEngineInterpolationSet, unsigned char, CRGBColour);
#endif
    ~CEnginePrimitive2DMorphedAnimatingMesh();
};
FABLE_STATIC_ASSERT_AT(18, sizeof(CEnginePrimitive2DMorphedAnimatingMesh) == 0x98);
FABLE_STATIC_ASSERT_AT(19, offsetof(CEnginePrimitive2DMorphedAnimatingMesh, TextureMorphs) == 0x80);
FABLE_STATIC_ASSERT_AT(20, offsetof(CEnginePrimitive2DMorphedAnimatingMesh, HiddenMaterialNames) == 0x8c);
#endif

#if defined(FABLE_RETAIL_CLOTHING_PRIMITIVE_CTORS_PASS33) && !defined(FABLE_RETAIL_CLOTHING_PRIMITIVE_CTORS_DEFINED_PASS33)
#define FABLE_RETAIL_CLOTHING_PRIMITIVE_CTORS_DEFINED_PASS33
// The original clothing compiland emits both inline constructor definitions.
#pragma optimize("t",on)
inline CEnginePrimitive2DAnimatingMesh::CEnginePrimitive2DAnimatingMesh(
    unsigned __int64 uid, unsigned long mesh_index, const C3DAnimationBlendState& anim, const C2DBoxF& clip_box,
    const C3DBoundingSphere& bounding_sphere, const C3DOrientationInterpolator& orient, EEngineInterpolationSet interp_set,
    unsigned char alpha, CRGBColour tint_colour)
    : CEnginePrimitive(ENGINE_PRIMITIVE_2D_ANIMATING_MESH, uid, interp_set),
      ClipBox(clip_box), MeshIndex(mesh_index), Alpha(alpha), Orientation(orient),
      Anim(anim, anim), BoundingSphere(bounding_sphere), TintColour(tint_colour) {}
#pragma optimize("s",on)
inline CEnginePrimitive2DMorphedAnimatingMesh::CEnginePrimitive2DMorphedAnimatingMesh(
    unsigned __int64 uid, unsigned long mesh_index, const std::vector<CEngineTextureMorph>& texture_morphs,
    const std::set<CCharString>& hide_materials, const C3DAnimationBlendState& anim, const C2DBoxF& clip_box,
    const C3DBoundingSphere& bounding_sphere, const C3DOrientationInterpolator& orient,
    EEngineInterpolationSet interp_set, unsigned char alpha, CRGBColour tint_colour)
    : CEnginePrimitive2DAnimatingMesh(uid, mesh_index, anim, clip_box, bounding_sphere, orient, interp_set, alpha, tint_colour),
      TextureMorphs(texture_morphs), HiddenMaterialNames(hide_materials)
{
    Type = ENGINE_PRIMITIVE_2D_MORPHED_ANIMATING_MESH;
}

#endif
