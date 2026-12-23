// CODA_GetPlatformDefaults(CPLATFORMDESC* pPlatform) -- the API entry for SAL_GetPlatformDefaults (0x00C3E260)
// Leaf: _CODA_GetPlatformDefaults@4
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C33470, 14 bytes: `mov eax,[esp+4] ; push eax ; call ; pop ecx ; ret 4`.
// Name: GameCODA 2.10 SDK CODAApi.lib, ApiGlobal.obj _CODA_GetPlatformDefaults@4 has the same 14 bytes and the same call (one source).
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_SAL_GETPLATFORMDEFAULTS
#include "engine/CodaPlatformDesc.h"

extern "C" void __stdcall CODA_GetPlatformDefaults(CPLATFORMDESC* pPlatform)
{
    SAL_GetPlatformDefaults(pPlatform);
}
