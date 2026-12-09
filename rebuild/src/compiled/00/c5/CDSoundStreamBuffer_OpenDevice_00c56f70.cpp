// CSalOutputDs::Create(pGuid, hWnd, bMultiThreaded) -- bring up DirectSound for the output: CoInitializeEx (multithreaded or apartment; S_OK and S_FALSE accepted),
// CoCreateInstance(CLSID_DirectSound, IID_IDirectSound) into m_pDs (+0x08), IDirectSound::Initialize(pGuid) and SetCooperativeLevel(hWnd, DSSCL_PRIORITY);
// any failure releases what was made, calls CoUninitialize and clears m_pDs. Slot 1 of the vftables 0x012B8DF8 / 0x012B8D98.
// Leaf: ?Create@CSalOutputDs@@UAE_NPBU_GUID@@PAUHWND__@@_N@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C56F70, 156 bytes, thiscall `ret 0Ch`.
// Name: one source, the SDK. GameCODA SDK 2.10 CODAApi.lib Release/SalOutputDs.obj defines ?Create@CSalOutputDs@@UAE_NPBU_GUID@@PAUHWND__@@_N@Z: 156 / 156 bytes, 61 / 61 instructions, 0 structural differences, 3 displacement-only (m_pDs: SDK +4, retail +8)
//   (NFB34 bounded compare; evidence/DS_LAYOUT_DIFFS.txt). GameCODA is in no Fable PDB. The class is the one whose vftable 0x012B8DF8 holds this slot;
//   the SDK's ??0CSalOutputDs (20 / 20 bytes) is the body that stores that table (0x00C572F0). Was ?OpenDevice@CDSoundStreamBuffer@@UAE_NPBUGUID@@PAX_N@Z (descriptive).
// Model (NFB35 run ds1): engine/CSalOutputDs.h (new; CSalOutput from engine/CSalOutputKS.h with the retail-only slot 4). Retail member order: m_pDsBuffer +4,
//   m_pDs +8, m_outputOffset +0xC, m_outputBufferSize +0x10, m_outputFrameSize +0x14 (the SDK 2.10 CodeView has m_pDsBuffer last).
// Shape: `bMultiThreaded ? 0 : 2` is `setne ; dec ; and 2`; the CoCreateInstance and SetCooperativeLevel failures share one CoUninitialize tail.
// The GUIDs are the C-linkage dsound.h data _CLSID_DirectSound 0x012AC6D4 / _IID_IDirectSound 0x012AC644 (the SDK object's spellings); the parameter names are mine.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "engine/CSalOutputDs.h"

bool CSalOutputDs::Create(const GUID* pGuid, HWND hWnd, bool bMultiThreaded)
{
    long hr = CoInitializeEx(0, bMultiThreaded ? COINIT_MULTITHREADED : COINIT_APARTMENTTHREADED);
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
    return true;
}
