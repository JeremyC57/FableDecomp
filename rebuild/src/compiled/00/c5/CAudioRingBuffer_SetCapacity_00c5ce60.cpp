// CSalSwBuffer::SetSize(unsigned int cbSize, bool bKeepValid) -- resize the buffer to cbSize bytes' worth of objects; when bKeepValid,
//   grow / shrink the valid count by the size change and re-derive the write cursor from the read cursor
// Leaf: ?SetSize@CSalSwBuffer@@QAEXI_N@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5CE60, 54 bytes, thiscall `ret 8`.
// Name: GameCODA SDK 2.10 symbol ?SetSize@CSalSwBuffer@@QAEXI_N@Z (CODAApi.lib Release SalSwBuffer.obj; the COMDAT is byte-identical to
//   retail, 54 bytes: NFB23 evidence/SDKCMP.txt). One source: descriptive_names basis one-source:gamecoda-sdk. Was the stand-in
//   ?SetCapacity@CAudioRingBuffer@@QAEXK_N@Z (NFB23 run bufsz, SalSw wave; its one caller 0x00C5A3C0 is ported with it).
// Model: engine/CSalSwBuffer.h (m_nObjects +8, m_cbObjectSize +0xC, m_ReadCursor +0x14, m_WriteCursor +0x18, m_nValid +0x1C), opt-in
//   FABLE_RETAIL_CSALSWBUFFER_VALIDATE_SETSIZE for the declaration.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALSWBUFFER_VALIDATE_SETSIZE
#include "engine/CSalSwBuffer.h"

void CSalSwBuffer::SetSize(unsigned int cbSize, bool bKeepValid)
{
    unsigned int nObjects = cbSize / m_cbObjectSize;
    if (bKeepValid) {
        m_nValid += nObjects - m_nObjects;
        m_WriteCursor = (m_ReadCursor + m_nValid) % nObjects;
    }
    m_nObjects = nObjects;
}
