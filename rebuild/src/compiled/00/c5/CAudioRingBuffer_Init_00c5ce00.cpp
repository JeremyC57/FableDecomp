// CSalSwBuffer::Create(void* pvBuffer, unsigned int nObjects, unsigned int cbObjectSize, unsigned int nChannels, unsigned int ReadCursor,
//   unsigned int nValid) -- point the buffer at caller-owned sample memory: size in objects, bytes per object, channel count, read cursor
//   and valid count; the write cursor is (read + valid) mod size
// Leaf: ?Create@CSalSwBuffer@@QAEXPAXIIIII@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5CE00, 56 bytes, thiscall `ret 18h`.
// Name: GameCODA SDK 2.10 symbol ?Create@CSalSwBuffer@@QAEXPAXIIIII@Z (CODAApi.lib Release SalSwBuffer.obj; the COMDAT is byte-identical
//   to retail, 56 bytes: NFB23 evidence/SDKCMP.txt). One source: descriptive_names basis one-source:gamecoda-sdk. The SDK callers
//   (??0CSalSwBaseVoice x2, CSalSwBaseVoice::SetPlayBuffer, CSalSw2DVoice::InitPlay, CSalSw3DVoice::Create) are the retail callers
//   0x00C5B1A0 x2 / 0x00C5A2E0 / 0x00C5C290 / 0x00C556E0, all ported in this run. Was the stand-in
//   ?Init@CAudioRingBuffer@@QAEXPAEKKKKK@Z (NFB23 run create, SalSw wave).
// Model: engine/CSalSwBuffer.h (m_pvBuffer +4, m_nObjects +8, m_cbObjectSize +0xC, m_nChannels +0x10, m_ReadCursor +0x14, m_WriteCursor
//   +0x18, m_nValid +0x1C), opt-in FABLE_RETAIL_CSALSWBUFFER_CREATE for the declaration.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALSWBUFFER_CREATE
#include "engine/CSalSwBuffer.h"

void CSalSwBuffer::Create(void* pvBuffer, unsigned int nObjects, unsigned int cbObjectSize, unsigned int nChannels,
                          unsigned int ReadCursor, unsigned int nValid)
{
    m_pvBuffer = pvBuffer;
    m_nObjects = nObjects;
    m_cbObjectSize = cbObjectSize;
    m_nChannels = nChannels;
    m_ReadCursor = ReadCursor;
    m_nValid = nValid;
    m_WriteCursor = (m_ReadCursor + m_nValid) % m_nObjects;
}
