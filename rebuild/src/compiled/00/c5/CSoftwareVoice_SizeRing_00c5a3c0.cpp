// CSalSwBaseVoice::UpdatePlayBuffer(bool bStreaming) -- size the voice's play buffer for the source's loop window: nothing when the
//   buffer has no loop end or the loop end lies beyond the data; streaming, set the size to the loop end when fewer bytes than that lie
//   between the buffer data and the play buffer's read position; otherwise size it to the platform loop window (the whole data for
//   formats 1..2), less the loop start when it is not the source data itself
// Leaf: ?UpdatePlayBuffer@CSalSwBaseVoice@@IAEX_N@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5A3C0, 187 bytes, thiscall `ret 4`.
// Name: GameCODA SDK 2.10 symbol ?UpdatePlayBuffer@CSalSwBaseVoice@@IAEX_N@Z (CODAApi.lib Release SalSwBaseVoice.obj, protected; the
//   landed caller 0x00C5ACB0 CalcParams has bound this address by that spelling since Codex pass 22). One source: descriptive_names
//   basis one-source:gamecoda-sdk; body comparison in NFB23 evidence/SDKCMP.txt. Was the stand-in self ?SizeRing@CSoftwareVoice@@QAEX_N@Z
//   (NFB23 run bufsz, SalSw wave: the self now equals its one binding).
// Model: `this` is engine/CSalSwBaseVoice.h: m_BufferDesc +0x58 (ffFormat +0x58, cbSize +0x64, cbLoopStart +0x68, cbLoopEnd +0x6C,
//   pvData +0x70), m_PlayBuffer +0xB4.
// Callees: CSalSwBuffer::SetSize 0x00C5CE60 (x3, respelt in this run), virtual slots 20 / 21 GetPlatformBufferLoopStart /
//   GetPlatformBufferEnd. Caller: 0x00C5ACEE (CalcParams).
// Shape (kept from the landed row): the read position comes from the inline CSalSwBuffer::GetReadBuffer (`lea ecx,[esi+0B4h]` early);
//   the difference is a signed __int64 of the two sign-extended pointers (`cdq` twice, `sub ; sbb`); the three SetSize calls stay
//   separate; formats 1..2 reuse the cbSize already in eax.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALSWBUFFER_VALIDATE_SETSIZE
#include "engine/CSalSwBaseVoice.h"

void CSalSwBaseVoice::UpdatePlayBuffer(bool bStreaming)
{
    if (m_BufferDesc.cbLoopEnd == 0 || m_BufferDesc.cbLoopEnd >= m_BufferDesc.cbSize)
        return;
    if (bStreaming) {
        if ((__int64)m_PlayBuffer.GetReadBuffer() - (__int64)m_BufferDesc.pvData < (__int64)m_BufferDesc.cbLoopEnd)
            m_PlayBuffer.SetSize(m_BufferDesc.cbLoopEnd, true);
        return;
    }
    unsigned int cbStart, cbEnd;
    if (m_BufferDesc.ffFormat > 0 && m_BufferDesc.ffFormat <= 2) {
        cbStart = 0;
        cbEnd = m_BufferDesc.cbSize;
    } else {
        cbStart = GetPlatformBufferLoopStart();
        cbEnd = GetPlatformBufferEnd();
    }
    if (m_BufferDesc.pvData == m_PlayBuffer.GetBuffer())
        m_PlayBuffer.SetSize(cbEnd, true);
    else if (m_BufferDesc.cbLoopStart == 0)
        m_PlayBuffer.SetSize(cbEnd - cbStart, true);
    else
        m_PlayBuffer.SetSize(cbEnd - m_BufferDesc.cbLoopStart, true);
}
