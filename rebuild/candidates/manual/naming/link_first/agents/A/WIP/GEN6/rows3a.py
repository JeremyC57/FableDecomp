# rows3a.py: GEN_SDK_3, the platform rows on the shared headers
import os
os.chdir(os.environ['W']+'/rebuild/src/compiled')
def w(f,t):
    assert os.path.exists(f),f; open(f,'w',encoding='utf-8').write(t)
SDK='GameCODA 2.10 SDK CODAApi.lib'
w('00/c3/unattributed_InitDefaultDescriptor00c3e260_00c3e260.cpp',f'''// SAL_GetPlatformDefaults(CPLATFORMDESC* pPlatform) -- fill the platform description with the software voice counts and the mixer's frame size of g_SalCaps and four zero words
// Leaf: _SAL_GetPlatformDefaults
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3E260, length 45 bytes, plain `ret`.
// Name: {SDK}, SALApiWin32.obj _SAL_GetPlatformDefaults: the same stores from the same three members of g_SalCaps (one source).
//   Callers: CODA_GetPlatformDefaults 0x00C33470 and CSalPlatform::Create 0x00C3FD20, which use it when no description is given.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_SAL_GETPLATFORMDEFAULTS
#include "engine/CodaPlatformDesc.h"
#include "engine/CodaCaps.h"

extern "C" void __cdecl SAL_GetPlatformDefaults(CPLATFORMDESC* pPlatform)
{{
    pPlatform->nSW2DVoices = g_SalCaps.SW2DVoice.nVoices;
    pPlatform->nSW3DVoices = g_SalCaps.SW3DVoice.nVoices;
    pPlatform->nSWMixFrameSamples = g_SalCaps.SWMixer.nFrameSamples;
    pPlatform->bDisableHWAcceleration = 0;
    pPlatform->pGuid = 0;
    pPlatform->hWnd = 0;
    pPlatform->SWOutputDevice = C_OUTPUTDEV_DEFAULT;
}}
''')
w('00/c3/global_StdcallForward00c3e260_00c33470.cpp',f'''// CODA_GetPlatformDefaults(CPLATFORMDESC* pPlatform) -- the API entry for SAL_GetPlatformDefaults (0x00C3E260)
// Leaf: _CODA_GetPlatformDefaults@4
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C33470, 14 bytes: `mov eax,[esp+4] ; push eax ; call ; pop ecx ; ret 4`.
// Name: {SDK}, ApiGlobal.obj _CODA_GetPlatformDefaults@4 has the same 14 bytes and the same call (one source).
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_SAL_GETPLATFORMDEFAULTS
#include "engine/CodaPlatformDesc.h"

extern "C" void __stdcall CODA_GetPlatformDefaults(CPLATFORMDESC* pPlatform)
{{
    SAL_GetPlatformDefaults(pPlatform);
}}
''')
w('00/c3/global_AudioSystemCreate_00c334d0.cpp',f'''// CODA_Create(const CRESOURCEDESC* pResources, const CPLATFORMDESC* pPlatform) -- create the library's context; returns it, or 0 when that fails
// Leaf: _CODA_Create@8
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C334D0, 32 bytes, __stdcall `ret 8`. Its caller is 0x00C1C1A0.
// Name: {SDK}, ApiGlobal.obj _CODA_Create@8 has the same 32 bytes and the same call and variable (one source): CCodaContext::Create 0x00C3DFD0 on CODA 0x0143BB58.
// Shape: `ok ? &CODA : 0` is `neg al ; sbb eax,eax ; and eax,offset CODA`.
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#include "engine/CCodaContext.h"

extern "C" CCodaContext* __stdcall CODA_Create(const CRESOURCEDESC* pResources, const CPLATFORMDESC* pPlatform)
{{
    return CODA.Create(pResources, pPlatform) ? &CODA : 0;
}}
''')
w('00/c3/E2_E2_00c333e0.cpp',f'''// CODA_DebugSetMessages(int) -- empty in the release library
// Leaf: _CODA_DebugSetMessages@4
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C333E0, 3 bytes: `ret 4`. Its caller is 0x00C1C1A0, which passes 0 before it creates the library.
// Name: {SDK}, ApiGlobal.obj _CODA_DebugSetMessages@4 (3 bytes, the same place among the functions of that object); one source.
extern "C" void __stdcall CODA_DebugSetMessages(int)
{{
}}
''')
w('00/c3/CAnimationEnvironment_InitializeWithDefaults_00c3ec30.cpp',f'''// CSalPlatform::CreateHw(const CRESOURCEDESC* pResources, const CPLATFORMDESC* pPlatform) -- create the OpenAL hardware layer and let it fill in its capabilities; false when it cannot be created
// Leaf: ?CreateHw@CSalPlatform@@AAE_NPBU_CRESOURCEDESC@@PBUCPLATFORMDESC@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3EC30, 79 bytes, thiscall `ret 8`. Its caller is CSalPlatform::Create 0x00C3FD20.
// Name: {SDK}, SalPlatform.obj ?CreateHw@CSalPlatform@@AAEH...: the same members, object and virtual calls. The library in the
//   game returns a bool (`xor al,al` / `mov al,1`), like its CreateSw 0x00C3F9D0 (one source).
// Callees: slot 1 (Create) and slot 3 (SetCaps) of the hardware layer, g_OpenAL 0x0143BDB0. The first call goes through m_pHw, whose value
//   the compiler knows, so the class table is read at g_OpenAL's own address.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALPLATFORM_CREATE
#define FABLE_RETAIL_CSALHW_VIRTUALS
#define FABLE_RETAIL_CSALOPENAL_CREATE_VOICE
#include "engine/CodaPlatformDesc.h"
#include "engine/CSalPlatform.h"
#include "engine/CSalOpenAL.h"

bool CSalPlatform::CreateHw(const CRESOURCEDESC* pResources, const CPLATFORMDESC* pPlatform)
{{
    m_nHwVoicesPlaying = 0;
    m_pHw = &g_OpenAL;
    if (m_pHw->Create(pResources, pPlatform) < 0) {{
        m_pHw = 0;
        return false;
    }}
    m_pHw->SetCaps();
    return true;
}}
''')
w('00/c3/CUnknownSystem1D8_Init_00c3fd20.cpp',f'''// CSalPlatform::Create(const CRESOURCEDESC* pResources, const CPLATFORMDESC* pPlatform) -- take the given or the default description, read the timer, create the output configuration, the hardware and the software layer, and clear the capabilities of a layer that is absent
// Leaf: ?Create@CSalPlatform@@QAEHPBU_CRESOURCEDESC@@PBUCPLATFORMDESC@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3FD20, 581 bytes (`ret 8`); called by CSalContext::Create 0x00C4D340 right after the platform is
//   constructed (0x00C3E520).
// Name: {SDK}, SalPlatform.obj ?Create@CSalPlatform@@QAEHPBU_CRESOURCEDESC@@PBUCPLATFORMDESC@@@Z, called from the same place (one source).
// Callees: SAL_GetPlatformDefaults 0x00C3E260, GetForegroundWindow (USER32), QueryPerformanceFrequency / QueryPerformanceCounter (KERNEL32),
//   __alldiv 0x00F3FC50, CodaMalloc 0x00C3C360, CreateHw 0x00C3EC30 and CreateSw 0x00C3F9D0.
// Shape: each absent layer is wiped with intrinsic memsets of the 0x18-byte voice records: every memset expansion materialises its own zero
//   value (xor ecx / xor edx) apart from the function-wide int zero in ebx, and the scheduler interleaves the two expansions. Statement order
//   (the int stores before or after the memsets) fixes where the ebx stores land.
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
{{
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
    if (m_pOutputConfig && !m_pOutputConfig->Create(platform.pGuid, (HWND__*)platform.hWnd, false)) {{
        delete m_pOutputConfig;
        m_pOutputConfig = 0;
    }}
    bool ok = false;
    if (!platform.bDisableHWAcceleration)
        ok = CreateHw(pResources, &platform);
    if (platform.bDisableHWAcceleration || !ok) {{
        g_SalCaps.nHWAllVoices = 0;
        g_SalCaps.nHWFreeVoices = 0;
        g_SalCaps.ffSystem &= ~0x10;
        memset(&g_SalCaps.HW2DVoice, 0, sizeof(g_SalCaps.HW2DVoice));
        memset(&g_SalCaps.HW3DVoice, 0, sizeof(g_SalCaps.HW3DVoice));
        g_SalCaps.nHWReverbs = 0;
    }}
    ok = CreateSw(pResources, &platform);
    if (!ok) {{
        g_SalCaps.ffSystem &= ~0x20;
        g_SalCaps.nSWAllVoices = 0;
        g_SalCaps.nSWFreeVoices = 0;
        memset(&g_SalCaps.SW2DVoice, 0, sizeof(g_SalCaps.SW2DVoice));
        memset(&g_SalCaps.SW3DVoice, 0, sizeof(g_SalCaps.SW3DVoice));
        memset(&g_SalCaps.SWMixer, 0, sizeof(g_SalCaps.SWMixer));
    }}
    if (m_pHw != 0 || m_pOutputStream != 0)
        ok = true;
    return ok ? 0 : -9;
}}
''')
w('00/c4/global_CreateMasterObject00c4d340_00c4d340.cpp',f'''// CSalContext::Create(const CRESOURCEDESC* pResources, const CPLATFORMDESC* pPlatform, CSalPlatform** ppPlatform) -- allocate and create the platform object; on success set the headroom, on failure restore the default capabilities and delete it
// Leaf: ?Create@CSalContext@@SAHPBU_CRESOURCEDESC@@PBUCPLATFORMDESC@@PAPAVCSalPlatform@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4D340, 245 bytes, EH-framed (the allocation; unwind funclet 0x012160A0 calls
//   ??3CCodaObjectBase@@SAXPAX@Z 0x00C33100). Its caller is CCodaContext::Create 0x00C3DFD0, under the same name.
// Name: {SDK}, SalContext.obj ?Create@CSalContext@@SAHPBU_CRESOURCEDESC@@PBUCPLATFORMDESC@@PAPAVCSalPlatform@@@Z: the same calls and
//   variables in the same order (one source). The game's library deletes the platform when its Create fails, the SDK's does not.
// Callees: CodaMalloc 0x00C3C360, CSalPlatform::CSalPlatform 0x00C3E520, CSalPlatform::Create 0x00C3FD20.
// Data: g_pSal 0x0143BC2C, g_SalCaps 0x0139C988, SAL_DefaultCaps 0x012B5AD8.
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#define FABLE_RETAIL_CSALCONTEXT_VTABLE
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALPLATFORM_CREATE
#define FABLE_RETAIL_CSALPLATFORM_SETHEADROOM
#define FABLE_RETAIL_CSALHW_VIRTUALS
#define FABLE_RETAIL_CSALHW_ALL_SLOTS
#define FABLE_RETAIL_CSALOPENAL_CREATE_VOICE
#define FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS
#define FABLE_RETAIL_SAL_DEFAULTCAPS
#include "engine/CSalPlatform.h"
#include "engine/CodaCaps.h"

int CSalContext::Create(const CRESOURCEDESC* pResources, const CPLATFORMDESC* pPlatform, CSalPlatform** ppPlatform)
{{
    CSalPlatform* platform = new CSalPlatform;
    if (!platform)
        return -5;
    g_pSal = platform;
    int result = platform->Create(pResources, pPlatform);
    if (result == 0) {{
        *ppPlatform = platform;
        platform->SetHeadroom(1);
    }} else {{
        g_SalCaps = SAL_DefaultCaps;
        delete platform;
    }}
    return result;
}}
''')
