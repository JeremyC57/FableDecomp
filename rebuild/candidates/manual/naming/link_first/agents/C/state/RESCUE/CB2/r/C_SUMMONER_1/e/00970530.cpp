// CCreatureAction_SummonerChargeSuccess::Clone() -- new CCreatureAction_SummonerChargeSuccess(*this) with the implicit copy constructor inlined
// Leaf: ?Clone@CCreatureAction_SummonerChargeSuccess@?A0x0ef6cb01@@EBEPAVCCreatureActionBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00970530, oracle length 47 bytes.
// Retail bytes:  push esi ; push edi ; push 0x114 ; mov edi,ecx ; call operator new ; mov esi,eax ; add esp,4 ; test esi,esi ; je N ; push edi ; mov ecx,esi ; call CCombatActionBase::CCombatActionBase(const CCombatActionBase&) ; pop edi ; mov dword ptr [esi],offset CCreatureAction_SummonerChargeSuccess::`vftable' ; mov eax,esi ; pop esi ; ret ; N: pop edi ; xor eax,eax ; pop esi ; ret
// Virtual clone of a class that adds no data to its base: the implicit copy constructor is
// inlined as the base copy constructor @ 0x0062F3B0 plus this class's vtable store
// (0x0129733C, named through rtti-vtables.tsv). sizeof = 0x114. One of 28 bodies of this shape.
// File: the class is private to one source file: the anonymous namespace of ai_state_group_summoner_lightning_attack.obj (Ego_r.pdb; ?A0x0ef6cb01 in Ego_r, FableWin and
//   Ego_d.pdb, ?A0xe09fd86b in the RTTI of Fable.exe).
// TU: thin row of 0x00970240, which holds the functions of the namespace. No code of its own.
#include "../src/compiled/00/97/CCreatureActionSummonerLightningIdle_CCreatureActionSummonerLightningIdle_00970240.cpp"
