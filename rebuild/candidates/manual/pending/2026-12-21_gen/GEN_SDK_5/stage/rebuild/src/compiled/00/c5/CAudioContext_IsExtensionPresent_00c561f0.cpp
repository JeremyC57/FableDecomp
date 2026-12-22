// CSalOpenAL::IsExtensionPresent(const char* name) -- alIsExtensionPresent; false when it cannot be resolved
// Leaf: ?IsExtensionPresent@CSalOpenAL@@QAE_NPBD@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C561F0.
// Name: GameCODA SDK 2.10 CODAApi.lib SalOpenAL.obj ?IsExtensionPresent@CSalOpenAL@@QAE_NPBD@Z (86 bytes, the same callees).
// Naming (GEN5, 2026-12-22, kit GEN_SDK_5): the self was ?IsExtensionPresent@CAudioContext@@QAE_NPBD@Z.
#define FABLE_RETAIL_CSALOPENAL_LOAD_DLL
#define FABLE_RETAIL_CSALOPENAL_DEVICE_API
#include "engine/CSalOpenAL.h"

bool CSalOpenAL::IsExtensionPresent(const char* name)
{
    if (!m_pIsExtensionPresent) {
        m_pIsExtensionPresent = (unsigned char (__cdecl*)(unsigned char*))GetALProcAddress("alIsExtensionPresent");
        if (!m_pIsExtensionPresent)
            return false;
    }
    return m_pIsExtensionPresent((unsigned char*)name) == 1;
}
