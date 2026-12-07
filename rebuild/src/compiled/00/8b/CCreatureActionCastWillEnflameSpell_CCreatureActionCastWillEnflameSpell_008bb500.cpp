// CCreatureAction_CastWillEnflameSpell::CCreatureAction_CastWillEnflameSpell(CThingCreatureBase&, CThing*, bool, long) -- the out-of-line constructor: CCombatActionBase(creature, 150, CSoundPair()),
//   the vtable, Level / IsZTargetting, the base target pointer assigned from a converting CIntelligentPointer<CThing> temporary, then SetCombatAnimation("ST_RELEASE_ENFLAME")
// Leaf: ??0CCreatureAction_CastWillEnflameSpell@@QAE@AAVCThingCreatureBase@@PAVCThing@@_NJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BB500, 171 bytes (+ int3 padding), thiscall, `ret 10h`; vtable 0x0127B9DC.
// Name: Ego_r.pdb 0x008F3A40 + FableWin.pdb 0x02A17110 ??0CCreatureAction_CastWillEnflameSpell@@QAE@AAVCThingCreatureBase@@PAVCThing@@_NJ@Z (public, user-declared).
// Callees: ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@JABVCSoundPair@@@Z 0x00858030, CBaseIntelligentPointer ctor 0x00A01B10 / SetPItem 0x00A01B90 /
//   GetPItem 0x00A01B50 / dtor 0x00A01C10 (the temporary's vtable CIntelligentPointer<CThing> 0x01238C6C), CCharString ctor 0x0099EBF0 / dtor 0x0099EAE0
//   ("ST_RELEASE_ENFLAME" @ 0x0127B9C0), ?SetCombatAnimation@CCombatActionBase@@QAEXABVCCharString@@@Z 0x008574D0.
// Port + respell (agent BEH48, 2026-12-07, run uAC4): was the pointer form ??0CCreatureAction_CastWillEnflameSpell@@QAE@PAVCThingCreatureBase@@PAVCThing@@_NJ@Z over row-local CCharString / CSoundPair /
//   CIntelligentPointer / CCombatActionBase / class models; now the PDB reference form on the shared headers: engine/CCreatureAction_CastWillEnflameSpell.h
//   (FABLE_RETAIL_CCREATUREACTION_CASTWILLENFLAMESPELL_VIRTUAL_MODEL + the new declaration-only _VM_CTORS), CCombatActionBase.h (PTarget +0xA8) and
//   CIntelligentPointer.h (FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN: the inline assignment, GetPItem then SetPItem).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_MAZE_DEFENSIVE_MELEE_PASS27
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CCREATUREACTION_CASTWILLENFLAMESPELL_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_CASTWILLENFLAMESPELL_VM_CTORS
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CCreatureAction_CastWillEnflameSpell.h"

CCreatureAction_CastWillEnflameSpell::CCreatureAction_CastWillEnflameSpell(CThingCreatureBase& creature, CThing* target, bool zTargeting, long level)
    : CCombatActionBase(creature, 150, CSoundPair())
    , Level(level)
    , IsZTargetting(zTargeting)
{
    PTarget = CIntelligentPointer<CThing>(target);
    {
        CCharString name("ST_RELEASE_ENFLAME");
        SetCombatAnimation(name);
    }
}
