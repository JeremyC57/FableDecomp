// CSalOutputDs::FrameUnlock(pFrame) -- unlock the frame FrameLock returned (m_outputFrameSize bytes; the result is dropped) and advance m_outputOffset by one frame,
// modulo m_outputBufferSize. Retail slot 8 of 0x012B8DF8 / 0x012B8D98.
// Leaf: ?FrameUnlock@CSalOutputDs@@UAEXPAX@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C57110, 43 bytes, thiscall `ret 4`.
// Name: one source, the SDK. GameCODA SDK 2.10 CODAApi.lib Release/SalOutputDs.obj defines ?FrameUnlock@CSalOutputDs@@UAEXPAX@Z: 43 / 43 bytes, 19 / 19 instructions, 0 structural, 6 displacement-only
//   (NFB34 bounded compare; evidence/DS_LAYOUT_DIFFS.txt). GameCODA is in no Fable PDB. The class is the one whose vftable 0x012B8DF8 holds this slot;
//   the SDK's ??0CSalOutputDs (20 / 20 bytes) is the body that stores that table (0x00C572F0). Was ?UnlockChunk@CDSoundStreamBuffer@@UAEXPAX@Z (descriptive).
// Model (NFB35 run ds1): engine/CSalOutputDs.h (new; CSalOutput from engine/CSalOutputKS.h with the retail-only slot 4). Retail member order: m_pDsBuffer +4,
//   m_pDs +8, m_outputOffset +0xC, m_outputBufferSize +0x10, m_outputFrameSize +0x14 (the SDK 2.10 CodeView has m_pDsBuffer last).
// The parameter name is mine.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "engine/CSalOutputDs.h"

void CSalOutputDs::FrameUnlock(void* pFrame)
{
    m_pDsBuffer->Unlock(pFrame, m_outputFrameSize, 0, 0);
    m_outputOffset = (m_outputOffset + m_outputFrameSize) % m_outputBufferSize;
}
