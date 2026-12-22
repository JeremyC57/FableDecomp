// CSalOpenAL::~CSalOpenAL() -- destroy the context, close the device, free the library, then the mixer member and the root base
// Leaf: ??1CSalOpenAL@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C56370.
// Name: GameCODA SDK 2.10 CODAApi.lib SalOpenAL.obj ??1CSalOpenAL@@UAE@XZ (the same callees); slots 1..11 of the class table 0x012B8C18 are landed CSalOpenAL methods in the SDK order.
// Shape: DestroyContext is the body of 0x00C559C0, expanded here as in the SDK.
#define FABLE_RETAIL_CSALOPENAL_LOAD_DLL
#define FABLE_RETAIL_CSALOPENAL_DEVICE_API
#define FABLE_RETAIL_CSALOPENAL_CREATE_VOICE
#define FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS
#define FABLE_RETAIL_CSALOPENAL_DESTRUCTOR
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#include "engine/CSalOpenAL.h"

inline void CSalOpenAL::DestroyContext()
{
    if (m_pContext) {
        m_pMakeContextCurrent(0);
        if (!m_pDestroyContext)
            m_pDestroyContext = (void (__cdecl*)(void*))::GetProcAddress(m_hModule, "alcDestroyContext");
        m_pDestroyContext(m_pContext);
        m_pContext = 0;
    }
}

CSalOpenAL::~CSalOpenAL()
{
    DestroyContext();
    CloseDevice();
    if (m_hModule) {
        FreeLibrary(m_hModule);
        m_hModule = 0;
    }
}
