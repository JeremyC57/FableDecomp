// Leaf: ?GetDummyObjectPositionAnimated@C3DMeshObject@@QBEXABVCCharString@@JABVC3DAnimationBlendState@@1MAAVC3DAnimationManager@@AAVC3DVector@@33_N@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_CCHARSTRING_GETLENGTH_IFELSE
#define FABLE_RETAIL_C3DVECTOR_SQUARE_GROUPED_PASS23
#define FABLE_RETAIL_GRAPHIC_DUMMY_PASS29
#define FABLE_RETAIL_C3DMESHOBJECT_DUMMY_PAIR_PASS24
#define FABLE_RETAIL_STLP_PASS22_LOWER_BOUND_COMPARE
#define FABLE_RETAIL_STLP_PASS22_LOWER_BOUND_BODY
#define FABLE_RETAIL_C3DMESHOBJECT_STATIC_DUMMY_PASS26
#define FABLE_RETAIL_CMATRIX3X4_BILLBOARD
#define FABLE_RETAIL_CMATRIX3X4_SETMULTIPLY
#define FABLE_RETAIL_CMATRIX3X4_SETMULTIPLY_PREMULTIPLY
#define FABLE_RETAIL_CMATRIX3X4_SETMULTIPLY_POSTMULTIPLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMVECTOR_SOURCE_DEST_INLINE
#define FABLE_RETAIL_C3DMESHSTATS_DUMMYOBJECTS
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMPOINT_ZYX_SUMS
#define FABLE_RETAIL_C3DMESHSTATS_ISANIMATED

#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_C3DVECTOR_SQUARE_ORIGINAL_FORMAL
#define FABLE_RETAIL_GFFASTONEOVERSQRT_ORIGINAL_UNION
#define FABLE_RETAIL_GFFASTONEOVERSQRT_HOST_BITS_PASS23

#define FABLE_RETAIL_MESH_DUMMY_INVERSE_STEP_PASS26
#include "fable_assert.h"
#include "engine/CCRC.h"
#include "engine/C3DVector.h"
#include "engine/C3DDummyObject.h"
#include "engine/C3DMeshStats.h"
#include "engine/C3DMeshObject.h"
#include "stlport/fable_algorithm.h"

void C3DMeshObject::GetDummyObjectPositionAnimated(const CCharString& name, long n, const C3DAnimationBlendState& from_anim,
    const C3DAnimationBlendState& to_anim, float interp, C3DAnimationManager& anim_manager, C3DVector& dummy_pos,
    C3DVector& dummy_direction, C3DVector& dummy_up, bool use_morph_scale) const
{
    FABLE_RETAIL_ASSERT(n < GetNoDummyObjects(name));
    FABLE_RETAIL_ASSERT(Mesh->IsAnimated());
    const std::pair<unsigned long, C3DDummyObject>* it = Mesh->FindDummyObjectsBegin(name.GetCRC());
    std::advance(it, n);
    C3DDummyObject dest;
    Mesh->GetDummyObjectPositionAnimated(it->second, dest, from_anim, to_anim, interp, anim_manager, use_morph_scale);
    dummy_pos = dest.GetPosition();
    PositionMatrix.TransformPoint(dummy_pos);
    CMatrix3x4 mat;
    mat.SetMultiply(dest.PeekTransform(), PositionMatrix);
    dummy_direction.Initialise(mat.E21, mat.E22, mat.E23);
    dummy_up.Initialise(mat.E31, mat.E32, mat.E33);
    dummy_direction.Normalise();
    dummy_up.Normalise();
}
