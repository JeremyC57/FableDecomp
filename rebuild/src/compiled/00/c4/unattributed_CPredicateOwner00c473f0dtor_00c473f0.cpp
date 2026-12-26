// CAmbientSource::~CAmbientSource() -- EH-framed destructor: two out-of-line cleanups on `this` (@ 0x00C471C0, @ 0x00C47170), the registry at +0x28 of the owner at +0 told to drop `this` (virtual slot 8), then the two container members at +0x38 (vtable 0x012B7FD0) and +8 (vtable 0x012B7F88) destroyed inline (node at +8 @ 0x00C19250 at states 2 and 3, root vtable 0x012B1AB0 after each)
// Leaf: ??1CAmbientSource@@QAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Naming (kit C_PKLISTS_3, 2026-12-25): the self was ??1CPredicateOwner_00c473f0@@QAE@XZ. Descriptive: libpk has no PDB or RTTI. The class is the ambient source of the landed CreateTriggers 0x00C47050 and
//   CreateChannels 0x00C470E0, which the constructor calls; the row writes the tables 0x012B7F88 and 0x012B7FD0 of its two lists whole through the shared classes (one slot each before).
// Vendor naming wave V1 (one address, one name): 0x00C19250 ??1PKCTRRedblackTree@@QAE@XZ (was ??1CNode_00c473f0@@QAE@XZ)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C473F0, oracle length 147 bytes. Built under /EHsc.
// Retail bytes:  push -1 ; push offset __ehhandler ; mov eax,fs:[0] ; push eax ; mov fs:[0],esp ; sub esp,8 ; push esi ; mov esi,ecx ; push edi ; mov [esp+8],esi ; mov dword ptr [esp+18h],1 ; call Cleanup ; mov ecx,esi ; call Drain ; mov eax,[esi] ; lea ecx,[eax+28h] ; mov eax,[ecx] ; push esi ; call [eax+20h] ; lea edi,[esi+38h] ; mov [esp+0Ch],edi ; mov dword ptr [edi],offset vtableB ; lea ecx,[edi+8] ; mov byte ptr [esp+18h],2 ; call ~CNode ; add esi,8 ; mov dword ptr [edi],offset root ; mov [esp+0Ch],esi ; mov dword ptr [esi],offset vtableA ; lea ecx,[esi+8] ; mov dword ptr [esp+18h],3 ; call ~CNode ; mov ecx,[esp+10h] ; mov dword ptr [esi],offset root ; pop edi ; pop esi ; mov fs:[0],ecx ; add esp,14h ; ret
// Not polymorphic itself (no own vtable store); the body runs at state 1 (both members alive).
#define FABLE_RETAIL_CSOUNDEMITTER_LIFETIME
#define FABLE_RETAIL_CAMBIENTSOURCE_LIFETIME
#include "libpk/CSoundEmitter.h"

CAmbientSource::~CAmbientSource()
{
    ClearChannels();
    ClearTriggers();
    m_pOwner->m_entries.Remove(this);
}
