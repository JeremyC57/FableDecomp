// CCreatureAction_UndeadIdleUnderground::CCreatureAction_UndeadIdleUnderground(CThingCreatureBase*) -- base CCombatActionBase(owner, 50, zeroed CSoundPair)
// Leaf: ??0CCreatureAction_UndeadIdleUnderground@@QAE@AAVCThingCreatureBase@@@Z
// Name fix (NF34, 2026-11-16): Ego_r.pdb + FableWin.pdb take the owner by reference (??0..@@QAE@AAVCThingCreatureBase@@@Z); the base call keeps its landed declaration.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0074DD20, oracle length 50 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  sub esp,8 ; xor eax,eax ; push esi ; mov [esp+4],eax ; mov [esp+8],eax ; lea eax,[esp+4] ; push eax ; mov esi,ecx ; mov ecx,[esp+14h] ; push 0x32 ; push ecx ; mov ecx,esi ; call CCombatActionBase::CCombatActionBase ; mov dword ptr [esi],offset vftable ; mov eax,esi ; pop esi ; add esp,8 ; ret 4
// Combat-action constructor: the base @ 0x00858030 takes the owner, the action code 50 (0x32)
// and a two-dword sound pair built zeroed on the stack by its inline constructor (register-zeroed
// stores: an embedded object's inline ctor), then this class's vtable (0x0126908C,
// rtti-vtables.tsv).
// One of 6 bodies of this shape.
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
#define FABLE_RETAIL_CCREATUREACTION_UNDEADIDLEUNDERGROUND_RTTI_DECLS
#define FABLE_RETAIL_CCREATUREACTION_UNDEADIDLEUNDERGROUND_RTTI_DECLS2
#define FABLE_RETAIL_VT_CCREATUREACTION_UNDEADIDLEUNDERGROUND
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_UndeadIdleUnderground.h"
CCreatureAction_UndeadIdleUnderground::CCreatureAction_UndeadIdleUnderground(CThingCreatureBase& creature)
    : CCombatActionBase(creature, 50, CSoundPair())
{
}
