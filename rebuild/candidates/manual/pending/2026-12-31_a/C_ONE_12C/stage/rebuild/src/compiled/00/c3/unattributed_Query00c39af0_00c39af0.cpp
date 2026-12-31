// CInstanceStopMailbox::GetCount() -- the number of messages in the queue (its slot 2), asked under the mailbox's lock
// Leaf: ?GetCount@CInstanceStopMailbox@@QAEJXZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C39AF0, oracle length 90 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,8 ; push esi ; mov esi,ecx ; push esi ; lea ecx,[esp+8] ; call PKCProtectionInstance::PKCProtectionInstance ; mov ecx,[esi+18h] ; mov eax,[ecx] ; mov dword ptr [esp+14h],0 ; call [eax+8] ; lea ecx,[esp+4] ; mov esi,eax ; mov dword ptr [esp+14h],-1 ; call ~PKCProtectionInstance ; mov ecx,[esp+0Ch] ; mov eax,esi ; pop esi ; mov fs:[0],ecx ; add esp,14h ; ret
// The scoped-lock shape with `this` as the lock target and a virtual call on the member pointer
// at +0x18 whose result survives the lock's destructor in esi. CInstance::Update 0x00C38D60 calls it on the
// stop channel (+0xD8). Descriptive name (libpk has no PDB or RTTI).
#define FABLE_RETAIL_CINSTANCEMAILBOX_CTOR
#include "libpk/CInstanceMailboxes.h"

long CInstanceStopMailbox::GetCount()
{
    PKCProtectionInstance lock(&m_criticalSection);
    return m_pQueue->GetCount();
}
