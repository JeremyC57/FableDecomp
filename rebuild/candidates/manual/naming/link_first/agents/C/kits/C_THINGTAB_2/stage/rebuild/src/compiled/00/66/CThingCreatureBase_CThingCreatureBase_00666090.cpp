// CThingCreatureBase::CThingCreatureBase(unsigned long type) -- construct the physical thing with the given type, the game-object layer and the creature base's own members (null def / action / interaction pointers, empty containers and queued-action list, handedness 2, default flag bits)
// Leaf: ??0CThingCreatureBase@@QAE@K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00666090, 273 bytes, `ret 4`. Label correction: the catalog calls this row
//   "CTCDParticleEmitter::CTCDParticleEmitter"; the vtable it stores last, 0x0125AC0C, is CThingCreatureBase
//   (rtti-vtables.tsv); its callers are the derived creature ctors 0x0052AB26 / 0x00831F87.
// Callees: CThingPhysical::CThingPhysical(long type) @ 0x005296B0 (manifest "CTCDPhysicalObstruction" is propagated),
//   CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 (x3), malloc @ 0x00BFEA0E (the list header node).
// Vtables: CThingGameObject 0x01244F7C, CIntelligentPointer<CThing> 0x01238C6C, CIntelligentPointer<CThingCreatureBase>
//   0x0123E7D8, CThingCreatureBase 0x0125AC0C.
// Layout: Ego_r.pdb CThingCreatureBase (0x188) with the retail game-object base 0x18 narrower (see the landed
//   CThingDeadCreature ctor 0x00835C20) and the retail STLport containers (12-byte vectors, 4-byte list head):
//   LastMessageEventICreatedID +0xd0, CombatCollisionDebugGraphics +0xd4, PDef +0xe0, ShotAccuracyPercentage +0xe4,
//   InitialPos +0xe8, PLastAttackedByCreature +0xf4, WFLastAttackedByCreature +0xfc, PCurrentAction +0x100,
//   PQueuedActions +0x108, MovementVector +0x10c, HeadPosOffset +0x118, IdleCounter +0x124, TurnSpeed +0x128,
//   PCreatureInteraction +0x12c, PTCModeManager +0x134, PreviousActionHandedness +0x138, ..WF +0x13c, BodyReorienter
//   +0x140, CombatDebugGraphics +0x144, PItemToUnsheatheAfterCutscene +0x150, DebugText +0x158, flag bits +0x15c..+0x15e.
//   Classes: engine/CThingCreatureBase.h over engine/CThingGameObject.h (account C, 2026-12-26; before, a local model).
// Shape: CThingGameObject's ctor inline (vtable store after the base call, its member pointer), the derived vtable store,
//   then the init list in declaration order through one zero register (edi); the list head is zeroed then given its
//   16-byte self-linked header node; the flag bits are body assignments merged into whole-byte stores.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHING_CLASSTYPE_CTOR
#define FABLE_RETAIL_CTHING_OPERATORDELETE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEEFFECTS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_CTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT_CTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT_LEVELSCRIPT
#define FABLE_RETAIL_CTHINGBODYREORIENTER_DTOR_DECL
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ONDIE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ONKILL
#define FABLE_RETAIL_CTHINGCREATUREBASE_SAVE
#define FABLE_RETAIL_CTHINGCREATUREBASE_WORLDUPDATE
#define FABLE_RETAIL_CTHINGCREATUREBASE_LEVELSCRIPT
#define FABLE_RETAIL_CTHINGCREATUREBASE_CONSTRUCT
#define FABLE_RETAIL_CTHINGCREATUREBASE_ONCOLLISION
#define FABLE_RETAIL_CREATURE_ONCREATE_PASS27
#define FABLE_RETAIL_CTHINGCREATUREBASE_TYPED_MEMBERS
#define FABLE_RETAIL_CTHINGCREATUREBASE_OVERRIDES
#define FABLE_RETAIL_CTHINGCREATUREBASE_CTOR
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#define FABLE_SIZE_DELETING_DTOR_ITEM CThingCreatureBase   // its deleting destructor 0x004D6915 is size code
#include "engine/CIntelligentPointer_SizeDeletingDtor.h"
#include "engine/CThingCreatureBase.h"

CThingCreatureBase::CThingCreatureBase(unsigned long type)
    : CThingGameObject(type)
    , LastMessageEventICreatedID(0)
    , ShotAccuracyPercentage(0)
    , WFLastAttackedByCreature(0)
    , TurnSpeed(0)
    , PTCModeManager(0)
    , PreviousActionHandedness(HANDED_NONE)
    , PreviousActionHandednessWF(0)
    , DebugText(0)
{
    CurrentlyFrameUpdating = false;
    Blinking = false;
    MeleeAttacker = false;
    MeleeAttacked = false;
    LeaveDeadBodyOverride = true;
    LeaveExperienceOrbsOverride = true;
    FollowHeroThroughTeleporters = false;
    HeadPosCached = false;
    UseMovementInActions = true;
    UpdateMovementVectorThisFrame = true;
    AbortingCurrentAction = false;
    DemonDoor = false;
    Oracle = false;
    HadFacingAngleYZSetByBodyOrientation = false;
    UnderInfluenceOfEpicSpell = false;
    HiddenOnMiniMap = false;
    IsShowingDebugInfo = false;
}