// CSalSwBuffer::Remove(unsigned int nObjects) -- drop nObjects consumed objects: an emptied buffer rewinds both cursors, otherwise the read cursor wraps once at the buffer size
// Leaf: ?Remove@CSalSwBuffer@@QAEXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5CF20, 52 bytes, thiscall.
// Name: GameCODA 2.10 SDK symbol ?Remove@CSalSwBuffer@@QAEXI@Z (CODAApi.lib Release SalSwBuffer.obj; one source: descriptive_names basis one-source:gamecoda-sdk).
//   Was the stand-in CAudioRingBuffer::CommitRead (NFB2 2026-12-08, staged for the CSalSwBuffer wave; CLOSURE.tsv pins it by SDK size and caller set).
// Model: engine/CSalSwBuffer.h (the shared GameCODA buffer; m_pvBuffer +4, m_nObjects +8, m_cbObjectSize +0xC, m_nChannels +0x10,
//   m_ReadCursor +0x14, m_WriteCursor +0x18, m_nValid +0x1C), existing opt-ins only.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#include "engine/CSalSwBuffer.h"
// Shape (kept from the landed row): the valid count drops BEFORE the read cursor advances (retail's register choice).

void CSalSwBuffer::Remove(unsigned int nObjects)
{
    m_nValid -= nObjects;
    m_ReadCursor += nObjects;
    if (m_nValid == 0) {
        m_ReadCursor = 0;
        m_WriteCursor = 0;
    } else if (m_ReadCursor >= m_nObjects)
        m_ReadCursor -= m_nObjects;
}
