// CCreatureAction_BanditKingStuck::CCreatureAction_BanditKingStuck(CThingCreatureBase*, CThing*, long, CThing*, CThing*) -- base CCombatActionBase(owner, target, 150, zeroed CSoundPair), own vtable (0x01281C54), TimesToLoop from the count, PStuckEffect / PObstruction set to the two things
// Leaf: ??0CCreatureAction_BanditKingStuck@@QAE@AAVCThingCreatureBase@@AAVCThing@@JPAV2@2@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C94D0, length 132 bytes (+ int3 padding).
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase*, CThing*, long, const CSoundPair&) @ 0x00857F30,
// CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 (twice), CBaseIntelligentPointer::SetPItem @ 0x00A01B90 (twice).
// Shape: the owner is loaded into edx before the frame registers are pushed; the sound pair is zeroed through eax and
// passed by reference; base arguments right to left (the pair, 0x96, the target, the owner). Then the init-list members in
// declaration order: the count word (sinks below the vtable store), the CIntelligentPointer<CThing> at +0x118 set from the
// LAST argument, and the one at +0x120 set from the fourth (base ctor @ 0x00A01B10, vtable 0x01238C6C, SetPItem each).
// `ret 14h`: five arguments.
// Layout: engine/CCreatureAction_BanditKingStuck.h has TimesToLoop +0x12c, PStuckEffect +0x130, PObstruction +0x138 (the PDB
// CCombatActionBase is 0x12c bytes; retail 0x114), so `this` is modelled locally at +0x114 / +0x118 / +0x120.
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
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGSTUCK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGSTUCK_POINTER_MEMBERS
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_BanditKingStuck.h"
CCreatureAction_BanditKingStuck::CCreatureAction_BanditKingStuck(CThingCreatureBase& creature, CThing& target, long timesToLoop, CThing* pObstruction, CThing* pStuckEffect)
    : CCombatActionBase(creature, target, 150, CSoundPair())
    , TimesToLoop(timesToLoop)
    , PStuckEffect(pStuckEffect)
    , PObstruction(pObstruction)
{
}
