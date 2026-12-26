// CResourceRegistry::AddProperty(void*, long, long, void*, void*, void*, void*) -- EH-framed: -1 when the map at +0x68 already knows the second argument (virtual slot 17, key by reference); the record for the third argument is looked up in the map at +8 (slot 17) or, when absent, allocated (0x50 bytes, `new`, state 0) and built with `this` and the key (@ 0x00C372C0); a 0x168-byte property is then allocated (`new`, state 1) and built with the record and the first, second and fourth to seventh arguments (@ 0x00C364A0, registering itself); the flag at +4 is set and 0 returned
// Leaf: ?AddEntry@CResourceRegistry@@QAEHPAVCSoundAtmos@@IMMMMM@Z
// Flags: /O2 /Oy /W3 /EHsc
// Naming (R1, 2026-12-24): the self was ?AddProperty@CTCPropertyContainer_00c2a490@@QAEJPAXJJ0000@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2A490, oracle length 226 bytes. Built under /EHsc.
// Retail bytes:  ... mov eax,[edi+68h] ; lea ecx,[edi+68h] ; lea edx,[esp+1Ch] ; push edx ; call [eax+44h] ; test eax,eax ; je find ; or eax,-1 ; ... ret 1Ch ; find: mov eax,[edi+8] ; push esi ; lea ecx,[edi+8] ; lea edx,[esp+24h] ; push edx ; call [eax+44h] ; mov esi,eax ; test esi,esi ; jne have ; push 50h ; call operator new ; add esp,4 ; mov [esp+8],eax ; test eax,eax ; mov [esp+14h],esi ; je null ; mov ecx,[esp+24h] ; push ecx ; push edi ; mov ecx,eax ; call CRecord::CRecord ; jmp built ; null: xor eax,eax ; built: mov dword ptr [esp+14h],-1 ; mov esi,eax ; have: push 168h ; call operator new ; add esp,4 ; mov [esp+8],eax ; test eax,eax ; mov dword ptr [esp+14h],1 ; je done ; (six arguments pushed) ; push esi ; mov ecx,eax ; call CProperty::CProperty ; done: mov ecx,[esp+0Ch] ; mov byte ptr [edi+4],1 ; ... xor eax,eax ... ret 1Ch
// The state-0 store reuses the zero in esi; the `new` temporaries share one frame slot; the
// trailing -1 store is dropped after the last constructor. The manifest label is a description;
// the classes are named by address.
#define FABLE_RETAIL_CGRIDCURSOR_LIFETIME
#define FABLE_RETAIL_CRESOURCEWORLD_LIFETIME
#include "libpk/CResourceRegistry.h"
void __cdecl operator delete(void* block) throw();       // MSVCR71 import thunk 0x00BFE9BC

int CResourceRegistry::AddEntry(CSoundAtmos* atmos, unsigned int id, float a, float b, float c, float d, float e)
{
    if (m_byHandle.FindByKey(reinterpret_cast<const unsigned long&>(id)))
        return -1;
    CGridCursor* cursor = m_cursors.FindByKey(a);
    if (!cursor)
        cursor = new CGridCursor(this, a);
    new CResourceWorld(cursor, atmos, id, b, c, reinterpret_cast<const long&>(d), reinterpret_cast<const long&>(e));
    m_bDirty = true;
    return 0;
}
