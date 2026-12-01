// CCreatureAction_BanditKingAttack::IsToCauseRecoil() const -- recoil unless the force flag is clear and the live target is in front of the creature
// Leaf: ?IsToCauseRecoil@CCreatureAction_BanditKingAttack@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C8080, length 87 bytes. Vtable slot 46 of CCreatureAction_BanditKingAttack (0x01281B0C).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PTarget at +0xa8 twice for the alive test, then PCreature at
// +8 and PTarget again for the comparison), CompareActorRotations(CThingCreatureBase*, CThing*) @ 0x008C7E50 (__fastcall
// free function: creature in ecx, target in edx; bool).
// Shape: the ForceCauseRecoil byte (`mov al ; test al,al`) short-circuits to true first; the landed IS_THING_ALIVE idiom
// (pointer set, dead bit +0x91 bit 0 clear), then the creature in a named local (fetched BEFORE the target argument:
// a plain argument list evaluates right to left and would fetch the target first), the compare's false path falls
// through to `mov al,1`, its true path returns `xor al,al` -- a bool result. PTarget is the CCombatActionBase
// member at +0xa8 (retail CCreatureActionBase is 0xa8 bytes; the PDB build has it at +0xb4).
// NF565 (2026-12-01, NF554 slot-named row, slot 46 of vftable 0x01281B0C): onto engine/CCreatureAction_BanditKingAttack.h (VIRTUAL_MODEL), the PDB member ?IsToCauseRecoil@CCreatureAction_BanditKingAttack@@UBE_NXZ
//   (Ego_r.pdb + FableWin.pdb vftable twins name it at slot 46); NF563-2: retail slots 45 / 47 agree_pdb (evidence/identity/slots_pool.txt).
//   Was the row-local model's stand-in self ?IsToCauseRecoil@CCreatureAction_BanditKingAttack@@QBE_NXZ.
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE
#define FABLE_RETAIL_CCREATUREACTIONBASE_ACCESSORS
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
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
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_BanditKingAttack.h"

bool __fastcall CompareActorRotations(CThingCreatureBase* creature, CThing* target);   // 0x008C7E50

bool CCreatureAction_BanditKingAttack::IsToCauseRecoil() const
{
    if (!ForceCauseRecoil) {
        if (IS_THING_ALIVE(PTarget)) {
        CThingCreatureBase* creature = PCreature.Get();
        if (CompareActorRotations(creature, PTarget.Get()))
            return false;
    }
    }
    return true;
}
