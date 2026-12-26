// CRegionCollector::MarkRegion(const C2DVector&, long) -- EH-framed: a 12-byte key (the two words of the argument and its length, C2DVector::GetLength 0x00C46E90) looked up in the table at +4 (virtual slot 17); when absent a 16-byte node is allocated (`new`, result homed in the dead argument slot, state 0) and built inline (flag 0, the two words, the length) and inserted (virtual slot 9); when the second argument is set the node's flag becomes 1
// Leaf: ?MarkRegion@CRegionCollector@@QAEXABVC2DVector@@J@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C465F0, oracle length 186 bytes. Built under /EHsc.
// Retail bytes:  ... mov esi,[esp+24h] ; mov eax,[esi] ; mov ebx,ecx ; mov ecx,[esi+4] ; mov [esp+0Ch],ecx ; push edi ; mov ecx,esi ; mov [esp+0Ch],eax ; call C2DVector::GetLength ; fstp [esp+14h] ; mov ecx,[ebx+4] ; mov edx,[ecx] ; lea eax,[esp+0Ch] ; push eax ; call [edx+44h] ; mov edi,eax ; test edi,edi ; jne have ; push 10h ; call operator new ; mov edi,eax ; add esp,4 ; mov [esp+28h],edi ; test edi,edi ; mov dword ptr [esp+20h],0 ; je null ; mov dword ptr [edi],0 ; mov ecx,[esi] ; mov [edi+4],ecx ; mov edx,[esi+4] ; mov ecx,esi ; mov [edi+8],edx ; call C2DVector::GetLength ; fstp [edi+0Ch] ; jmp ins ; null: xor edi,edi ; ins: mov ecx,[ebx+4] ; mov eax,[ecx] ; push edi ; mov dword ptr [esp+24h],-1 ; call [eax+24h] ; have: mov eax,[esp+2Ch] ; test eax,eax ; je done ; mov dword ptr [edi],1 ; done: ...
// The lookup key is a stack local of the same three words; the node's inline constructor takes the corner as well.
// Naming (kit C_PKLISTS_3): the self was ?MarkRegion@CRegionTracker_00c465f0@@QAEXPBUSRegionKey_00c465f0@@J@Z.
#define FABLE_RETAIL_C2DVECTOR_GETLENGTH_DECL
#define FABLE_RETAIL_SREGIONLOOKUPKEY_POSITION_CTOR
#include "libpk/CRegionMap.h"

void CRegionCollector::MarkRegion(const C2DVector& corner, long visited)
{
    SRegionLookupKey lookup(corner);
    SRegionNode* node = m_pRegions->FindByKey(lookup);
    if (!node) {
        node = new SRegionNode(corner);
        m_pRegions->Add(node);
    }
    if (visited)
        node->m_visited = 1;
}
