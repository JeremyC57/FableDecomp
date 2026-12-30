// CInstance::Query(bool* pReceived, SStreamFormat* pFormat) -- take the answer to the open request (+0xac: ok flag, channels, rate, length) and the answer to the seek request (+0x40: ok flag, position, loop count); report the first's flag through pReceived; when both are ok, cache the second's words at +0x174/+0x178 and the first's length at +0x170, copy the first's format to pFormat when given, and return true
// Leaf: ?Query@CInstance@@QAE_NPA_NPAUSStreamFormat@@@Z
// Naming (kit C_PKTABLES_7, 2026-12-25): the self was ?ReceiveStatus@CStreamPlayer_00c38a40@@QAE_NPA_NPAUCStreamRange_00c38a40@@@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C38A40, 126 bytes (+ int3 padding), __fastcall `ret 8`, bool in al.
// Library: libpk audio (no PDB/RTTI); descriptive names. The callees 0x00C39830 / 0x00C394B0 are the mailboxes'
//   Receive() (EH-framed, lock + `PKCMailbox.h` trace on an empty queue, explicit output pointer, `ret 4`).
//   Callers 0x00C38B57 (pFormat 0) and 0x00C38DC5. The manifest's "CTCActivationReceptor_GetWeatherState" is propagated.
// Shape: `if (!a.m_received || !b.m_valid) return false;` puts the shared false block at the function end.
#define FABLE_RETAIL_CASYNCDECODER_REPLIES
#include "libpk/CInstance.h"

bool CInstance::Query(bool* pReceived, SStreamFormat* pFormat)
{
    SOpenReply open;
    m_94.m_entry.Receive(&open);
    SSeekReply seek;
    m_2c.m_entry.Receive(&seek);
    *pReceived = open.m_ok;
    if (!open.m_ok || !seek.m_ok)
        return false;
    m_position = seek.m_position;
    m_loopCount = seek.m_loopCount;
    m_length = open.m_length;
    if (pFormat) {
        pFormat->m_channels = open.m_channels;
        pFormat->m_rate = open.m_rate;
    }
    return true;
}
