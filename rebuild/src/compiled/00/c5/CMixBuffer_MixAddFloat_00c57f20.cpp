// CSalMixer::MixFrame -- adds 128 float samples
// Leaf: ?MixFrame@CSalMixer@@UAEXPBMPAH@Z
// Name: one source, the GameCODA SDK 2.10 (CODAApi.lib, class CSalMixer); the class table 0x012B8F38 holds this function in slot 8.
// Naming (kit C_SALTABS_1): the self was ?MixAddFloat@CMixBuffer@@UAEXPBMPAJ@Z.
// Retail-asm: 0x00C57F31 `fld dword ptr [ecx+eax] ; fstp dword ptr [esp+10h] ; fld dword ptr [esp+10h] ; fistp dword ptr [esp+0Ch]` -- libpk's inline-assembly float-to-long helper inlined per sample: the value is homed in a dead argument slot (the helper's by-value parameter) and reloaded for a bare dword fistp into another; VC7.1 C++ `(long)x` calls __ftol2, /QIfist emits `fistp qword` and /arch:SSE2 cvttss2si (rasm1), so the fld/fistp pair is the original's inline asm (same helper as landed 0x00C6B240 FtoL / 0x00C6BAE0).
// Helper (2026-11-05 asm migration): the bare `fld` / `fistp dword` block is libpk's FtoL in the shared libpk/FtoL.h (byte-matching
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C57F20, 53 bytes (+ int3 padding), thiscall `ret 8`; slot 8 of the
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#include "rebuild_abi.h"
#include "engine/CSalMixer.h"
#include "libpk/FtoL.h"

void CSalMixer::MixFrame(const float* pInput, int* pOutput)
{
    for (int i = 0; i < 128; ++i)
        pOutput[i] += FtoL(pInput[i]);
}
