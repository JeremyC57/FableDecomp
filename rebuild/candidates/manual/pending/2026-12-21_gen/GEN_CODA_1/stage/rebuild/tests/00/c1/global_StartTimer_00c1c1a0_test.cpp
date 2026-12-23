// Behaviour test for 0x00C1C1A0 CreateCodaContext, linked against the row object: the calls in order, the 80 ms mixer frame, the window and the returned handle
#define FABLE_RETAIL_CODA_API
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "engine/CodaPlatformDesc.h"
#include "engine/CodaCaps.h"
#include "engine/CodaPositionApi.h"
#include <cstdio>
#include <cstring>
static int g_order = 0, g_context = 0; static unsigned int g_rate = 0; static void* g_window = 0; static bool g_ok = true, g_fail = false;
static void Call(int n) { g_order = g_order * 10 + n; }
extern "C" void FABLE_STDCALL CODA_HRTFFull() { Call(1); }
extern "C" void FABLE_STDCALL CODA_GetCaps(_CCAPS* caps) { Call(2); std::memset(caps, 0, sizeof(*caps)); caps->SWMixer.nSamplesPerSec = g_rate; }
extern "C" void FABLE_STDCALL CODA_GetPlatformDefaults(CPLATFORMDESC* platform)
{
    Call(3); g_ok = g_ok && platform->bDisableHWAcceleration == 1;
    platform->nSW2DVoices = 7; platform->nSW3DVoices = 9; platform->nSWMixFrameSamples = 1; platform->pGuid = 0; platform->hWnd = 0; platform->SWOutputDevice = C_OUTPUTDEV_DEFAULT;
}
extern "C" void FABLE_STDCALL CODA_DebugSetMessages(unsigned int messages) { Call(4); g_ok = g_ok && messages == 0; }
extern "C" CHANDLE FABLE_STDCALL CODA_Create(const _CRESOURCEDESC* resources, const CPLATFORMDESC* platform)
{
    Call(5); g_ok = g_ok && resources == 0 && platform->nSW2DVoices == 7 && platform->nSW3DVoices == 9 && platform->nSWMixFrameSamples == g_rate * 80 / 1000 && platform->hWnd == g_window;
    return g_fail ? 0 : &g_context;
}
CHANDLE __fastcall CreateCodaContext(void* hWnd, unsigned long);
int main()
{
    int window = 0; g_window = &window;
    const unsigned int rates[4] = { 0, 12, 44100, 48000 };
    for (int i = 0; i < 4; ++i) {
        g_rate = rates[i]; g_order = 0; g_fail = i == 1;
        if (CreateCodaContext(&window, 5) != (g_fail ? (void*)0 : (void*)&g_context) || g_order != 12345) g_ok = false;
    }
    std::printf(g_ok ? "00c1c1a0_TEST PASS\n" : "00c1c1a0_TEST FAIL\n");
    return g_ok ? 0 : 1;
}
