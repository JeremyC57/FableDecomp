// CASyncDecoder::PostRequest(SDecoderMessage* message) -- pass a message on to the mailbox at +0x18
// Leaf: ?PostRequest@CASyncDecoder@@QAEXPAUSDecoderMessage@@@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C47F00, 8 bytes, thiscall: `add ecx,18h ; jmp 0x00C48960` (the target returns `ret 4`).
// Identity (descriptive; libpk has no PDB or RTTI): five landed callers (0x00C48300, 0x00C483A0, 0x00C48430, 0x00C484B0, 0x00C48560) build a 0x40-byte
//   message and pass it here. The member at +0x18 is the worker's mailbox, whose Send 0x00C48960 posts the message under its lock.
// Callees: PKCMailbox<SDecoderMessage>::Send 0x00C48960.
#include "libpk/CASyncDecoder.h"

void CASyncDecoder::PostRequest(SDecoderMessage* message)
{
    m_worker.m_requests.Send(message);
}
