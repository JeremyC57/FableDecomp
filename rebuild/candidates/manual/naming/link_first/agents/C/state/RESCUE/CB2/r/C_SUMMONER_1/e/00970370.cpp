// CCreatureAction_SummonerChargeSuccess::CCreatureAction_SummonerChargeSuccess(CThingCreatureBase& creature) -- the base CCombatActionBase(creature, 150, an empty CSoundPair), then this class's vtable
// Leaf: ??0CCreatureAction_SummonerChargeSuccess@?A0x0ef6cb01@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00970370, oracle length 53 bytes.
// Retail bytes:  sub esp,8 ; xor eax,eax ; push esi ; mov [esp+4],eax ; mov [esp+8],eax ; lea eax,[esp+4] ; push eax ; mov esi,ecx ; mov ecx,[esp+14h] ; push 0x96 ; push ecx ; mov ecx,esi ; call CCombatActionBase::CCombatActionBase ; mov dword ptr [esi],offset vftable ; mov eax,esi ; pop esi ; add esp,8 ; ret 4
// Combat-action constructor: the base @ 0x00858030 takes the creature, the action code 150 (0x96)
// and a two-dword sound pair built zeroed on the stack by its inline constructor (register-zeroed
// stores: an embedded object's inline ctor), then this class's vtable (0x0129733C,
// rtti-vtables.tsv).
// One of 13 bodies of this shape.
// File: the class is private to one source file: the anonymous namespace of ai_state_group_summoner_lightning_attack.obj (Ego_r.pdb; ?A0x0ef6cb01 in Ego_r, FableWin and
//   Ego_d.pdb, ?A0xe09fd86b in the RTTI of Fable.exe).
// TU: thin row of 0x00970240, which holds the functions of the namespace. No code of its own.
#include "../src/compiled/00/97/CCreatureActionSummonerLightningIdle_CCreatureActionSummonerLightningIdle_00970240.cpp"
