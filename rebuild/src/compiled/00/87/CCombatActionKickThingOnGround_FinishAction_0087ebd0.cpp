// CCombatAction_KickThingOnGround::FinishAction() -- when the kicked thing is still alive, unlink kicker and target from each other's interface-0x4D component, then the base FinishAction
// Leaf: ?FinishAction@CCombatAction_KickThingOnGround@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0087EBD0, 218 bytes, virtual FinishAction (vftable 0x01277D3C slot 4).
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CVectorMap::LowerBound 0x0040F020 (the inlined GetTC<CTCSolidToThing>),
//   CTCSolidToThing::RemoveThingNotSolidTo 0x00770F20, CCombatActionBase::FinishAction 0x00859A20.
// NF563 (2026-12-01, NF554-1 slot-named row, slot 4): onto engine/CCombatAction_KickThingOnGround.h's FABLE_RETAIL_CCOMBATACTION_KICKTHINGONGROUND_VIRTUAL_MODEL
//   branch (public virtual, slot 4: the Ego_r.pdb / FableWin.pdb spelling ?FinishAction@CCombatAction_KickThingOnGround@@UAEXXZ; the retail
//   branch declares it protected, MAEXXZ) over the MELEE CCombatActionBase (PCreature +0x08, PTarget +0xA8), in the landed slot 3 row
//   0x0087F3A0's include recipe. Second check (NF542-2): Ego_r's twin 0x008423B0 makes retail's call sequence (GetPItem x3, LowerBound,
//   GetPItem, RemoveThingNotSolidTo, GetPItem, LowerBound, GetPItem, RemoveThingNotSolidTo, CCombatActionBase::FinishAction last).
//   Was the row-local stand-in ?FinishAction@CCombatAction_KickThingOnGround@@QAEXXZ.
//   The base call is the protected virtual ?FinishAction@CCombatActionBase@@MAEXXZ (Ego_r.pdb; 0x00859A20's landed self), declared by the
//   FINISHACTION opt-in; without it the qualified call spelled CCreatureActionBase::FinishAction (0x00694430's self) at 0x00859A20.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE
#define FABLE_RETAIL_CCREATUREACTIONBASE_ACCESSORS
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION   // the protected virtual ?FinishAction@CCombatActionBase@@MAEXXZ (0x00859A20 self) for the base call
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_CHILD
#define FABLE_RETAIL_CTHINGDEADCREATURE_ANIMATION
#define FABLE_RETAIL_CTHINGDEADCREATURE_GETANIMATIONFILTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CAPPEARANCEDEF_SIZE_BODY   // NF357: GetSubDef<CAppearanceDef> pick-any copy = size-mode owner 0x0042B0A2 (scaffolding, not retail)
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD   // NF346: GetDef<T> copies = retail (the re-reading SetDynamicCast, owner 0x0066C340; as 0x0066B370)
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_DOT_XY_THEN_Z
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_XY_THEN_Z
#define FABLE_RETAIL_C3DVECTOR_TO2D
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CANIMATIONSET_ANIMEXISTS
#define FABLE_RETAIL_CANIMATIONSET_ANIMS
#define FABLE_RETAIL_CANIMFILTER
#define FABLE_RETAIL_CKICKABLEDEF
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_ADDEVENT
#define FABLE_RETAIL_CTCANIMATINGOBJECT_PLAYANIMATION
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_EHEROTRAINABLESTATTYPE
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_INIT
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_CREATE
#define FABLE_RETAIL_CWORLD_PEEKDEFINITIONMANAGER
#define FABLE_RETAIL_CHITPARAMETERS_CTOR
#define FABLE_RETAIL_CHITPARAMETERS_LOCATIONCTOR
#define FABLE_RETAIL_CTHINGCREATUREBASE_SETATTACKEDBYCREATURE
#define FABLE_RETAIL_CTHINGOBJECT_RESETDIEOFFTIMER
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_INIT_POSITION
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHINGSHOTDEF_DEFSTRING
#define FABLE_RETAIL_CCOMBATACTION_KICKTHINGONGROUND_VIRTUAL_MODEL
#define FABLE_RETAIL_CTCSOLIDTOTHING
#define FABLE_RETAIL_CTCSOLIDTOTHING_REMOVETHINGNOTSOLIDTO
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/ThingAlive.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CWorld.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingObject.h"
#include "engine/CThingDeadCreature.h"
#include "engine/CAnimationEntry.h"
#include "engine/CAppearanceDef.h"
#include "engine/CAnimFilterNoGroup.h"
#include "engine/CKickableDef.h"
#include "engine/CThingShotDef.h"
#include "engine/CHitParameters.h"
#include "engine/NEntityEvents_CEventKicked.h"
#include "engine/CTCEntityEvents.h"
#include "engine/CTCAnimatingObject.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CTCHeroOpinionDeedLog.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CTCRotate.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/NThingShot_CTCShotDefinitionBase.h"
#include "engine/GFFloatRandom.h"
#include "engine/CTCSolidToThing.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCombatAction_KickThingOnGround.h"

void CCombatAction_KickThingOnGround::FinishAction()
{
    if (IS_THING_ALIVE(PTarget)) {
        CTCSolidToThing* kicker_solid;
        if (PCreature->GetTC(&kicker_solid))
            kicker_solid->RemoveThingNotSolidTo(PTarget.Get());
        CTCSolidToThing* target_solid;
        if (PTarget->GetTC(&target_solid))
            target_solid->RemoveThingNotSolidTo(PCreature.Get());
    }
    CCombatActionBase::FinishAction();
}
