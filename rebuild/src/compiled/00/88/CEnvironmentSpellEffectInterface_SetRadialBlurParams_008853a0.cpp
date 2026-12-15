// CEnvironmentSpellEffectInterface::SetRadialBlurParams(float strength, float a, float radius, float b, float c, float d, bool e) -- forward to the vector overload with the two floats splat into 12-byte temporaries
// Leaf: ?SetRadialBlurParams@CEnvironmentSpellEffectInterface@@QAEXMMMMMM_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008853A0, length 84 bytes.
// Name (plan 3 kit S2_04): both overloads take their Ego_r / FableWin spellings, ?SetRadialBlurParams@CEnvironmentSpellEffectInterface@@QAEXMMMMMM_N@Z
//   (this row) and ?SetRadialBlurParams@CEnvironmentSpellEffectInterface@@QAEXABVC3DVector@@M0MMM_N@Z (0x00885070); the shared C3DVector replaces
//   the row's local stand-in.
// Callees: the vector overload @ 0x00885070 (on `this`, ecx passed straight through: the strength vector by address, a, the radius vector by address, b, c, d, e).
// Shape: a 0x18-byte frame holding the two temporaries (the radius splat at the bottom, the strength splat above it), built as dword copies of the argument
// slots, then the seven pushes last-first; `add esp,18h ; ret 1Ch`.
#include "engine/C3DVector.h"

class CEnvironmentSpellEffectInterface { public:
    void SetRadialBlurParams(const C3DVector& strength, float a, const C3DVector& radius, float b, float c, float d, bool e);   // 0x00885070
    void SetRadialBlurParams(float strength, float a, float radius, float b, float c, float d, bool e);
};

void CEnvironmentSpellEffectInterface::SetRadialBlurParams(float strength, float a, float radius, float b, float c, float d, bool e)
{
    SetRadialBlurParams(C3DVector(strength, strength, strength), a, C3DVector(radius, radius, radius), b, c, d, e);
}