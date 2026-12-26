// Leaf: ??0CCreatureAction_BalverineBreakOffFromCombat@@QAE@AAVCThingCreatureBase@@0@Z
// CCreatureAction_BalverineBreakOffFromCombat::CCreatureAction_BalverineBreakOffFromCombat(CThingCreatureBase&, CThingCreatureBase&) -- base CCombatActionBase(owner, thing, 50, zeroed CSoundPair)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CCCD0, oracle length 55 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  sub esp,8 ; mov edx,[thing] ; xor eax,eax ; push esi ; mov [esp+4],eax ; mov [esp+8],eax ; lea eax,[esp+4] ; push eax ; mov esi,ecx ; mov ecx,[owner] ; push 0x32 ; push ecx ; push edx ; mov ecx,esi ; call CCombatActionBase::CCombatActionBase ; mov dword ptr [esi],offset CCreatureAction_BalverineBreakOffFromCombat::`vftable' ; mov eax,esi ; pop esi ; add esp,8 ; ret 8
// Two-argument combat-action constructor: the base @ 0x00857F30 takes the owner, the thing,
// the action code 50 (0x32) and a two-dword sound pair built zeroed on the stack by its inline
// constructor; then this class's vtable (0x01283BA4, rtti-vtables.tsv).
// One of 13 bodies of this shape.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_BALVERINEBREAKOFFFROMCOMBAT_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BALVERINEBREAKOFFFROMCOMBAT_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_BalverineBreakOffFromCombat.h"
CCreatureAction_BalverineBreakOffFromCombat::CCreatureAction_BalverineBreakOffFromCombat(CThingCreatureBase& owner, CThingCreatureBase& thing)
    : CCombatActionBase(owner, thing, 50, CSoundPair())
{
}
