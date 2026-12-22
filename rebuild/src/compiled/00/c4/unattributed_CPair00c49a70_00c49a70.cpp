// PKCMailbox<CCodaFrame*>::~PKCMailbox() -- the compiler's destructor: the semaphore, then the critical section.
// Leaf: ??1?$PKCMailbox@PAVCCodaFrame@@@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C49A70, oracle length 76 bytes.
// Retail bytes:  (EH prologue) ; push ecx ; push esi ; mov esi,ecx ; mov [esp+4],esi ; lea ecx,[esi+0x1c] ; mov dword ptr [esp+10h],0 ; call ~member ; mov ecx,esi ; mov dword ptr [esp+10h],-1 ; call ~base ; mov ecx,[esp+8] ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret
// Class: PKCMailbox<CCodaFrame*> of libpk/PKCMailbox.h, the mailbox of free frames at CCodaFrameStreamer +0x1c; descriptive (no PDB covers libpk).
// Retail keeps it for the unwind code of the streamer's constructor 0x00C49820 (0x01215BE5 and later).
// Fidelity: the helper below is scaffolding, not retail: it destroys a mailbox, so that VC7.1 emits the destructor. Never called.
#define FABLE_RETAIL_CCODAFRAMESTREAMER_PASS23
#include "libpk/CCodaFrameStreamer.h"

namespace {
void EmitMailboxDestructor(PKCMailbox<CCodaFrame*>* mailbox)
{
    mailbox->~PKCMailbox();
}
}
