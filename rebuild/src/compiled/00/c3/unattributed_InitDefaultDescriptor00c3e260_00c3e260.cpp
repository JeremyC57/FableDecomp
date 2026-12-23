// SAL_GetPlatformDefaults(CPLATFORMDESC* pPlatform) -- fill the platform description with the software voice counts and the mixer's frame size of g_SalCaps and four zero words
// Leaf: _SAL_GetPlatformDefaults
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3E260, length 45 bytes, plain `ret`.
// Name: GameCODA 2.10 SDK CODAApi.lib, SALApiWin32.obj _SAL_GetPlatformDefaults: the same stores from the same three members of g_SalCaps (one source).
//   Callers: CODA_GetPlatformDefaults 0x00C33470 and CSalPlatform::Create 0x00C3FD20, which use it when no description is given.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_SAL_GETPLATFORMDEFAULTS
#include "engine/CodaPlatformDesc.h"
#include "engine/CodaCaps.h"

extern "C" void __cdecl SAL_GetPlatformDefaults(CPLATFORMDESC* pPlatform)
{
    pPlatform->nSW2DVoices = g_SalCaps.SW2DVoice.nVoices;
    pPlatform->nSW3DVoices = g_SalCaps.SW3DVoice.nVoices;
    pPlatform->nSWMixFrameSamples = g_SalCaps.SWMixer.nFrameSamples;
    pPlatform->bDisableHWAcceleration = 0;
    pPlatform->pGuid = 0;
    pPlatform->hWnd = 0;
    pPlatform->SWOutputDevice = C_OUTPUTDEV_DEFAULT;
}
