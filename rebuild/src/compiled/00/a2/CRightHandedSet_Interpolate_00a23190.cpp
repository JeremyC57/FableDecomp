// CRightHandedSet::Interpolate -- interpolate a pair of bases, then return their orientation.
// Leaf: ?Interpolate@CRightHandedSet@@QBE?AV1@ABV1@M@Z
// Flags:
// Original lib_right_handed_set.obj also owns MakePerpendicular at 00A22E10.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_GROUPED_CROSS_PASS22
#define FABLE_RETAIL_GFFASTONEOVERSQRT_ORIGINAL_UNION
#define FABLE_RETAIL_C3DVECTOR_SQUARE_GROUPED_PASS23
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_CQUATERNION_PARTICLE_ADD_SHARED_SQUARE
#define FABLE_RETAIL_C3DVECTOR_INTERPOLATE
#define FABLE_RETAIL_C3DVECTOR_SUBTRACT_ASSIGN
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_SET
#define FABLE_RETAIL_CRIGHTHANDEDSET_PASS22_INTERPOLATE
#define FABLE_RETAIL_RIGHTHANDEDSET_INTERPOLATE_PASS30
#define FABLE_RETAIL_CQUATERNION_RHS_EARLY_PASS25
#define FABLE_RETAIL_CQUATERNION_TORIGHTHANDEDSET_FLOAT
#define FABLE_RETAIL_CQUATERNION_PARTICLE_UPDATE
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_SET_RHSET_INLINE
#include "engine/CRightHandedSet.h"
#include "engine/CQuaternion.h"

CRightHandedSet CRightHandedSet::Interpolate(const CRightHandedSet& rhset, float interp) const
{
    CRightHandedSet result;
    // Both native comparisons use the destination up axis, including the test against Forward.
    if (Up.Dot(rhset.Up) > 0.75f && Forward.Dot(rhset.Up) > 0.75f) {
        result.Up = Up.Interpolate(rhset.Up, interp);
        result.Forward = Forward.Interpolate(rhset.Forward, interp);
        result.MakePerpendicular();
    } else {
        CMatrix3x4 from_mat;
        from_mat.Set(*this, C3DVector(0, 0, 0));
        CQuaternion from_quat;
        from_quat.SetFromRotationMatrix(from_mat);
        CMatrix3x4 to_mat;
        to_mat.Set(rhset, C3DVector(0, 0, 0));
        CQuaternion to_quat;
        to_quat.SetFromRotationMatrix(to_mat);
        CQuaternion result_quat;
        result_quat.SetSlerp(from_quat, to_quat, interp);
        result_quat.ToRightHandedSet(result);
    }
    return result;
}