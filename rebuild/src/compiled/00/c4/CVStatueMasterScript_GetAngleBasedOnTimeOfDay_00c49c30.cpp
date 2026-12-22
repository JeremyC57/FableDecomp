// PKCMailbox<CCodaFrame*>::GetCount() -- the queue's item count (slot 2), read under the mailbox lock.
// Leaf: ?GetCount@?$PKCMailbox@PAVCCodaFrame@@@@QAEJXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C49C30, oracle length 90 bytes.
// Retail bytes:  (EH prologue) ; sub esp,8 ; push esi ; mov esi,ecx ; push esi ; lea ecx,[esp+8] ; call CGuard::CGuard ; mov ecx,[esi+0x18] ; mov eax,[ecx] ; mov dword ptr [esp+14h],0 ; call [eax+0x8] ; lea ecx,[esp+4] ; mov esi,eax ; mov dword ptr [esp+14h],-1 ; call CGuard::~CGuard ; mov ecx,[esp+0Ch] ; mov eax,esi ; pop esi ; mov fs:[0],ecx ; add esp,14h ; ret
// Class: PKCMailbox<CCodaFrame*> of libpk/PKCMailbox.h, the mailbox of free frames at CCodaFrameStreamer +0x1c; descriptive (no PDB covers libpk).
// Called for the member at +0x1c by the streamer's slots 1 and 2 (0x00C49610, 0x00C49620); the landed twin 0x00C4BE10 has the same name.
#define FABLE_RETAIL_CCODAFRAMESTREAMER_PASS23
#include "libpk/CCodaFrameStreamer.h"
#include "libpk/PKCProtectionInstance.h"

template<class T> long PKCMailbox<T>::GetCount()
{
    PKCProtectionInstance lock(&m_lock);
    return m_pQueue->GetCount();
}

template long PKCMailbox<CCodaFrame*>::GetCount();
