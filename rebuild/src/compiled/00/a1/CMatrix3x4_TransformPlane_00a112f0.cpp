// Leaf: ?TransformPlane@CMatrix3x4@@QBEXAAVCPlane@@@Z
#define FABLE_RETAIL_CPLANE_NORMAL_DISTANCE
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMPOINT_LTR
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMPLANE
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMPLANE_SAVED_NORMAL
#define FABLE_RETAIL_CPLANE_ACCESSORS
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMVECTOR
#include "engine/CMatrix3x4.h"
// Fidelity: scaffolding, not retail. This instantiation emits the shared inline for the separate retail COMDAT.
// The original CPhysicsMeshObject::GetNavigationLevelVolumes TU independently emits the same member.
namespace {
template<void (CMatrix3x4::*Member)(CPlane&) const>
class TransformPlaneReference {
public:
    static void (CMatrix3x4::*Reference())(CPlane&) const { return Member; }
};
template class TransformPlaneReference<&CMatrix3x4::TransformPlane>;
}