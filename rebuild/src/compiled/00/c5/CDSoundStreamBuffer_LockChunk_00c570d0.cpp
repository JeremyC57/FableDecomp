// CSalOutputDs::FrameLock() -- lock the next frame (m_outputFrameSize bytes at m_outputOffset) of the DirectSound buffer and return its first region, or 0 when
// IDirectSoundBuffer::Lock fails. Retail slot 7 of 0x012B8DF8 / 0x012B8D98.
// Leaf: ?FrameLock@CSalOutputDs@@UAEPAXXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C570D0, 62 bytes, thiscall `ret`.
// Name: one source, the SDK. GameCODA SDK 2.10 CODAApi.lib Release/SalOutputDs.obj defines ?FrameLock@CSalOutputDs@@UAEPAXXZ: 62 / 62 bytes, 28 / 28 instructions, 0 structural, 3 displacement-only
//   (NFB34 bounded compare; evidence/DS_LAYOUT_DIFFS.txt). GameCODA is in no Fable PDB. The class is the one whose vftable 0x012B8DF8 holds this slot;
//   the SDK's ??0CSalOutputDs (20 / 20 bytes) is the body that stores that table (0x00C572F0). Was ?LockChunk@CDSoundStreamBuffer@@UAEPAXXZ (descriptive).
// Model (NFB35 run ds1): engine/CSalOutputDs.h (new; CSalOutput from engine/CSalOutputKS.h with the retail-only slot 4). Retail member order: m_pDsBuffer +4,
//   m_pDs +8, m_outputOffset +0xC, m_outputBufferSize +0x10, m_outputFrameSize +0x14 (the SDK 2.10 CodeView has m_pDsBuffer last).
// Shape: four 4-byte frame locals passed by address, flags 0; `hr < 0 ? 0 : p1` is `setl ; dec ; and`. Local names are mine.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "engine/CSalOutputDs.h"

void* CSalOutputDs::FrameLock()
{
    void* ptr1;
    DWORD bytes1;
    void* ptr2;
    DWORD bytes2;
    long hr = m_pDsBuffer->Lock(m_outputOffset, m_outputFrameSize, &ptr1, &bytes1, &ptr2, &bytes2, 0);
    if (hr < 0)
        return 0;
    return ptr1;
}
