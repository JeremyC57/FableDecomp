// CCreatureAction_KrakenRoarLoop::Clone() -- new CCreatureAction_KrakenRoarLoop(*this) with the implicit copy constructor inlined (base copy + one member at +0x114)
// Leaf: ?Clone@CCreatureAction_KrakenRoarLoop@?A0x29922355@@UBEPAVCCreatureActionBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00925EF0, oracle length 59 bytes.
// Retail bytes:  push esi ; push edi ; push 0x118 ; mov edi,ecx ; call operator new ; mov esi,eax ; add esp,4 ; test esi,esi ; je N ; push edi ; mov ecx,esi ; call CCombatActionBase::CCombatActionBase(const CCombatActionBase&) ; mov dword ptr [esi],offset CCreatureAction_KrakenRoarLoop::`vftable' ; mov eax,[edi+0x114] ; mov [esi+0x114],eax ; pop edi ; mov eax,esi ; pop esi ; ret ; N: pop edi ; xor eax,eax ; pop esi ; ret
// Virtual clone of a class that adds one dword member at +0x114 to its base: the implicit
// copy constructor is inlined as the base copy constructor @ 0x0062F3B0, this class's vtable
// store (0x01291494, named through rtti-vtables.tsv) and the member copy. sizeof = 0x118.
// The member's exact type is not recoverable from the body; `long` models its size. One of 35 bodies.
// File: the class is private to one source file: the anonymous namespace of ai_state_group_kraken_attack.obj (Ego_r.pdb; ?A0xe2035276 in Ego_r, FableWin and Ego_d.pdb,
//   ?A0x29922355 in the RTTI of Fable.exe).
// TU: thin row of 0x00923CD0, which holds the functions of the namespace. No code of its own.
#include "../src/compiled/00/92/CCreatureActionKrakenLowAttackInto_OnAnimationLoaded_00923cd0.cpp"
