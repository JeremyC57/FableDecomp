// CSalOpenAL::CreateAndMakeContext() -- create a context on the device and make it current
// Leaf: ?CreateAndMakeContext@CSalOpenAL@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C55B00.
// Name: GameCODA SDK 2.10 CODAApi.lib SalOpenAL.obj ?CreateAndMakeContext@CSalOpenAL@@AAE_NXZ (107 bytes, the same callees).
// Naming (GEN5, 2026-12-22, kit GEN_SDK_5): the self was ?CreateContext@CAudioContext@@QAE_NXZ.
#define FABLE_RETAIL_CSALOPENAL_LOAD_DLL
#define FABLE_RETAIL_CSALOPENAL_DEVICE_API
#include "engine/CSalOpenAL.h"

bool CSalOpenAL::CreateAndMakeContext()
{
    if (!m_pCreateContext)
        m_pCreateContext = (void* (__cdecl*)(void*, int*))::GetProcAddress(m_hModule, "alcCreateContext");
    if (!m_pMakeContextCurrent)
        m_pMakeContextCurrent = (unsigned char (__cdecl*)(void*))::GetProcAddress(m_hModule, "alcMakeContextCurrent");
    if (m_pCreateContext && m_pMakeContextCurrent) {
        m_pContext = m_pCreateContext(m_pDevice, 0);
        if (m_pContext) {
            m_pMakeContextCurrent(m_pContext);
            return true;
        }
    }
    return false;
}
