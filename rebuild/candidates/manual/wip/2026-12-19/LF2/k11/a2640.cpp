// CTCWillLightning::FrameUpdate() -- one frame of the will-lightning spell: drop the initialised flag when a beam homed on the caster lost its target and re-initialise, run the AI hold-down countdown and the will-button timer, advance the clock, deactivate on a dead caster or a released button, restart missing hand effects, run the state machine (activating / active build-up actions and facing, the deactivating release action, the dead clean-up that unlocks the ability mutex and removes the component), then while active reload the combat timer, charge stamina, make noise, top up the random main beams and frame-update the beams, erasing the dead ones
// Leaf: ?FrameUpdate@CTCWillLightning@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007A2640, 1636 bytes (+ the 5-entry state jump table 0x007A2C90 inside that extent), thiscall, plain `ret`,
//   frame 0x57c (five 0x114-byte creature-action temporaries: four CCreatureAction_BuildUpWillLightningSpell, one Release).
// Identity: Ego_r.pdb 0x007A7F60 / FableWin.pdb 0x026B66D0 ?FrameUpdate@CTCWillLightning@@UAEXXZ; slot 9 (CTCBase::FrameUpdate) of the
//   CTCWillLightning vtable 0x0126C724. Structure, names and statement order from the FableWin donor (tools/fw.py): the beam loop's
//   IsNull / IS_THING_ALIVE(m_tcpHome) / `== GetParentThing()` / IsTargetValid chain, QIsAICasting + SetAIHoldingDown, GetConstantFPS,
//   GetCurrentButtonHeldState, ChangeState, GetType()==1 before each action, GetPhysicsTC()->SetFacingAngleXY((target - player).GetAngleXY()),
//   GetTC<CTCSpecialAbilities> + UnLockAbilitiyMutex, RemoveTC, IsInactive, GetTC<CTCHeroStats> + ModifyStaminaBy + GetStamina,
//   MakeNoise("SIMPLE_NOISE"), list::size, MakeRandomBeam(i & 1), the beam CCountedPointer copy + FrameUpdate(player, GetWorldSeed()) + erase.
// Callees (retail): CBaseIntelligentPointer::GetPItem 0x00A01B50; CLightningBeam::IsTargetValid 0x0079FD90 (respelt in this kit);
//   InitialiseBeams 0x007A16F0; CWillButtonHelperTimer::FrameUpdate 0x008EDDD0; Deactivate 0x007A0310; StartHandEffects 0x007A00E0;
//   CCreatureAction_BuildUpWillLightningSpell ctor 0x008BCB80 (by reference, both PDBs; respelt in LF2_WLCTOR_1); CThingCreatureBase::SetCurrentAction
//   0x006644F0; ~CCombatActionBase 0x0062E900 (the actions' implicit destructors); CThing::GetPos 0x004C73D0; __CIfmod 0x00BFEB28 (GetAngleXY);
//   AllBeamsInactive 0x0079F7A0; CCreatureAction_ReleaseWillLightningSpell ctor 0x008BCBE0; IS_THING_ALIVE<CIntelligentPointer<CThing> >
//   0x004CC340 (out of line for PItemRemoved only: VC7.1's choice, every other test is expanded); CIntelligentPointer<CThing> copy 0x004A9730;
//   CCreatureActionBase::SetPItemRemoved 0x0072D360; StopLoopingSound 0x007A0490; CVectorMap::LowerBound 0x0040F020 (the expanded GetTC);
//   CThing::RemoveTC 0x004C9840; _ftol 0x00BFEA70; CTCHeroStats::ModifyStaminaBy 0x0057B1DB; CCharString 0x0099EBF0 / 0x0099EAE0;
//   CThingCreatureBase::MakeNoise 0x00662110; MakeRandomBeam 0x007A1870; CTCBase::GetWorld 0x00686A70; CWorld::GetWorldSeed 0x0049D810;
//   CBaseIntelligentPointer ctor 0x00A01B10 / SetPItem 0x00A01B90 (the by-value player copy, vtable 0x0123E7D8); CLightningBeam::FrameUpdate
//   0x007A1B20; operator delete 0x00BFE9BC / free 0x00BFEA14 (the expanded list erase).
// Source notes: the stamina charge is m_fStaminaPerSecond / GetConstantFPS() (FableWin multiplies the field by a double 1.0 first; retail
//   `fild fps ; fdivr [esi+0C8h]` has no multiply, so the plain quotient is written). The button state is read once and tested by a
//   one-case switch (retail `mov eax,ebx ; sub eax,2 ; jne`, an `if` emits `cmp ebx,2`). The noise name is a scoped named CCharString (built
//   before the player's GetPItem, 0x007A2B44). list::size() is STLport's distance form (FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE: head in eax,
//   cursor in ecx, 0x007A2B70). FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32 makes the CIntelligentPointer<CThingCreatureBase> vtable
//   this TU emits for the player copy select the size-built scalar deleting destructor 0x004D6915 (pick-any copy graded EQ there).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C3DVECTOR_ANGLE_BODIES
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_CTCSPECIALABILITIES_FULL
#define FABLE_RETAIL_CTCSPECIALABILITIES_TURNCOAT
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_STAMINA
#define FABLE_RETAIL_CTCHEROSTATS_MODIFYSTAMINA
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_SETPITEMREMOVED
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_BUILDUPWILLLIGHTNINGSPELL_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BUILDUPWILLLIGHTNINGSPELL_VM_CTOR
#define FABLE_RETAIL_CCREATUREACTION_RELEASEWILLLIGHTNINGSPELL_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_RELEASEWILLLIGHTNINGSPELL_VM_CTOR
#define FABLE_RETAIL_CWILLBUTTONHELPERTIMER_STATE_INLINE
#define FABLE_RETAIL_CWILLBUTTONHELPERTIMER_AI_INLINE
#define FABLE_RETAIL_CTCWILLLIGHTNING_CLASS
#define FABLE_RETAIL_CTCWILLLIGHTNING_BEAM_FRAMEUPDATE
#define FABLE_RETAIL_CTCWILLLIGHTNING_BEAM_ACTIVATE_PASS26
#define FABLE_RETAIL_CTCWILLLIGHTNING_FRAMEUPDATE
#include <math.h>
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingGameObject.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/ThingAlive.h"
#include "engine/CCountedPointer.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/CTCSpecialAbilities.h"
#include "engine/CTCHeroStats.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_BuildUpWillLightningSpell.h"
#include "engine/CCreatureAction_ReleaseWillLightningSpell.h"
#include "engine/CTCWillLightning.h"
#include "engine/CSpecialAbilitiesLightningSpellDef.h"

void CTCWillLightning::FrameUpdate()
{
    if (BeamsInitialised) {
        for (std::list<CCountedPointer<CLightningBeam> >::iterator it = m_lbBeams.begin(); it != m_lbBeams.end() && BeamsInitialised; ++it) {
            if (!it->IsNull()) {
                CLightningBeam& beam = **it;
                if (IS_THING_ALIVE(beam.m_tcpHome) && beam.m_tcpHome == &GetParentThing() && !beam.IsTargetValid())
                    BeamsInitialised = false;
            }
        }
    }
    if (!BeamsInitialised && m_lsState != DEACTIVATINGCHILDREN && m_lsState != DEACTIVATING && m_lsState != DEAD)
        InitialiseBeams();
    if (m_tTimer.QIsAICasting()) {
        if (--AIHoldingDownTimer == 0)
            m_tTimer.SetAIHoldingDown(false);
    }
    m_tTimer.FrameUpdate();
    m_fTime += 1.0f / CMainGameComponent::GetConstantFPS();
    CWillButtonHelperTimer::EButtonHeldState state = m_tTimer.GetCurrentButtonHeldState();
    if (!IS_THING_ALIVE(m_cbpPlayer))
        Deactivate();
    switch (state) {
    case CWillButtonHelperTimer::JUST_RELEASED:
        Deactivate();
        break;
    }
    if (m_lsState != DEAD && !IS_THING_ALIVE(m_tpLeftHandEffect) && !IS_THING_ALIVE(m_tpRightHandEffect))
        StartHandEffects();
    switch (m_lsState) {
    case ACTIVATING:
        if (m_cbpPlayer->GetType() == 1)
            m_cbpPlayer->SetCurrentAction(CCreatureAction_BuildUpWillLightningSpell(*m_cbpPlayer.Get()));
        if (m_fTime - m_fTimeBase >= m_fActivationTime)
            ChangeState(ACTIVE);
        break;
    case ACTIVE:
        StartCostingStamina = true;
        if (m_cbpPlayer->GetType() == 1) {
            if (IS_THING_ALIVE(PTargetOverride)) {
                C3DVector direction = PTargetOverride->GetPos() - m_cbpPlayer->GetPos();
                m_cbpPlayer->GetPhysicsTC()->SetFacingAngleXY(direction.GetAngleXY());
            }
            m_cbpPlayer->SetCurrentAction(CCreatureAction_BuildUpWillLightningSpell(*m_cbpPlayer.Get()));
        }
        break;
    case DEACTIVATING:
        if (m_fTime - m_fTimeBase >= m_fDeActivationTime) {
            if (AllBeamsInactive()) {
                if (m_cbpPlayer->GetType() == 1) {
                    CCreatureAction_ReleaseWillLightningSpell action(*m_cbpPlayer.Get());
                    if (IS_THING_ALIVE(PItemRemoved))
                        action.SetPItemRemoved(PItemRemoved);
                    m_cbpPlayer->SetCurrentAction(action);
                }
                ChangeState(DEAD);
                StopLoopingSound();
            } else if (m_cbpPlayer->GetType() == 1) {
                m_cbpPlayer->SetCurrentAction(CCreatureAction_BuildUpWillLightningSpell(*m_cbpPlayer.Get()));
            }
        } else if (m_cbpPlayer->GetType() == 1) {
            m_cbpPlayer->SetCurrentAction(CCreatureAction_BuildUpWillLightningSpell(*m_cbpPlayer.Get()));
        }
        break;
    case DEAD: {
        CTCSpecialAbilities* abilities;
        if (GetParentThing().GetTC(&abilities))
            abilities->UnLockAbilitiyMutex();
        GetParentThing().RemoveTC(TCI_WILL_LIGHTNING);
        break;
    }
    }
    if (!IsInactive()) {
        if (--m_CombatMultiplierTimer == 0)
            m_CombatMultiplierTimer = (long)(CMainGameComponent::GetConstantFPS() * m_lspDef->CombatMultiplierIncreaseTime);
        if (StartCostingStamina) {
            CTCHeroStats* hero_stats;
            if (m_cbpPlayer->GetTC(&hero_stats)) {
                hero_stats->ModifyStaminaBy((long)(m_fStaminaPerSecond / CMainGameComponent::GetConstantFPS()));
                if (hero_stats->GetStamina() <= 0)
                    Deactivate();
            }
        }
        {
            CCharString noise("SIMPLE_NOISE");
            m_cbpPlayer->MakeNoise(noise);
        }
        for (long i = m_lbBeams.size(); i < m_nMinMainBeams && (m_lsState == ACTIVATING || m_lsState == ACTIVE); ++i)
            MakeRandomBeam(i & 1);
        for (std::list<CCountedPointer<CLightningBeam> >::iterator it = m_lbBeams.begin(); it != m_lbBeams.end(); ) {
            CCountedPointer<CLightningBeam> beam = *it;
            beam->FrameUpdate(m_cbpPlayer, GetWorld().GetWorldSeed());
            if (beam->m_lsState == INACTIVE || beam->m_lsState == DEAD)
                it = m_lbBeams.erase(it);
            else
                ++it;
        }
    }
}
