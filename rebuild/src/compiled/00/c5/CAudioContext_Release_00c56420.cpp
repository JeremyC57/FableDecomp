// CSalOpenAL::UnloadDLL() -- drop one reference; the last one destroys the context, closes the device, frees the library and forgets every entry point
// Leaf: ?UnloadDLL@CSalOpenAL@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C56420.
// Name: descriptive (best guess): the reverse of the SDK's LoadDLL; retail only (the SDK's ?Release@CSalOpenAL@@UAEXXZ is slot 2, 0x00C56490, which calls this).
// Naming (GEN5, 2026-12-22, kit GEN_SDK_5): the self was ?Release@CAudioContext@@QAEXXZ.
// Shape: ClearFunctionPointers is the body of 0x00C55C80, expanded at this call.
#define FABLE_RETAIL_CSALOPENAL_LOAD_DLL
#define FABLE_RETAIL_CSALOPENAL_DEVICE_API
#include "engine/CSalOpenAL.h"

inline void CSalOpenAL::ClearFunctionPointers()
{
    ClearALFunctionPointers(true);
    m_pOpenDevice = 0;
    m_pCreateContext = 0;
    m_pMakeContextCurrent = 0;
    m_pCloseDevice = 0;
    m_pDestroyContext = 0;
    m_pSuspendContext = 0;
    m_pProcessContext = 0;
    m_pIsALCExtensionPresent = 0;
    m_pGetALCString = 0;
    m_pDevice = 0;
    m_strDevice = 0;
    m_bRouter = false;
    m_bSuspended = false;
}

void CSalOpenAL::UnloadDLL()
{
    if (--m_nRefCount == 0) {
        DestroyContext();
        CloseDevice();
        if (m_hModule)
            FreeLibrary(m_hModule);
        m_hModule = 0;
        m_bTriedToLoad = false;
        ClearFunctionPointers();
    }
}
