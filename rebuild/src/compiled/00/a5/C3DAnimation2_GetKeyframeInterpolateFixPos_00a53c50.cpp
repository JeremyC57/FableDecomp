// C3DAnimation2::GetKeyframeInterpolateFixPos -- interpolate one sequence and override rigid bone position.
// Leaf: ?GetKeyframeInterpolateFixPos@C3DAnimation2@@ABEXKAAVC3DKeyframe@@KM@Z
// Flags: /O2 /Oy
#define FABLE_RETAIL_ANIMATION_KEYFRAME_FIX_POSITION_PASS30
#define FABLE_RETAIL_ANIMATION_KEYFRAME_TRACKS_PASS30
#define FABLE_RETAIL_C3DANIMATION2_CALCLOCALBONE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_C3DANIMATION2
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL
#define FABLE_RETAIL_C3DANIMATION2_CALCLOCAL
#define FABLE_RETAIL_C3DANIMATION2_CALCLOCALRELATIVE
#define FABLE_RETAIL_C3DANIMATIONSEQUENCEDATA_INTERPOLATE
#define FABLE_RETAIL_CQUATERNION_SLERP
#define FABLE_RETAIL_C4DVECTOR_ASSIGN3D
#define FABLE_RETAIL_C3DKEYFRAME_SETPOSITION
#include "engine/C3DKeyframe.h"
#include "engine/C3DAnimation2.h"


// Fidelity: scaffolding, not retail. A private inline member requires an explicit instantiation
// to emit the same pick-any body as the two landed callers at 00A4CEC0 and 00A4D330.
namespace {
typedef void (C3DAnimation2::*KeyframeMethod)(unsigned long, C3DKeyframe&, unsigned long, float) const;
template<KeyframeMethod Method> class CKeyframeMethodReference {
public:
    static KeyframeMethod Reference() { return Method; }
};
template class CKeyframeMethodReference<&C3DAnimation2::GetKeyframeInterpolateFixPos>;
}