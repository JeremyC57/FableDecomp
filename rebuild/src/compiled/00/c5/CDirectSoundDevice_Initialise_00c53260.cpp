// CSalOutputConfigDs::Create(const _GUID* pGuid, HWND__* hWnd, bool bMultithreaded) -- start COM, create the DirectSound object of the device, take priority cooperation for the window and read the speaker configuration
// Leaf: ?Create@CSalOutputConfigDs@@UAE_NPBU_GUID@@PAUHWND__@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C53260, length 171 bytes (+ int3 padding); `ret 0Ch`; slot 1 of the vtable
// Identity: slot 1 of the vtable 0x012B5BB0. GameCODA 2.10 SDK CODAApi.lib defines the symbol (171 bytes) with the same references: CoInitializeEx, IID_IDirectSound, CLSID_DirectSound, CoCreateInstance, CoUninitialize.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALOUTPUTCONFIG_DS
#include "engine/CSalOutputDs.h"
#include "engine/CSalOutputConfig.h"

bool CSalOutputConfigDs::Create(const _GUID* pGuid, HWND__* hWnd, bool bMultithreaded)
{
    long hr = CoInitializeEx(0, bMultithreaded ? COINIT_MULTITHREADED : COINIT_APARTMENTTHREADED);
    if (hr != 0 && hr != 1)
        return false;
    if (CoCreateInstance(CLSID_DirectSound, 0, CLSCTX_INPROC_SERVER, IID_IDirectSound, (void**)&m_pDs) != 0) {
        CoUninitialize();
        m_pDs = 0;
        return false;
    }
    if (m_pDs->Initialize(pGuid) < 0) {
        m_pDs->Release();
        CoUninitialize();
        m_pDs = 0;
        return false;
    }
    if (m_pDs->SetCooperativeLevel(hWnd, DSSCL_PRIORITY) < 0) {
        m_pDs->Release();
        CoUninitialize();
        m_pDs = 0;
        return false;
    }
    return Update();
}
