// Leaf: ??0CEnginePrimitive2DMorphedAnimatingMesh@@QAE@_KKABV?$vector@VCEngineTextureMorph@@V?$allocator@VCEngineTextureMorph@@@std@@@std@@ABV?$set@VCCharString@@U?$less@VCCharString@@@std@@V?$allocator@VCCharString@@@3@@2@ABVC3DAnimationBlendState@@ABVC2DBoxF@@ABVC3DBoundingSphere@@ABVC3DOrientationInterpolator@@W4EEngineInterpolationSet@@EVCRGBColour@@@Z
// Flags: /Gr /Os
#define FABLE_RETAIL_SPEECH_SET_DTOR26
#define FABLE_RETAIL_STLP_TREE_ERASE_NOINLINE
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_GENERATED_SPECIALS_PASS23
#define FABLE_RETAIL_C2DBOXF_COPY
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_TYPED_DATA
#define FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_GENERATED_COPY_PASS23
#define FABLE_RETAIL_CRGBCOLOUR_CURSOR_COPY_INLINE_PASS22
#define FABLE_RETAIL_CLOTHING_INTERPOLATOR_STATE_CTOR_PASS33
#define FABLE_RETAIL_DRAW_TYPED_ANIMATION
#define FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR
#define FABLE_RETAIL_STLP_SET_COPY
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_IMPLICIT_DTOR
#define FABLE_RETAIL_CLOTHING_MANNEQUIN_DRAW
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_PARTICLE_GROUP_DESTRUCTOR_PASS29
#pragma optimize("t",on)
#include "engine/C3DAnimationInterpolator.h"
#pragma optimize("s",on)
#include "engine/CEnginePrimitiveEnums.h"
#include "engine/CEnginePrimitive2DMorphedAnimatingMesh.h"
#pragma optimize("t",on)
namespace std {
typedef _Rb_tree<CCharString,CCharString,_Identity<CCharString>,less<CCharString>,allocator<CCharString> > NameTree;
template<> inline NameTree::~_Rb_tree(){clear();}
template<> inline set<CCharString>::~set() {}
}
#pragma optimize("s",on)
#define FABLE_RETAIL_CLOTHING_PRIMITIVE_CTORS_PASS33
#include "engine/CEnginePrimitive2DMorphedAnimatingMesh.h"
#include <new>
namespace {
// Fidelity: scaffolding, not retail. The placement construction preserves the selectable
// inline definition in this standalone owner, following the base constructor owner.
#pragma inline_depth(0)
template<class Mesh> void EmitMorphedAnimatingMeshConstructor(void* where, const std::vector<CEngineTextureMorph>& morphs, const std::set<CCharString>& hidden,
        const C3DAnimationBlendState& animation, const C2DBoxF& box, const C3DBoundingSphere& sphere,
        const C3DOrientationInterpolator& orientation, CRGBColour tint) {
    new (where) Mesh(0, 0, morphs, hidden, animation, box, sphere, orientation, (EEngineInterpolationSet)0, 0, tint);
}
template void EmitMorphedAnimatingMeshConstructor<CEnginePrimitive2DMorphedAnimatingMesh>(void* where, const std::vector<CEngineTextureMorph>& morphs, const std::set<CCharString>& hidden,
        const C3DAnimationBlendState& animation, const C2DBoxF& box, const C3DBoundingSphere& sphere,
        const C3DOrientationInterpolator& orientation, CRGBColour tint);
#pragma inline_depth()
}
