// Leaf: ??0CCreatureAction_WhisperJumpIntoSky@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z
// CCreatureAction_WhisperJumpIntoSky::CCreatureAction_WhisperJumpIntoSky(CThingCreatureBase&, CThing&) -- base CCombatActionBase(owner, thing, 150, zeroed CSoundPair), then the name "JUMP_INTO_SKY" through the setter @ 0x008574D0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0096C010, oracle length 95 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  sub esp,8 ; mov edx,[thing] ; xor eax,eax ; push esi ; mov [esp+4],eax ; mov [esp+8],eax ; lea eax,[esp+4] ; push eax ; mov esi,ecx ; mov ecx,[owner] ; push 0x96 ; push ecx ; push edx ; mov ecx,esi ; call CCombatActionBase::CCombatActionBase ; push -1 ; push offset lit ; lea ecx,[esp+1Ch] ; mov dword ptr [esi],offset vftable ; call CCharString::CCharString ; lea eax,[esp+14h] ; push eax ; mov ecx,esi ; call setter ; lea ecx,[esp+14h] ; call CCharString::~CCharString ; mov eax,esi ; pop esi ; add esp,8 ; ret 8
// Two-argument combat-action constructor: the base @ 0x00857F30 takes the owner, the thing,
// the action code 150 (0x96) and a two-dword sound pair built zeroed on the stack by its inline
// constructor; then this class's vtable (0x012969E4, rtti-vtables.tsv) and a scoped CCharString passed to the setter @ 0x008574D0 (its manifest label is propagated).
// One of 11 bodies of this shape.
// Unit (account C, 2026-12-25): the constructor is written inside the class; the file of 0x0096AF60, its only user, has it expanded in place and its object emits this function (no code of its own).
#include "../src/compiled/00/96/CAIStateGroupWhisperPotionCombat_DisappearJump_0096af60.cpp"
