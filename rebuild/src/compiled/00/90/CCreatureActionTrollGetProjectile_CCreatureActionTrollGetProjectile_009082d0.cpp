// Leaf: ??0CCreatureAction_TrollGetProjectile@@QAE@AAVCThingCreatureBase@@0@Z
// CCreatureAction_TrollGetProjectile::CCreatureAction_TrollGetProjectile(CThingCreatureBase&, CThingCreatureBase&) -- base CCombatActionBase(owner, thing, 150, zeroed CSoundPair), then the name "PROJECTILE_ATTACK_GET_ROCK" through the setter @ 0x008574D0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009082D0, oracle length 95 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  sub esp,8 ; mov edx,[thing] ; xor eax,eax ; push esi ; mov [esp+4],eax ; mov [esp+8],eax ; lea eax,[esp+4] ; push eax ; mov esi,ecx ; mov ecx,[owner] ; push 0x96 ; push ecx ; push edx ; mov ecx,esi ; call CCombatActionBase::CCombatActionBase ; push -1 ; push offset lit ; lea ecx,[esp+1Ch] ; mov dword ptr [esi],offset vftable ; call CCharString::CCharString ; lea eax,[esp+14h] ; push eax ; mov ecx,esi ; call setter ; lea ecx,[esp+14h] ; call CCharString::~CCharString ; mov eax,esi ; pop esi ; add esp,8 ; ret 8
// Two-argument combat-action constructor: the base @ 0x00857F30 takes the owner, the thing,
// the action code 150 (0x96) and a two-dword sound pair built zeroed on the stack by its inline
// constructor; then this class's vtable (0x0128E8E4, rtti-vtables.tsv) and a scoped CCharString passed to the setter @ 0x008574D0 (its manifest label is propagated).
// One of 11 bodies of this shape.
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
#define FABLE_RETAIL_CCREATUREACTION_TROLLGETPROJECTILE_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_TROLLGETPROJECTILE_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_TrollGetProjectile.h"
CCreatureAction_TrollGetProjectile::CCreatureAction_TrollGetProjectile(CThingCreatureBase& owner, CThingCreatureBase& thing)
    : CCombatActionBase(owner, thing, 150, CSoundPair())
{
    {
        CCharString name("PROJECTILE_ATTACK_GET_ROCK", -1);
        SetCombatAnimation(name);
    }
}
