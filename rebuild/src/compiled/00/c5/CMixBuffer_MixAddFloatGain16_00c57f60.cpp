// CSalMixer::MixFrame -- adds 128 float samples, scaled by a gain of 1.15
// Leaf: ?MixFrame@CSalMixer@@UAEXPBMPAHG@Z
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, SalMixer.obj: MixFrame of CSalMixer); that library has three overloads, this argument list is read from Fable.exe. Slot 7 of the class table 0x012B8F38.
// Naming (kit C_SALTABS_1): the self was ?MixAddFloatGain16@CMixBuffer@@UAEXPBMPAJG@Z.
// Retail-asm: 0x00C57F90 `fld dword ptr [esp+14h] ; fmul dword ptr [ecx+eax] ; fstp dword ptr [esp+10h] ; fld dword ptr [esp+10h] ; fistp dword ptr [esp+0Ch]` -- libpk's inline-assembly float-to-long helper inlined per sample (the product homed in a dead argument slot and reloaded for a bare dword fistp); VC7.1 C++ `(long)x` calls __ftol2, /QIfist emits `fistp qword` and /arch:SSE2 cvttss2si (rasm1), so the fld/fistp pair is the original's inline asm (same helper as landed 0x00C6B240 FtoL).
// Helper (2026-11-05 asm migration): the bare `fld` / `fistp dword` block is libpk's FtoL in the shared libpk/FtoL.h (byte-matching
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C57F60, 88 bytes (+ int3 padding), thiscall `ret 0Ch`; slot 7 of the
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"
#include "libpk/FtoL.h"

void CSalMixer::MixFrame(const float* pInput, int* pOutput, unsigned short gain)
{
    float scale = gain * (1.0f / 32768.0f);
    for (int i = 0; i < 128; ++i)
        pOutput[i] += FtoL(scale * pInput[i]);
}
