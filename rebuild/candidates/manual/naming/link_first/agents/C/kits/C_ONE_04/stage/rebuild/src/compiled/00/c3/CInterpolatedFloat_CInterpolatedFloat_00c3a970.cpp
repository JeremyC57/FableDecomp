// CInterpolatedFloat::CInterpolatedFloat(float target, float time) -- constructor of a smoothed scalar (optionally angle-wrapped): not an angle, reset to 0, then aim at `target` over `time`
// Leaf: ??0CInterpolatedFloat@@QAE@MM@Z
// Retail: Fable.exe @ 0x00C3A970, 37 bytes (`ret 8`, returns `this`).
// Callees: CInterpolatedFloat::Reset(float) 0x00C0B510 (manifest "Matrix_SetIdentityRotation" is
//          propagated: it wraps the value into [-pi, pi] when the +0x30 angle flag is set, then
//          writes it to the current/target words +0x00/+0x04/+0x1C and zeroes the rates),
//          CInterpolatedFloat::SetTarget(float, float) 0x00C3A950 (forwards (target, 0, time) to
//          0x00C0B570).
// Label: the manifest's "CTCTavernGameSpotTheAddition::QuitMidGame" is propagated. The only caller is
// the constructor at 0x00C39130 (manifest "CTCTavernGameSpotTheAddition_Constructor") building this
// object as its member at +0x138 with (0, 0); the class name is descriptive.
// Shape: the init-list flag store sits between the hoisted `push 0` (Reset's 0.0f argument) and the
//        call; both float parameters are forwarded as dwords.
#define FABLE_RETAIL_RAMPED_PARAM_SET_TARGET_PASS29
#define FABLE_RETAIL_CRAMPEDPARAM_DEFAULT_CTOR      // clears the angle flag at +0x30 before the body
#include "libpk/CFader.h"

struct CInterpolatedFloat : CRampedParam {   // the 0x34-byte ramped value, no members of its own
    CInterpolatedFloat(float target, float time);
    void SetTarget(float target, float time);   // 0x00C3A950
};

CInterpolatedFloat::CInterpolatedFloat(float target, float time)
{
    SetImmediate(0.0f);
    SetTarget(target, time);
}