// CSalOpenAL::OpenDevice(const char* name) -- open the named device and remember the name; false on any failure
// Leaf: ?OpenDevice@CSalOpenAL@@AAE_NPBD@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C55AA0.
// Name: GameCODA SDK 2.10 CODAApi.lib SalOpenAL.obj ?OpenDevice@CSalOpenAL@@AAE_NPBD@Z (82 bytes, the same callees).
// Naming (GEN5, 2026-12-22, kit GEN_SDK_5): the self was ?OpenDevice@CAudioContext@@QAE_NPBD@Z.
#define FABLE_RETAIL_CSALOPENAL_LOAD_DLL
#define FABLE_RETAIL_CSALOPENAL_DEVICE_API
#include "engine/CSalOpenAL.h"

bool CSalOpenAL::OpenDevice(const char* name)
{
    if (!m_pOpenDevice)
        m_pOpenDevice = (void* (__cdecl*)(const char*))::GetProcAddress(m_hModule, "alcOpenDevice");
    if (!m_pOpenDevice)
        return false;
    m_pDevice = m_pOpenDevice(name);
    if (!m_pDevice)
        return false;
    m_strDevice = name;
    return true;
}
