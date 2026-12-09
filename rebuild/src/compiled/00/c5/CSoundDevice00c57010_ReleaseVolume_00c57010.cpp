// CSalOutputDs::Release() -- ReleaseBuffer() (virtual, slot 5), then release the IDirectSound at m_pDs (+0x08), CoUninitialize and clear it. Slot 2 of the vftables
// 0x012B8DF8 / 0x012B8D98; the destructor 0x00C57310 expands this body in line.
// Leaf: ?Release@CSalOutputDs@@UAEXXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C57010, 36 bytes, thiscall `ret`.
// Name: one source, the SDK. GameCODA SDK 2.10 CODAApi.lib Release/SalOutputDs.obj defines ?Release@CSalOutputDs@@UAEXXZ: 36 / 36 bytes, 14 / 14 instructions, 0 structural, 3 displacement-only (the ReleaseBuffer slot +0x10 -> +0x14, m_pDs +4 -> +8)
//   (NFB34 bounded compare; evidence/DS_LAYOUT_DIFFS.txt). GameCODA is in no Fable PDB. The class is the one whose vftable 0x012B8DF8 holds this slot;
//   the SDK's ??0CSalOutputDs (20 / 20 bytes) is the body that stores that table (0x00C572F0). Was ?ReleaseVolume@CSoundDevice_00c57010@@QAEXXZ (stand-in).
// Model (NFB35 run ds1): engine/CSalOutputDs.h (new; CSalOutput from engine/CSalOutputKS.h with the retail-only slot 4). Retail member order: m_pDsBuffer +4,
//   m_pDs +8, m_outputOffset +0xC, m_outputBufferSize +0x10, m_outputFrameSize +0x14 (the SDK 2.10 CodeView has m_pDsBuffer last).
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "engine/CSalOutputDs.h"

void CSalOutputDs::Release()
{
    ReleaseBuffer();
    if (m_pDs) {
        m_pDs->Release();
        CoUninitialize();
        m_pDs = 0;
    }
}
