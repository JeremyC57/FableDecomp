// CSalSwBuffer::Validate() -- mark the whole buffer valid: rewind both cursors and set the valid count to the buffer size in objects
// Leaf: ?Validate@CSalSwBuffer@@QAEXXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5CEB0, 15 bytes, thiscall.
// Name: GameCODA SDK 2.10 symbol ?Validate@CSalSwBuffer@@QAEXXZ (CODAApi.lib Release SalSwBuffer.obj; the COMDAT is byte-identical to
//   retail, 15 bytes: NFB23 evidence/SDKCMP.txt). One source: descriptive_names basis one-source:gamecoda-sdk. Was the stand-in
//   ?Reset@CAudioRingBuffer@@QAEXXZ (NFB23 run bufsz, SalSw wave; its one caller 0x00C5A250 is ported with it).
// Model: engine/CSalSwBuffer.h (m_nObjects +8, m_ReadCursor +0x14, m_WriteCursor +0x18, m_nValid +0x1C), opt-in
//   FABLE_RETAIL_CSALSWBUFFER_VALIDATE_SETSIZE for the declaration.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALSWBUFFER_VALIDATE_SETSIZE
#include "engine/CSalSwBuffer.h"

void CSalSwBuffer::Validate()
{
    m_ReadCursor = 0;
    m_WriteCursor = 0;
    m_nValid = m_nObjects;
}
