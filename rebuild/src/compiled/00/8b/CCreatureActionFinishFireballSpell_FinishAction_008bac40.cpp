// CCreatureAction_FinishFireballSpell::FinishAction() -- base FinishAction; reset the creature's 0xA7 component (flag and
// counter), set the 0x9D component's flag, drop combination animations 1 and 0x23, remove creature mode 0x19 unless the
// player auto-faces, and re-equip the item taken out (fast unsheathe to the combat pose) when it still lives
// Leaf: ?FinishAction@CCreatureAction_FinishFireballSpell@@UAEXXZ
// Naming (NF449 gen, 2026-11-25): callee-only respell of this row's base / member construct calls to the PDB constructor spelling
//   (T1 tracker; target self rows' Leaf): the row's own bodiless model ctor takes the PDB parameter types, call sites pass *x:
//   0x0069F0F0 ??0CCreatureAction_UnsheatheItemFromInventory@@QAE@AAVCThingCreatureBase@@ABVCCharString@@AAVCThing@@JJPAVCCreatureActionBase@@@Z (was ??0CCreatureAction_UnsheatheItemFromInventory@@QAE@PAVCThing@@ABVCCharString@@0JJPAVCCreatureActionBase@@@Z)
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Name fix (agentNF6 2026-11-10): CThingCreatureBase::SetCurrentAction 0x006644F0 is ?SetCurrentAction@CThingCreatureBase@@QAE_NABVCCreatureActionBase@@@Z (Ego_r.pdb / FableWin.pdb): a CThingCreatureBase member, bool, the action by const reference.
// NF565 (2026-12-01, NF554 slot-named row, slot 4 of vftable 0x0127E1FC): onto engine/CCreatureAction_FinishFireballSpell.h (VIRTUAL_MODEL)
//   over the MELEE CCombatActionBase with FULL_MEMBERS (PCreature +0x08, PItemRemoved +0x2C), the 0x0087EBD0 include recipe; the PDB member
//   ?FinishAction@CCreatureAction_FinishFireballSpell@@UAEXXZ (Ego_r.pdb + FableWin.pdb twins at slot 4); NF563-2: retail slots 3 / 5 agree_pdb.
//   Was the row-local model's stand-in self ?FinishAction@CCreatureAction_FinishFireballSpell@@QAEXXZ.
//   Callees (R499-2, same unit): the base call ?FinishAction@CCombatActionBase@@MAEXXZ (FINISHACTION opt-in; was the stand-in QAEXXZ), the
//   animation component's ?GetAnimation@CTCAnimationComplex@@QAEAAVCAnimateThing@@XZ (0x0070B460, Ego_r + FableWin; was the stand-in
//   ?GetAnimation@CTCAnimation@@QAEPAVCAnimateThing@@XZ), the temporary's ??1CCreatureAction_UnsheatheItemFromInventory@@UAE@XZ (engine
//   header; was QAE). The 0xA7 component is engine/CTCSpecialAbilities.h (UnLockAbilitiyMutex: AbilityMutexLock = false, CurrentAbility = 0),
//   the auto-face test is CPlayer::IsZTargeting (+0x20A, FableWin); interface 0x9D keeps HEAD's descriptive CTC9D model (class not identified).
#define FABLE_RETAIL_CCREATUREACTION_FINISHFIREBALLSPELL_VIRTUAL_MODEL
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CTCANIMATIONCOMPLEX_GETANIMATION_PASS26
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTCSPECIALABILITIES_FULL
#define FABLE_RETAIL_LOOK_HEAD_ANIM
#define FABLE_RETAIL_TALK_UPDATE_PASS29
#define FABLE_RETAIL_CTHING_PEEKPLAYER
#define FABLE_RETAIL_CTCUNHOLYPOWER_CANCELFORCUTSCENE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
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
#include "engine/CPlayer.h"
#include "engine/CTCSpecialAbilities.h"
#include "engine/CAnimateThing.h"
#include "engine/CTCAnimationComplex.h"
#include "engine/CCreatureAction_UnsheatheItemFromInventory.h"
#include "engine/CCreatureAction_FinishFireballSpell.h"

struct CTC9D {                                        // interface 0x9D
    unsigned char _pad[0x7c];
    bool          m_flag;                             // +0x7c
};

void CCreatureAction_FinishFireballSpell::FinishAction()
{
    CCombatActionBase::FinishAction();
    CTCSpecialAbilities* abilities;
    if (PCreature->GetTC(&abilities))
        abilities->UnLockAbilitiyMutex();
    CTC9D* c9d;
    if (PCreature->GetTC((ETCInterfaceType)0x9d, &c9d))
        c9d->m_flag = true;
    CTCAnimationComplex* animation;
    if (PCreature->GetTC(&animation)) {
        CAnimateThing& anim = animation->GetAnimation();
        anim.RemoveCombinationAnimsOfType(1);
        anim.RemoveCombinationAnimsOfType(0x23);
    }
    if (!PCreature->PeekPlayer().IsZTargeting()) {
        CTCCreatureModeManager* modes;
        if (PCreature->GetTC(&modes))
            modes->RemoveMode(0x19);
    }
    if (IS_THING_ALIVE(PItemRemoved)) {
        CCharString name("ST_ABILITY_FAST_UNSHEATHE_TO_COMBAT_POSE");
        PCreature->SetCurrentAction(CCreatureAction_UnsheatheItemFromInventory(*PCreature, name, *PItemRemoved, 100, 250, 0));
    }
}
