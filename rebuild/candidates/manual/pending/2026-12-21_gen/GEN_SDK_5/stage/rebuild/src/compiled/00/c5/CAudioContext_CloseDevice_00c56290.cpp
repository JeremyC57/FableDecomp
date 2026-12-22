// CSalOpenAL::CloseDevice() -- when a device is open: close it, forget it and its name, and the al entry points that came through it
// Leaf: ?CloseDevice@CSalOpenAL@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C56290.
// Name: GameCODA SDK 2.10 CODAApi.lib SalOpenAL.obj ?CloseDevice@CSalOpenAL@@AAEXXZ (82 bytes, the same callees).
// Naming (GEN5, 2026-12-22, kit GEN_SDK_5): the self was ?CloseDevice@CAudioContext@@QAEXXZ.
#define FABLE_RETAIL_CSALOPENAL_LOAD_DLL
#define FABLE_RETAIL_CSALOPENAL_DEVICE_API
#include "engine/CSalOpenAL.h"

void CSalOpenAL::CloseDevice()
{
    if (m_pDevice) {
        if (!m_pCloseDevice)
            m_pCloseDevice = (void (__cdecl*)(void*))::GetProcAddress(m_hModule, "alcCloseDevice");
        m_pCloseDevice(m_pDevice);
        m_pDevice = 0;
        m_strDevice = 0;
        ClearALFunctionPointers(false);
    }
}
