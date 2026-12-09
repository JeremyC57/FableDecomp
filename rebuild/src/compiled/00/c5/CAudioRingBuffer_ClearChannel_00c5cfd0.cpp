// CSalSwBuffer::ZeroChannel(unsigned int nChannel, unsigned int nObjects) -- zero nObjects objects of one planar channel from the write cursor (intrinsic memset)
// Leaf: ?ZeroChannel@CSalSwBuffer@@QAEXII@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5CFD0, 58 bytes, thiscall.
// Name: GameCODA 2.10 SDK symbol ?ZeroChannel@CSalSwBuffer@@QAEXII@Z (CODAApi.lib Release SalSwBuffer.obj; one source: descriptive_names basis one-source:gamecoda-sdk).
//   Was the stand-in CAudioRingBuffer::ClearChannel (NFB2 2026-12-08, staged for the CSalSwBuffer wave; CLOSURE.tsv pins it by SDK size and caller set).
// Model: engine/CSalSwBuffer.h (the shared GameCODA buffer; m_pvBuffer +4, m_nObjects +8, m_cbObjectSize +0xC, m_nChannels +0x10,
//   m_ReadCursor +0x14, m_WriteCursor +0x18, m_nValid +0x1C), existing opt-ins only.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#include "engine/CSalSwBuffer.h"
#include <string.h>

void CSalSwBuffer::ZeroChannel(unsigned int nChannel, unsigned int nObjects)
{
    memset((unsigned char*)m_pvBuffer + (m_nObjects * nChannel + m_WriteCursor) * m_cbObjectSize, 0, m_cbObjectSize * nObjects);
}
