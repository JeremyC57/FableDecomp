// CSalPlatform::Create(const CRESOURCEDESC* pResources, const CPLATFORMDESC* pPlatform) -- take the given or the default description, read the timer, create the output configuration, the hardware and the software layer, and clear the capabilities of a layer that is absent
// Leaf: ?Create@CSalPlatform@@QAEHPBU_CRESOURCEDESC@@PBUCPLATFORMDESC@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3FD20, 581 bytes (`ret 8`); called by CSalContext::Create 0x00C4D340 right after the platform is
//   constructed (0x00C3E520).
// Name: GameCODA 2.10 SDK CODAApi.lib, SalPlatform.obj ?Create@CSalPlatform@@QAEHPBU_CRESOURCEDESC@@PBUCPLATFORMDESC@@@Z, called from the same place (one source).
// Callees: SAL_GetPlatformDefaults 0x00C3E260, GetForegroundWindow (USER32), QueryPerformanceFrequency / QueryPerformanceCounter (KERNEL32),
//   __alldiv 0x00F3FC50, CodaMalloc 0x00C3C360, CreateHw 0x00C3EC30 and CreateSw 0x00C3F9D0.
// Shape: each absent layer is wiped with intrinsic memsets of the 0x18-byte voice records: every memset expansion materialises its own zero
//   value (xor ecx / xor edx) apart from the function-wide int zero in ebx, and the scheduler interleaves the two expansions. Statement order
//   (the int stores before or after the memsets) fixes where the ebx stores land.
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR        // the root class's deleting destructor in this unit is the one of 0x00C3C840
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALPLATFORM_CREATE
#define FABLE_RETAIL_SAL_GETPLATFORMDEFAULTS
#define FABLE_RETAIL_CSALOUTPUTCONFIG_DS
#include "engine/CodaPlatformDesc.h"
#include "engine/CSalPlatform.h"
#include "engine/CSalOutputConfig.h"
#include "engine/CodaCaps.h"
extern "C" __declspec(dllimport) HWND__* __stdcall GetForegroundWindow();
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(_LARGE_INTEGER* frequency);
extern "C" void* __cdecl memset(void* dest, int value, unsigned int count);
#pragma intrinsic(memset)

int CSalPlatform::Create(const CRESOURCEDESC* pResources, const CPLATFORMDESC* pPlatform)
{
    CPLATFORMDESC platform;
    if (pPlatform == 0)
        SAL_GetPlatformDefaults(&platform);
    else
        platform = *pPlatform;
    if (platform.hWnd == 0 || platform.hWnd == (void*)-1)
        platform.hWnd = GetForegroundWindow();
    m_pReverb = 0;
    if (!QueryPerformanceFrequency(reinterpret_cast<_LARGE_INTEGER*>(&g_SalCaps.RefTimeTicksPerSec)))
        return -24;
    m_rtFrameTime = g_SalCaps.RefTimeTicksPerSec / 44100;
    QueryPerformanceCounter(&timerStart);
    timerPerfStart = timerStart;
    m_pOutputConfig = new CSalOutputConfigDs;
    if (m_pOutputConfig && !m_pOutputConfig->Create(platform.pGuid, (HWND__*)platform.hWnd, false)) {
        delete m_pOutputConfig;
        m_pOutputConfig = 0;
    }
    bool ok = false;
    if (!platform.bDisableHWAcceleration)
        ok = CreateHw(pResources, &platform);
    if (platform.bDisableHWAcceleration || !ok) {
        g_SalCaps.nHWAllVoices = 0;
        g_SalCaps.nHWFreeVoices = 0;
        g_SalCaps.ffSystem &= ~0x10;
        memset(&g_SalCaps.HW2DVoice, 0, sizeof(g_SalCaps.HW2DVoice));
        memset(&g_SalCaps.HW3DVoice, 0, sizeof(g_SalCaps.HW3DVoice));
        g_SalCaps.nHWReverbs = 0;
    }
    ok = CreateSw(pResources, &platform);
    if (!ok) {
        g_SalCaps.ffSystem &= ~0x20;
        g_SalCaps.nSWAllVoices = 0;
        g_SalCaps.nSWFreeVoices = 0;
        memset(&g_SalCaps.SW2DVoice, 0, sizeof(g_SalCaps.SW2DVoice));
        memset(&g_SalCaps.SW3DVoice, 0, sizeof(g_SalCaps.SW3DVoice));
        memset(&g_SalCaps.SWMixer, 0, sizeof(g_SalCaps.SWMixer));
    }
    if (m_pHw != 0 || m_pOutputStream != 0)
        ok = true;
    return ok ? 0 : -9;
}
