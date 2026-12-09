// CSalOutputDs::ReleaseBuffer() -- stop (IDirectSoundBuffer::Stop) and release the DirectSound buffer at m_pDsBuffer (+0x04) when present and clear it, then clear
// m_outputBufferSize (+0x10). Retail slot 5 of the vftables 0x012B8DF8 / 0x012B8D98 (SDK slot 4).
// Leaf: ?ReleaseBuffer@CSalOutputDs@@UAEXXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C57040, 41 bytes, thiscall `ret`.
// Name: one source, the SDK. GameCODA SDK 2.10 CODAApi.lib Release/SalOutputDs.obj defines ?ReleaseBuffer@CSalOutputDs@@UAEXXZ: 41 / 41 bytes, 16 / 16 instructions, 0 structural, 4 displacement-only (m_pDsBuffer +0x14 -> +4, m_outputBufferSize +0xC -> +0x10)
//   (NFB34 bounded compare; evidence/DS_LAYOUT_DIFFS.txt). GameCODA is in no Fable PDB. The class is the one whose vftable 0x012B8DF8 holds this slot;
//   the SDK's ??0CSalOutputDs (20 / 20 bytes) is the body that stores that table (0x00C572F0). Was ?ReleaseBuffer@CSoundBufferOwner_00c57040@@QAEXXZ (stand-in).
// Model (NFB35 run ds1): engine/CSalOutputDs.h (new; CSalOutput from engine/CSalOutputKS.h with the retail-only slot 4). Retail member order: m_pDsBuffer +4,
//   m_pDs +8, m_outputOffset +0xC, m_outputBufferSize +0x10, m_outputFrameSize +0x14 (the SDK 2.10 CodeView has m_pDsBuffer last).
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "engine/CSalOutputDs.h"

void CSalOutputDs::ReleaseBuffer()
{
    if (m_pDsBuffer) {
        m_pDsBuffer->Stop();
        m_pDsBuffer->Release();
        m_pDsBuffer = 0;
    }
    m_outputBufferSize = 0;
}
