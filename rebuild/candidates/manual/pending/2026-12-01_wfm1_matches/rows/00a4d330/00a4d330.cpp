// 00a4d330 C3DAnimation2::CalcLocalBoneTransformation
// Leaf: ?CalcLocalBoneTransformation@C3DAnimation2@@QBEXAAVC3DKeyframe@@KM@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_ANIMATION_KEYFRAME_TRACKS_PASS30
#define FABLE_RETAIL_ANIMATION_KEYFRAME_FIX_POSITION_PASS30
#define FABLE_RETAIL_C3DANIMATION2_CALCLOCALBONE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_C3DANIMATION2
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL
#define FABLE_RETAIL_C3DANIMATION2_CALCLOCAL
#define FABLE_RETAIL_C3DANIMATION2_CONVERTTIME_BODY
#define FABLE_RETAIL_C3DANIMATION2_CALCLOCALRELATIVE
#define FABLE_RETAIL_C3DANIMATIONSEQUENCEDATA_INTERPOLATE
#define FABLE_RETAIL_CQUATERNION_SLERP
#define FABLE_RETAIL_C4DVECTOR_ASSIGN3D
#define FABLE_RETAIL_C3DKEYFRAME_SETPOSITION
#include "engine/C3DKeyframe.h"
#include "engine/C3DAnimation2.h"

void C3DAnimation2::CalcLocalBoneTransformation(C3DKeyframe& dest, unsigned long bone_index, float t) const
{
    long frame;
    float fraction;
    ConvertTimeToFrames(t, frame, fraction);
    GetKeyframeInterpolateFixPos(bone_index, dest, frame, fraction);
}
