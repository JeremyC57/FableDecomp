// CCreatureAction_SummonerCharge::CCreatureAction_SummonerCharge(CThingCreatureBase&, CThing&) -- base CCombatActionBase(creature, target, 150, zeroed CSoundPair)
// Leaf: ??0CCreatureAction_SummonerCharge@?A0x
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009702D0, oracle length 58 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  sub esp,8 ; mov edx,[thing] ; xor eax,eax ; push esi ; mov [esp+4],eax ; mov [esp+8],eax ; lea eax,[esp+4] ; push eax ; mov esi,ecx ; mov ecx,[owner] ; push 0x96 ; push ecx ; push edx ; mov ecx,esi ; call CCombatActionBase::CCombatActionBase ; mov dword ptr [esi],offset CCreatureAction_SummonerCharge::`vftable' ; mov eax,esi ; pop esi ; add esp,8 ; ret 8
// Two-argument combat-action constructor: the base @ 0x00857F30 takes the owner, the thing,
// the action code 150 (0x96) and a two-dword sound pair built zeroed on the stack by its inline
// constructor; then this class's vtable (0x012971EC, rtti-vtables.tsv).
// One of 14 bodies of this shape.
// Identity: ??0CCreatureAction_SummonerCharge@?A0x0ef6cb01@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z (FableWin.pdb; the debug body of CAIStateGroup_SummonerCharge::Update
//   calls it, retail expands it there, 0x0096FF10). The row had a global class with pointer parameters.
// Model: the shared class of engine/CAIStateGroup_SummonerCharge.h.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_SUMMONERCHARGE_ACTIONS
#include "fable_string.h"
#include "engine/CSoundPair.h"
#include "engine/CAIStateGroup_SummonerCharge.h"

namespace {
CCreatureAction_SummonerCharge::CCreatureAction_SummonerCharge(CThingCreatureBase& creature, CThing& target)
    : CCombatActionBase(creature, target, 150, CSoundPair())
{
}
}   // namespace
