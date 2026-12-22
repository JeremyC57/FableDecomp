// CDriverGroup::CDriverGroup(CScriptHost* bank, unsigned long number) -- EH-framed constructor: the bank and the number stored, two pointer arrays zeroed inline (EH states 0 and 1), then the bank's group list at +0x74 adds `this` through virtual slot 9
// Leaf: ??0CDriverGroup@@QAE@PAVCScriptHost@@K@Z
// Flags: /O2 /Oy /W3 /EHsc
// Naming (NE3, 2026-12-22): was CSeaQuadElement::CSeaQuadElement (the manifest label). The object is the sound bank's numbered driver group (libpk/CDriverGroup.h).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1E6D0, oracle length 103 bytes. Built under /EHsc. Caller CScriptHost::CreateGroup 0x00C0E8E0, which spells it so.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; mov eax,[owner] ; push esi ; mov esi,ecx ; mov ecx,[data] ; mov [esi],eax ; xor eax,eax ; mov [esi+4],ecx ; mov [esp+4],esi ; mov [esi+8],eax ; mov [esi+0Ch],eax ; mov [esi+10h],eax ; mov [esp+10h],eax ; mov [esi+14h],eax ; mov [esi+18h],eax ; mov [esi+1Ch],eax ; mov eax,[esi] ; mov edx,[eax+74h] ; lea ecx,[eax+74h] ; push esi ; mov byte ptr [esp+14h],1 ; call [edx+24h] ; mov ecx,[esp+8] ; mov eax,esi ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret 8
// The two arrays have inline zeroing constructors and an out-of-line destructor (0x00C1E600), which is
// what gives EH state 0 after the first and state 1 (narrowed to a byte) after the second; the
// body then registers the group.
#define FABLE_RETAIL_CPTRARRAY_CTOR
#define FABLE_RETAIL_CPTRARRAY_DTOR_DECL             // 0x00C1E600 for CBlendEntry*
#include "libpk/CDriverGroup.h"
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#define FABLE_RETAIL_SCRIPT_HOST_DRIVER_GROUPS
#include "libpk/CScriptHost.h"

CDriverGroup::CDriverGroup(CScriptHost* bank, unsigned long number)
    : m_pBank(bank), m_number(number), m_loopingDrivers(), m_otherDrivers()
{
    m_pBank->Groups.Add(this);
}
