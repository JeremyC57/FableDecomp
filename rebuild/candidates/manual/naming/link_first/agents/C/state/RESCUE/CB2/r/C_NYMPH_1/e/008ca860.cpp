// CCreatureAction_NymphTeleportOutOfLimbo::CCreatureAction_NymphTeleportOutOfLimbo(CThingCreatureBase*, const C3DVector*) -- base CCombatActionBase(owner, 150, zeroed CSoundPair), own vtable (0x01282A04), the destination at +0x114 copied from the argument or, when it is null, from the owner's position
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CA860, length 96 bytes.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030, CThing::GetPosition @ 0x004C73D0 (thiscall, no arguments; returns the position by pointer).
// Shape: the null test of the vector argument straddles the vtable store (init-list member after the base), the three floats are copied one register each.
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
#define FABLE_RETAIL_CCREATUREACTION_NYMPHTELEPORTLIMBOBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_NYMPHTELEPORTLIMBOBASE_CONSTRUCTORS
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_CCREATUREACTION_NYMPHTELEPORTOUTOFLIMBO_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_NymphTeleportOutOfLimbo.h"
CCreatureAction_NymphTeleportOutOfLimbo::CCreatureAction_NymphTeleportOutOfLimbo(CThingCreatureBase& owner, const C3DVector* newPos)
    : CCreatureAction_NymphTeleportLimboBase(owner)
    , NewPos(newPos ? *newPos : owner.GetPos())
{
}
