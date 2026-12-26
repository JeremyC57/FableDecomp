// CResourceWorld::~CResourceWorld() -- frees the emitters that its list still holds, marks the cursor as changed and takes itself out of the two lists of the map system and the list of the cursor
// Leaf: ??1CResourceWorld@@QAE@XZ
// Naming (kit C_PKTABLES_3, 2026-12-25): the self was ??1CResourceMapOwner_00c36590@@QAE@XZ.
// Vendor naming wave V1 (one address, one name): 0x00C19250 ??1PKCTRRedblackTree@@QAE@XZ (was ??1CNode_00c36590@@QAE@XZ)
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C36590, oracle length 177 bytes. Built under /EHsc.
// Retail bytes:  ... mov [esp+8],esi ; mov eax,[esi+14h] ; lea edi,[esi+14h] ; mov ecx,edi ; mov dword ptr [esp+14h],0 ; call [eax+2Ch] ; test eax,eax ; je done ; loop: mov ecx,[eax+4] ; push ecx ; mov ecx,esi ; call FreeAllocation ; mov edx,[edi] ; mov ecx,edi ; call [edx+2Ch] ; test eax,eax ; jne loop ; done: mov eax,[esi] ; mov byte ptr [eax+4Ch],1 ; mov ecx,[esi] ; mov eax,[ecx] ; mov edx,[eax+68h] ; lea ecx,[eax+68h] ; push esi ; call [edx+20h] ; mov eax,[esi] ; mov eax,[eax] ; mov edx,[eax+98h] ; lea ecx,[eax+98h] ; push esi ; call [edx+20h] ; mov eax,[esi] ; lea ecx,[eax+10h] ; mov eax,[ecx] ; push esi ; call [eax+20h] ; mov esi,edi ; mov [esp+8],esi ; mov dword ptr [esi],offset vtable ; lea ecx,[esi+8] ; mov dword ptr [esp+14h],1 ; call ~CNode ; mov ecx,[esp+0Ch] ; mov dword ptr [esi],offset root ; ...
// Descriptive names (libpk has no PDB or RTTI). The class has the name of its landed functions AllocateForAll 0x00C362F0 and FreeAllocation 0x00C36290.
#define FABLE_RETAIL_LIBPK_SOUND_RANGES_PASS33
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_CGRIDCURSOR_LIFETIME
#define FABLE_RETAIL_CRESOURCEWORLD_LIFETIME
#include "libpk/CResourceRegistry.h"

CResourceWorld::~CResourceWorld()
{
    CAmbientEmitter* entry = m_entries.GetFirst();
    while (entry) {
        FreeAllocation(entry->GetDefinition());
        entry = m_entries.GetFirst();
    }
    m_pCursor->RadiusDirty = true;
    m_pCursor->World->m_byHandle.Remove(this);
    m_pCursor->World->m_byOwner.Remove(this);
    m_pCursor->Items.Remove(this);
}
