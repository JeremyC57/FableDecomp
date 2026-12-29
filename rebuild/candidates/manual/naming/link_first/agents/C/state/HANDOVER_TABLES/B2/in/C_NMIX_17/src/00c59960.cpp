// CSalBaseVoice::PanToGains(float pan, float& left, float& right) -- linear stereo pan law for the software voices: pan > 0 attenuates the left gain to 1 - pan, pan <= 0 attenuates the right gain to 1 + pan; an output in mode 2 ignores the pan (both gains 1)
// Leaf: ?PanToGains@CSalBaseVoice@@KAXMAAM0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C59960, length 89 bytes (+ int3 padding); `ret` (__cdecl).
// Callee: CSalPlatform::GetOutputConfig 0x00C3EA60 on g_pSal (0x0143BC2C).
// Callers: 0x00C5CBA9 / 0x00C5CBD3 in 0x00C5CA60 (the voice's pan set-up), each gain then scaled by the volume.
// Name (GameCODA SDK 2.10, one source; libpk has no PDB): CODAApi.lib SalBaseVoice.obj ?PanToGains@CSalBaseVoice@@KAXMAAM0@Z, protected static; the caller 0x00C5CA60 has it already.
// Shape: `pan = 0.0f` for mode 2 lets VC7.1 thread that path straight into the `pan <= 0` arm with `fld 0.0`
// (the `0.0 + 1.0` is not folded); writing the `pan > 0` arm first keeps retail's block order (the `<=` spelling
// adds two bytes).
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALPLATFORM_GETOUTPUTCONFIG
#define FABLE_RETAIL_CSALSW2D_CALCPARAMS_PASS29
#include "engine/CSalPlatform.h"             // g_pSal 0x0143BC2C, GetOutputConfig 0x00C3EA60
#include "engine/CSalBaseVoice.h"

void FABLE_CDECL CSalBaseVoice::PanToGains(float pan, float& left, float& right)
{
    if (g_pSal->GetOutputConfig() == C_OUTPUT_MONO)
        pan = 0.0f;
    if (pan > 0.0f) {
        left = 1.0f - pan;
        right = 1.0f;
    } else {
        left = 1.0f;
        right = pan + 1.0f;
    }
}