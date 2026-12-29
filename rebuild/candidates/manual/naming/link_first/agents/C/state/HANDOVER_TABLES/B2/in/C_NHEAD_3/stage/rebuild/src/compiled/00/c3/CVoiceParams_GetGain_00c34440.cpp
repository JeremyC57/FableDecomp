// CQuadHolder::GetGain(const CSoundEventManager* manager) const -- the voice's gain through the channel's parameter block, then (for a positioned voice with a non-zero gain) scaled by the distance falloff and reduced by the second falloff times its amount
// Leaf: ?GetGain@CQuadHolder@@QBEMPBUCSoundEventManager@@@Z
// Naming (R1, 2026-12-24): the self was ?GetGain@CVoiceParams@@QBEMPBUCVoiceContext@@@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34440, 138 bytes, __fastcall `ret 4`, result in st0. Descriptive name (no PDB
//   covers this library): the catalog's `CDraw2DText_CalculateAlpha` is propagated. Twin of the pitch row 0x00C34410.
// Callees: CAudioParamBlock::GetGain(float value, unsigned short mask) 0x00C0B420 (agent431 model), the distance to the
//   manager's listener position (+8), CSoundPosition::GetDistance 0x00C20340 (it tail-calls the vector length 0x00C25970
//   and leaves the length in st0), CFloatPair::GetAttenuation 0x00C1BDA0 (landed) on the falloffs at +0x14 and +0x1C.
// Constants: 0.0f @ 0x0122DEDC, 1.0f @ 0x0122DED8.
// Shape: one `return value;` with the positioned branch overwriting value: VC7.1 keeps the parameter-block result
//   in st0 (`fst [esp+8]`, compared by `fld 0.0 ; fld st(1) ; fucompp`, popped by `fstp st0` on the positioned path)
//   and both paths share the epilogue; an early `return value` spills it (`fstp` + reload, two epilogues). The tail is
//   sequenced (`falloff`, then `scale = attenuation * value`, then `scale * falloff`): the one-expression product is
//   reassociated into two memory `fmul`s, retail has `fld attenuation ; fmul value ; fmulp`.
#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
#define FABLE_RETAIL_AMBIENT_GAIN_PASS33
#define FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_LIBPK_SOUND_RANGES_PASS33
#define FABLE_RETAIL_CFLOATPAIR_GETATTENUATION
#define FABLE_RETAIL_CSOUNDPOSITION_GETDISTANCE
#define FABLE_RETAIL_CQUADHOLDER_FADE_AMOUNT
#include "libpk/CSoundSystem.h"
#include "libpk/CSoundPosition.h"

float CQuadHolder::GetGain(const CSoundEventManager* manager) const
{
    float gain = m_userGain * m_baseGain;
    float value = manager->Owner->Params->GetGain(gain, Flags);
    if (value != 0.0f && m_mode) {
        float distance = Value.GetDistance(manager->ListenerPosition);
        float attenuation = Distance.GetAttenuation(distance);
        float falloff = 1.0f - Fade.GetAttenuation(distance) * FadeAmount;
        float scale = attenuation * value;
        value = scale * falloff;
    }
    return value;
}
