// CCreatureAction_SitDown::`scalar deleting destructor'(unsigned int) -- slot 0 of the class table 0x012781FC: the implicit destructor expanded, then operator delete when bit 0 of the flags is set
// Leaf: ??_GCCreatureAction_SitDown@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008AC330, oracle length 96 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; mov eax,[esi+0xac] ; test eax,eax ; je N ; dec dword ptr [eax] ; mov eax,[esi+0xac] ; cmp dword ptr [eax],0 ; jne N ; mov ecx,[eax+8] ; call [eax+4] ; mov eax,[esi+0xac] ; push eax ; call operator delete ; add esp,4 ; N: mov ecx,esi ; mov dword ptr [esi+0xa8],0 ; mov dword ptr [esi+0xac],0 ; call CCreatureActionBase::~CCreatureActionBase ; test byte ptr [esp+8],1 ; je K ; push esi ; call operator delete ; add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// Shape: the implicit destructor is expanded: PSitMode releases its block (destroy function at +4, operator delete @ 0x00BFE9BC) and clears
// its fields, then ~CCreatureActionBase @ 0x00693EF0 runs; bit 0 of the flags selects the delete of the object.
// One of 9 bodies of this shape.
// Unit (account C, 2026-12-25): the file of 0x008AB9D0, whose object emits the class table and with it this function (no code of its own).
#include "../src/compiled/00/8a/CCreatureActionSitDown_CCreatureActionSitDown_008ab9d0.cpp"
