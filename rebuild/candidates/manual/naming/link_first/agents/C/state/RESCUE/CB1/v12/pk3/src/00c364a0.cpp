// CResourceWorld::CResourceWorld(cursor, owner, handle, gain, c, d, e) -- one place of a sound in a map: keeps its arguments, builds the empty list of its emitters and its cube, marks the cursor as changed, enters itself in the list of the cursor and in the two lists of the map system, then makes its emitters
// Leaf: ??0CResourceWorld@@QAE@PAUCGridCursor@@PAXKMMJJ@Z
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ??0CResourceMapOwner_00c364a0@@QAE@PAUCOwner_00c364a0@@JJJMJJ@Z.
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C364A0, oracle length 236 bytes. Built under /EHsc.
// Retail bytes:  ... mov eax,[esp+14h] ; mov edx,[esp+1Ch] ; push esi ; mov esi,ecx ; mov ecx,[esp+1Ch] ; mov [esi],eax ; mov eax,[esp+2Ch] ; mov [esi+4],ecx ; mov ecx,[esp+30h] ; mov [esi+0Ch],eax ; lea eax,[esi+14h] ; mov [esi+10h],ecx ; lea ecx,[eax+8] ; mov [esi+8],edx ; mov [esp+4],esi ; mov [esp+18h],eax ; mov [eax+4],ecx ; push 0 ; mov dword ptr [esp+14h],0 ; mov dword ptr [eax],12B5180h ; call CNode::CNode ; mov edx,[esp+28h] ; push edx ; push 3F800000h ; lea ecx,[esi+44h] ; mov dword ptr [esp+18h],1 ; call CPair::CPair ; mov eax,[esi] ; mov ecx,[eax+4] ; push ecx ; lea ecx,[esi+4Ch] ; call CPart::CPart ; mov edx,[esp+24h] ; mov eax,[esp+28h] ; mov ecx,[esi] ; mov [esi+164h],eax ; mov [esi+160h],edx ; mov byte ptr [ecx+4Ch],1 ; mov eax,[esi] ; mov edx,[eax+10h] ; lea ecx,[eax+10h] ; push esi ; call [edx+24h] ; ... (+98h, +68h) ; mov ecx,esi ; call Init ; ... mov eax,esi ; ... ret 1Ch
// Descriptive names (libpk has no PDB or RTTI). The class has the name of its landed functions AllocateForAll 0x00C362F0 and FreeAllocation 0x00C36290.
#define FABLE_RETAIL_LIBPK_SOUND_RANGES_PASS33
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_CGRIDCURSOR_LIFETIME
#define FABLE_RETAIL_CRESOURCEWORLD_LIFETIME
#include "libpk/CResourceRegistry.h"

CResourceWorld::CResourceWorld(CGridCursor* cursor, void* owner, unsigned long handle, float gain, float c, long d, long e)
    : m_pCursor(cursor), m_pOwner(owner), m_handle(handle), m_0c(d), m_10(e), m_entries(0), m_44(1.0f, c), m_cube(m_pCursor->CellSize)
{
    m_gain = gain;
    m_164 = c;
    m_pCursor->RadiusDirty = true;
    m_pCursor->Items.Add(this);
    m_pCursor->World->m_byOwner.Add(this);
    m_pCursor->World->m_byHandle.Add(this);
    AllocateForAll();
}
