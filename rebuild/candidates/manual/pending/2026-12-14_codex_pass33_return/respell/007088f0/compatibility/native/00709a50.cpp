// Leaf: ??0CEnginePrimitiveMorphedAnimatingMesh@@QAE@_KKABV?$vector@VCEngineTextureMorph@@V?$allocator@VCEngineTextureMorph@@@std@@@std@@ABV?$set@VCCharString@@U?$less@VCCharString@@@std@@V?$allocator@VCCharString@@@3@@2@ABVC3DAnimationInterpolator@@ABVC3DPositionInterpolator@@ABVC3DOrientationInterpolator@@M_NEVCRGBColour@@MW4EEngineInterpolationSet@@ABVCEnginePrimitiveThemeChannelDesc@@@Z
#define FABLE_RETAIL_STLP_SET_COPY
#define FABLE_RETAIL_SPEECH_SET_DTOR26
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CRGBCOLOUR_CURSOR_COPY_INLINE_PASS22
#include "engine/EEnginePrimitiveType.h"
#include "engine/CRGBColour.h"
#include "engine/CIVCountedPointer.h"
class CEngineMeshEffect;
#include "engine/CEnginePrimitiveAnimatingMesh.h"

namespace std {
template<> vector<CEngineTextureMorph>::vector(const vector<CEngineTextureMorph>&);
template<> vector<CEngineTextureMorph>::~vector();
template<> set<CCharString>::~set();
}

CEnginePrimitiveMorphedAnimatingMesh::CEnginePrimitiveMorphedAnimatingMesh(
    unsigned __int64 id, unsigned long mesh, const std::vector<CEngineTextureMorph>& morphs,
    const std::set<CCharString>& hidden, const C3DAnimationInterpolator& anim,
    const C3DPositionInterpolator& pos, const C3DOrientationInterpolator& orientation,
    float size, bool lit, unsigned char alpha, CRGBColour tint, float fade, EEngineInterpolationSet interpolation,
    const CEnginePrimitiveThemeChannelDesc& theme)
    : CEnginePrimitiveAnimatingMesh(id, mesh, anim, pos, orientation, size, lit, alpha,
        tint, fade, interpolation, theme, true),
      TextureMorphs(morphs), TextureDecals(), HiddenMaterialNames(hidden)
{
    Type = ENGINE_PRIMITIVE_MORPHED_ANIMATING_MESH;
}
