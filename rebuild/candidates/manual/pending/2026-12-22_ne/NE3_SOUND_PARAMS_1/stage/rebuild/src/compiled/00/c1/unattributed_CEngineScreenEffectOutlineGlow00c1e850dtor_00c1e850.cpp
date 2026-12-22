// CDriverGroup::~CDriverGroup() -- EH-framed destructor: the drivers taken out (0x00C1E800), the bank's group list told to drop `this` (virtual slot 8), then the two arrays at +0x14 (state 1) and +8 (state 0) free their blocks (inline)
// Leaf: ??1CDriverGroup@@QAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Naming (NE3, 2026-12-22): was CEngineScreenEffectOutlineGlow_00c1e850. The object is the sound bank's numbered driver group (libpk/CDriverGroup.h).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1E850, oracle length 128 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; push ecx ; push esi ; mov esi,ecx ; mov [esp+4],esi ; mov dword ptr [esp+10h],1 ; call Release ; mov eax,[esi] ; lea ecx,[eax+74h] ; mov eax,[ecx] ; push esi ; call [eax+20h] ; mov eax,[esi+14h] ; test eax,eax ; mov byte ptr [esp+10h],0 ; je skip1 ; push eax ; call Release_00bfeb1c ; add esp,4 ; mov dword ptr [esi+14h],0 ; skip1: mov eax,[esi+8] ; test eax,eax ; mov dword ptr [esp+10h],-1 ; je skip2 ; push eax ; call Release_00bfeb1c ; add esp,4 ; mov dword ptr [esi+8],0 ; skip2: mov ecx,[esp+8] ; pop esi ; mov fs:[0],ecx ; add esp,10h ; ret
// No vtable store (not polymorphic): the bank pointer is the first member. The arrays' inline destructors run last to first; the clean-up code
//   calls their out-of-line copy 0x00C1E600.
#define FABLE_RETAIL_CPTRARRAY_DTOR                  // out of line at 0x00C1E600 for CBlendEntry*
#include "libpk/CDriverGroup.h"
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#define FABLE_RETAIL_SCRIPT_HOST_DRIVER_GROUPS
#include "libpk/CScriptHost.h"

CDriverGroup::~CDriverGroup()
{
    RemoveAllDrivers();
    m_pBank->Groups.Remove(this);
}
