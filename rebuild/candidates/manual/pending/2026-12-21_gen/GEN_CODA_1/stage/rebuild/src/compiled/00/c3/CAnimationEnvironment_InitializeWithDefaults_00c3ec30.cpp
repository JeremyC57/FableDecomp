// CSalPlatform::CreateHw(const CRESOURCEDESC* pResources, const CPLATFORMDESC* pPlatform) -- create the OpenAL hardware layer and let it fill in its capabilities; false when it cannot be created
// Leaf: ?CreateHw@CSalPlatform@@AAE_NPBU_CRESOURCEDESC@@PBUCPLATFORMDESC@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3EC30, 79 bytes, thiscall `ret 8`. Its caller is CSalPlatform::Create 0x00C3FD20.
// Name: GameCODA 2.10 SDK CODAApi.lib, SalPlatform.obj ?CreateHw@CSalPlatform@@AAEH...: the same members, object and virtual calls. The library in the
//   game returns a bool (`xor al,al` / `mov al,1`), like its CreateSw 0x00C3F9D0 (one source).
// Callees: slot 1 (Create) and slot 3 (SetCaps) of the hardware layer, g_OpenAL 0x0143BDB0. The first call goes through m_pHw, whose value
//   the compiler knows, so the class table is read at g_OpenAL's own address.
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALPLATFORM_CREATE
#define FABLE_RETAIL_CSALHW_VIRTUALS
#define FABLE_RETAIL_CSALOPENAL_CREATE_VOICE
#include "engine/CodaPlatformDesc.h"
#include "engine/CSalPlatform.h"
#include "engine/CSalOpenAL.h"

bool CSalPlatform::CreateHw(const CRESOURCEDESC* pResources, const CPLATFORMDESC* pPlatform)
{
    m_nHwVoicesPlaying = 0;
    m_pHw = &g_OpenAL;
    if (m_pHw->Create(pResources, pPlatform) < 0) {
        m_pHw = 0;
        return false;
    }
    m_pHw->SetCaps();
    return true;
}
