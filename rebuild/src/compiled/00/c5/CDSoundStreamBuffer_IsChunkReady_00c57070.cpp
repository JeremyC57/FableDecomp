// CSalOutputDs::FrameIsReady() -- ask the DirectSound buffer for its play cursor and report whether at least one frame (m_outputFrameSize, +0x14) has been played
// since the output offset (m_outputOffset, +0x0C), wrapping round the buffer size (m_outputBufferSize, +0x10). Retail slot 6 of 0x012B8DF8 / 0x012B8D98.
// Leaf: ?FrameIsReady@CSalOutputDs@@UAE_NXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C57070, 86 bytes, thiscall `ret`.
// Name: one source, the SDK. GameCODA SDK 2.10 CODAApi.lib Release/SalOutputDs.obj defines ?FrameIsReady@CSalOutputDs@@UAE_NXZ: 86 / 86 bytes, 40 / 40 instructions, 0 structural, 5 displacement-only
//   (NFB34 bounded compare; evidence/DS_LAYOUT_DIFFS.txt). GameCODA is in no Fable PDB. The class is the one whose vftable 0x012B8DF8 holds this slot;
//   the SDK's ??0CSalOutputDs (20 / 20 bytes) is the body that stores that table (0x00C572F0). Was ?IsChunkReady@CDSoundStreamBuffer@@QAE_NXZ (descriptive).
// Model (NFB35 run ds1): engine/CSalOutputDs.h (new; CSalOutput from engine/CSalOutputKS.h with the retail-only slot 4). Retail member order: m_pDsBuffer +4,
//   m_pDs +8, m_outputOffset +0xC, m_outputBufferSize +0x10, m_outputFrameSize +0x14 (the SDK 2.10 CodeView has m_pDsBuffer last).
// Shape: retail's byte `sbb al,al ; inc al` comes from the if / return-false form; any failure HRESULT of GetCurrentPosition gives false. Local names are mine.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "engine/CSalOutputDs.h"

bool CSalOutputDs::FrameIsReady()
{
    DWORD play, write;
    if (m_pDsBuffer->GetCurrentPosition(&play, &write) != 0)
        return false;
    unsigned int available;
    if (m_outputOffset <= play)
        available = play - m_outputOffset;
    else
        available = m_outputBufferSize - m_outputOffset + play;
    if (available < m_outputFrameSize)
        return false;
    return true;
}
