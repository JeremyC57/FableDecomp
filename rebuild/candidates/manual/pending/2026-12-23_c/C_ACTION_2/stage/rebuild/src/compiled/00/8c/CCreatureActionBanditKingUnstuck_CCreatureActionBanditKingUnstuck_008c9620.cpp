// CCreatureAction_BanditKingUnstuck::CCreatureAction_BanditKingUnstuck(CThingCreatureBase&) -- base CCombatActionBase(owner, 150, zeroed CSoundPair), own vtable (0x01281D9C), the flag at +0x115 set
// Leaf: ??0CCreatureAction_BanditKingUnstuck@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C9620, length 60 bytes.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030.
// Shape: the sound pair is built zeroed on the stack by its inline constructor (register-zeroed stores before the base call);
// the byte at +0x115 is stored after the vtable (a body assignment, or an init-list member after the base: same bytes).
// The chunk label "CCreatureAction_SheatheWeapons" is propagated: the vtable 0x01281D9C is CCreatureAction_BanditKingUnstuck
// (rtti-vtables.tsv), whose (owner, target) constructor @ 0x008C95B0 clears the same byte. `ret 4`: one argument.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's 81 slots.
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
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGUNSTUCK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGUNSTUCK_NATURAL
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGUNSTUCK_CREATURE_CTOR_INLINE
#define FABLE_RETAIL_VT_CCREATUREACTION_BANDITKINGUNSTUCK
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_BanditKingUnstuck.h"
namespace {
#pragma inline_depth(0)
void* ReferenceConstructor(CThingCreatureBase& creature) { return new CCreatureAction_BanditKingUnstuck(creature); }   // Fidelity: scaffolding, not retail; unused: the constructor is inline in the class: this makes the compiler write its copy
#pragma inline_depth()
}
