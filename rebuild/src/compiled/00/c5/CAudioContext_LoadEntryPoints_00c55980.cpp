// CSalOpenAL::CheckDLL() -- is the loaded library an OpenAL library (alcOpenDevice), and does it resolve its al names through alGetProcAddress (alGenSources)
// Leaf: ?CheckDLL@CSalOpenAL@@AAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C55980.
// Name: GameCODA SDK 2.10 CODAApi.lib SalOpenAL.obj ?CheckDLL@CSalOpenAL@@AAE_NXZ (53 bytes, the same callees).
// Naming (GEN5, 2026-12-22, kit GEN_SDK_5): the self was ?LoadEntryPoints@CAudioContext@@QAE_NXZ.
#define FABLE_RETAIL_CSALOPENAL_LOAD_DLL
#define FABLE_RETAIL_CSALOPENAL_DEVICE_API
#include "engine/CSalOpenAL.h"

bool CSalOpenAL::CheckDLL()
{
    if (!::GetProcAddress(m_hModule, "alcOpenDevice"))
        return false;
    m_bRouter = ALGetProcAddress((unsigned char*)"alGenSources") != 0;
    return true;
}
