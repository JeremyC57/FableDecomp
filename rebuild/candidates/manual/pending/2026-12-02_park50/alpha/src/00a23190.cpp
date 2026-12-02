// CRightHandedSet::Interpolate -- interpolate a pair of bases, then return their orientation.
// Leaf: ?Interpolate@CRightHandedSet@@QBE?AV1@ABV1@M@Z
// Flags:
#define FABLE_RETAIL_C3DVECTOR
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

CRightHandedSet CRightHandedSet::Interpolate(const CRightHandedSet& to, float fraction) const
{
    CRightHandedSet result;
    // Both native comparisons use the destination up axis, including the test against Forward.
    if (Up.Dot(to.Up) > 0.75f && Forward.Dot(to.Up) > 0.75f) {
        result.Up = Up + (to.Up - Up) * fraction;
        result.Forward = Forward + (to.Forward - Forward) * fraction;
        result.MakePerpendicular();
    } else {
        CMatrix3x4 to_matrix, from_matrix;
        CQuaternion from_rotation, to_rotation, rotation;
        from_matrix.Set(*this, C3DVector(0, 0, 0));
        from_rotation.SetFromRotationMatrix(from_matrix);
        to_matrix.Set(to, C3DVector(0, 0, 0));
        to_rotation.SetFromRotationMatrix(to_matrix);
        rotation.SetSlerp(from_rotation, to_rotation, fraction);
        rotation.ToRightHandedSet(result);
    }
    return result;
}
