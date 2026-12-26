// CCombatActionBase::CCombatActionBase(long) -- the melee/combat action base: creature-action base with priority 100, null target/camera pointers, empty strike-event list, no animations, strike index -1; then the target is reset and the strike state initialised
// Leaf: ??0CCombatActionBase@@IAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00857E40, 240 bytes (`ret 4`). Own vtable 0x01259E44.
// Callees: CCreatureActionBase::CCreatureActionBase(long, long) @ 0x00693DC0, CBaseIntelligentPointer ctor
//          @ 0x00A01B10 / GetPItem @ 0x00A01B50 / SetPItem @ 0x00A01B90 / dtor @ 0x00A01C10, malloc @ 0x00BFEA0E
//          (the STLport list header node), ResetStrikeState @ 0x008561C0 (manifest "CV_ChickenKickingScript::Init"
//          is propagated; it is a CCombatActionBase member; its name is descriptive).
// Vtables: CIntelligentPointer<CThing> 0x01238C6C, CIntelligentPointer<const CThing> 0x01237F1C.
// Layout (retail; Ego_r.pdb names, STLport list = 4 bytes and vector = 12): PTarget +0xa8, PCameraPoint +0xb0,
//          PMeleeAbilityDef +0xb8, StrikeEvents +0xbc, SentMissedEvent +0xdf, HasResetMeleeCombatAbilityEffects +0xe0,
//          CombatAnimations +0xf0, ActiveStrikeEventIndex +0xfc, LastWeaponUsedInStrike +0x100.
// Shape: members built in declaration order (default intelligent pointers, the def pointer and the list's null node word,
//          the vector's end-of-storage word),
//          then the self-linked header node); the body assigns PTarget from a NULL temporary (built, read through
//          GetPItem, destroyed) and calls ResetStrikeState.
// Class (account C, 2026-12-26): the shared headers in place of the local copies; the class table 0x01259E44 has retail's 81 slots.
#define FABLE_RETAIL_CCREATUREACTIONBASE_PRIORITYCTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_RESETSTRIKESTATE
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

CCombatActionBase::CCombatActionBase(long priority)
    : CCreatureActionBase(100, priority)
    , SentMissedEvent(false)
    , HasResetMeleeCombatAbilityEffects(false)
    , ActiveStrikeEventIndex(-1)
    , LastWeaponUsedInStrike(0)
{
    PTarget = CIntelligentPointer<CThing>(0);
    ResetStrikeState();
}
