// CCombatActionBase::CCombatActionBase(CThingCreatureBase& owner, long actionCode, const CSoundPair& sound) -- the untargeted combat action base: creature-action base (owner, sounds, priority 100, action code), null target/camera pointers, empty strike-event list, no animations, strike index -1; the target is reset to NULL and the strike state initialised (HasResetMeleeCombatAbilityEffects is left unset)
// Leaf: ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@JABVCSoundPair@@@Z
// NF123 (2026-11-20, q6404): in-place respell of this row's own models: the constructor takes the creature by reference (Ego_r.pdb 0x00838DD0 +
//   FableWin.pdb 0x02823C60 ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@JABVCSoundPair@@@Z; engine/CCombatActionBase.h SOUNDCTOR), and so
//   does its base CCreatureActionBase(CThingCreatureBase&, const CSoundPair&, long, long) 0x00693C70 (Ego_r 0x0051B2E0 + FableWin 0x01DB5A50
//   ??0CCreatureActionBase@@QAE@AAVCThingCreatureBase@@ABVCSoundPair@@JJ@Z; the landed 0x008435B0 binds it). Both were PAV.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00858030, 244 bytes (`ret 0Ch`). Own vtable 0x01259E44.
// Callees: CCreatureActionBase::CCreatureActionBase(CThingCreatureBase&, const CSoundPair&, long, long) @ 0x00693C70,
//          CBaseIntelligentPointer ctor @ 0x00A01B10 / GetPItem @ 0x00A01B50 / SetPItem @ 0x00A01B90 / dtor @ 0x00A01C10,
//          malloc @ 0x00BFEA0E (the STLport list header node), ClearCombatActionVariables @ 0x008561C0.
// Vtables: CIntelligentPointer<CThing> 0x01238C6C, CIntelligentPointer<const CThing> 0x01237F1C.
// Layout (retail 0x114 bytes; Ego_r.pdb names, STLport list = 4 bytes and vector = 12): PTarget +0xa8, PCameraPoint +0xb0,
//          PMeleeAbilityDef +0xb8, StrikeEvents +0xbc, SentMissedEvent +0xdf, HasResetMeleeCombatAbilityEffects +0xe0,
//          CombatAnimations +0xf0, ActiveStrikeEventIndex +0xfc, LastWeaponUsedInStrike +0x100.
// Shape: the landed sibling constructor CCombatActionBase(long) @ 0x00857E40 verbatim apart from the base
//          call and the PTarget temporary (built, read through GetPItem, destroyed); the base arguments are pushed right to
//          left (action code, 100, the sound pair reference, the owner). Callers: the derived combat actions (e.g. the landed
//          CCreatureAction_BanditKingStuck 0x008C94D0 -> 0x00857F30; 0x00858030 from the action-code-50/254 actions).
// Class (account C, 2026-12-26): the shared headers in place of the local copies; the class table 0x01259E44 has retail's 81 slots.
#define FABLE_RETAIL_CCREATUREACTIONBASE_PRIORITYCTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_CLEARCOMBATACTIONVARIABLES
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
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
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_PRIORITYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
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

CCombatActionBase::CCombatActionBase(CThingCreatureBase& creature, long priority, const CSoundPair& sound)
    : CCreatureActionBase(creature, sound, 100, priority)
    , SentMissedEvent(false)
    , ActiveStrikeEventIndex(-1)
    , LastWeaponUsedInStrike(0)
{
    PTarget = CIntelligentPointer<CThing>(0);
    ClearCombatActionVariables();
}
