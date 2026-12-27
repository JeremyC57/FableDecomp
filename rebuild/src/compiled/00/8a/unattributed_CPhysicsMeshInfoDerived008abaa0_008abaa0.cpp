// CCreatureAction_SitDown::~CCreatureAction_SitDown() -- the implicit destructor: PSitMode at +0xa8 is released inline (count block destroy and delete at zero, fields cleared), then ~CCreatureActionBase 0x00693EF0 by tail call
// Leaf: ??1CCreatureAction_SitDown@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008ABAA0, oracle length 75 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; mov eax,[esi+0xac] ; test eax,eax ; je N ; dec dword ptr [eax] ; mov eax,[esi+0xac] ; cmp dword ptr [eax],0 ; jne N ; mov ecx,[eax+8] ; call [eax+4] ; mov eax,[esi+0xac] ; push eax ; call operator delete ; add esp,4 ; N: mov dword ptr [esi+0xa8],0 ; mov dword ptr [esi+0xac],0 ; mov ecx,esi ; pop esi ; jmp CPhysicsMeshInfo::~CPhysicsMeshInfo
// Name: Ego_r.pdb and FableWin.pdb type records mark the destructor compiler-generated; Fable.exe stores no class table in it.
// One of 12 bodies of this shape.
// Unit (account C, 2026-12-25): the file of 0x008AB9D0, whose object emits the implicit destructor (no code of its own).
#include "../src/compiled/00/8a/CCreatureActionSitDown_CCreatureActionSitDown_008ab9d0.cpp"
