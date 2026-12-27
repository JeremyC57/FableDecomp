// CCreatureAction_TentacleStrikeInto::CCreatureAction_TentacleStrikeInto(CThingCreatureBase&) -- base CCombatActionBase(owner, 150, zeroed CSoundPair)
// Leaf: ??0CCreatureAction_TentacleStrikeInto@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009252C0, oracle length 53 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  sub esp,8 ; xor eax,eax ; push esi ; mov [esp+4],eax ; mov [esp+8],eax ; lea eax,[esp+4] ; push eax ; mov esi,ecx ; mov ecx,[esp+14h] ; push 0x96 ; push ecx ; mov ecx,esi ; call CCombatActionBase::CCombatActionBase ; mov dword ptr [esi],offset vftable ; mov eax,esi ; pop esi ; add esp,8 ; ret 4
// Combat-action constructor: the base @ 0x00858030 takes the owner, the action code 150 (0x96)
// and a two-dword sound pair built zeroed on the stack by its inline constructor (register-zeroed
// stores: an embedded object's inline ctor), then this class's vtable (0x0129044C,
// rtti-vtables.tsv).
// One of 13 bodies of this shape.
// Naming (NF457, r454b): the constructor takes `CThingCreatureBase&`, ??0CCreatureAction_TentacleStrikeInto@@QAE@AAVCThingCreatureBase@@@Z as FableWin.pdb (one source; Ego_r inlines it) spell it (was ??0CCreatureAction_TentacleStrikeInto@@QAE@PAVCThingCreatureBase@@@Z); a reference passes the same pointer, so the object is unchanged.
// Unit (account C, 2026-12-25): the file of 0x009251E0, which expands this constructor; it is written in the class, so its object holds this copy too (no code of its own).
#include "../src/compiled/00/92/CAIStateGroupKrakenTentacleAttack_Update_009251e0.cpp"
