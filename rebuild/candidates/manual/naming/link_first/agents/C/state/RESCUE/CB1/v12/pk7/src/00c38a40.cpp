// CInstance::Query(bool* pReceived, SStreamFormat* pFormat) -- read one message from each of the two PKCMailbox members (+0xac: received flag, format, position; +0x40: valid flag, two words); report the first's flag through pReceived; when both carried data, cache the second's words at +0x174/+0x178 and the first's position at +0x170, copy the first's format to pFormat when given, and return true
// Leaf: ?Query@CInstance@@QAE_NPA_NPAUSStreamFormat@@@Z
// Naming (kit C_PKTABLES_7, 2026-12-25): the self was ?ReceiveStatus@CStreamPlayer_00c38a40@@QAE_NPA_NPAUCStreamRange_00c38a40@@@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C38A40, 126 bytes (+ int3 padding), __fastcall `ret 8`, bool in al.
// Library: libpk audio (no PDB/RTTI); descriptive names. The callees 0x00C39830 / 0x00C394B0 are the mailboxes'
//   Receive() (EH-framed, lock + `PKCMailbox.h` trace on an empty queue, explicit output pointer, `ret 4`).
//   Callers 0x00C38B57 (pFormat 0) and 0x00C38DC5. The manifest's "CTCActivationReceptor_GetWeatherState" is propagated.
// Shape: `if (!a.m_received || !b.m_valid) return false;` puts the shared false block at the function end.
#include "libpk/CInstance.h"

struct CStreamMessage_00c38a40 {                        // 16 bytes
    bool m_received;
    SStreamFormat m_format;                             // +4
    long m_position;                                    // +0xc
};

struct CFormatMessage_00c38a40 {                        // 12 bytes
    bool m_valid;
    long m_param1;                                      // +4
    long m_param2;                                      // +8
};

bool CInstance::Query(bool* pReceived, SStreamFormat* pFormat)
{
    CStreamMessage_00c38a40 stream;
    m_94.m_entry.Receive(&stream);
    CFormatMessage_00c38a40 format;
    m_2c.m_entry.Receive(&format);
    *pReceived = stream.m_received;
    if (!stream.m_received || !format.m_valid)
        return false;
    m_param1 = format.m_param1;
    m_param2 = format.m_param2;
    m_position = stream.m_position;
    if (pFormat)
        *pFormat = stream.m_format;
    return true;
}
