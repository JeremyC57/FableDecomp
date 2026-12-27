// Leaf: ??0CCreatureAction_NymphTeleportLimboBase@@QAE@AAVCThingCreatureBase@@0@Z
// CCreatureAction_NymphTeleportLimboBase::CCreatureAction_NymphTeleportLimboBase(CThingCreatureBase&, CThingCreatureBase&) -- base CCombatActionBase(owner, thing, 150, zeroed CSoundPair)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CA7C0, oracle length 58 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  sub esp,8 ; mov edx,[thing] ; xor eax,eax ; push esi ; mov [esp+4],eax ; mov [esp+8],eax ; lea eax,[esp+4] ; push eax ; mov esi,ecx ; mov ecx,[owner] ; push 0x96 ; push ecx ; push edx ; mov ecx,esi ; call CCombatActionBase::CCombatActionBase ; mov dword ptr [esi],offset CCreatureAction_NymphTeleportLimboBase::`vftable' ; mov eax,esi ; pop esi ; add esp,8 ; ret 8
// Two-argument combat-action constructor: the base @ 0x00857F30 takes the owner, the thing,
// the action code 150 (0x96) and a two-dword sound pair built zeroed on the stack by its inline
// constructor; then this class's vtable (0x01282754, rtti-vtables.tsv).
// One of 14 bodies of this shape.
// TU: thin row of 0x008CA780, whose file holds the four constructors of these classes, as combat_action_nymph.obj does in both PDBs. No code of its own.
#include "../src/compiled/00/8c/CCreatureActionNymphTeleportLimboBase_CCreatureActionNymphTeleportLimboBase_008ca780.cpp"
