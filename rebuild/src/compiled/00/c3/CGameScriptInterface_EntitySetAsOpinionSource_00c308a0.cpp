// CLoadLog::SetSourceName(const char* name) -- when the log has messages, send a visitor over them; the visitor is empty in retail and the name is not read
// Leaf: ?SetSourceName@CLoadLog@@QAEXPBD@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C308A0, 80 bytes, thiscall `ret 4`, EH-framed.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; push esi ; mov esi,ecx ; mov eax,[esi] ; call [eax+3Ch] ; test eax,eax ; je done ; mov dword ptr [esp+4],offset visitor vtable ; mov edx,[esi] ; lea eax,[esp+4] ; push eax ; mov ecx,esi ; mov dword ptr [esp+14h],0 ; call [edx+28h] ; done: mov ecx,[esp+8] ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret 4
// Identity: both callers, 0x00C172F0 and 0x00C17640, bind this name and pass the bank's file name in ANSI; libpk/CLoadLog.h declares it. Descriptive (libpk has no
//   PDB or RTTI). Was CGameScriptInterface::EntitySetAsOpinionSource, a propagated label.
// Shape: virtual slot 15 is GetCount, slot 10 ForEach of the message list at +0x00 of the log; the visitor has an inline constructor (vtable only) and an empty
//   inline destructor, which registers EH state 0 around the virtual call.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#include "libpk/CLoadLog.h"
#include "libpk/CLoadLogVisitor.h"

void CLoadLog::SetSourceName(const char*)
{
    PKCTRList<CLoadMessage>* messages = &m_messages;
    if (messages->GetCount()) {
        CLoadMessageVisitor visitor;
        messages->ForEach(&visitor);
    }
}
