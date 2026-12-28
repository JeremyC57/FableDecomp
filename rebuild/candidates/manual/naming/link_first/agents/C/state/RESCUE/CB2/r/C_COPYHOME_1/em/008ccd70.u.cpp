// CCreatureAction_BalverineCorneredJumpIntoSky::FinishAction() -- after the base: the balverine may be willed and pushed again and is fully visible; when the jump ran its full time, it is put down at EndPos facing its living target and enters an intangible mode that ends with the drop out of the sky
// Leaf: ?FinishAction@CCreatureAction_BalverineCorneredJumpIntoSky@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008CCD70, 685 bytes (+ int3 padding), virtual FinishAction, plain `ret`.
// Callees: CCombatActionBase::FinishAction 0x00859A20 (direct), CBaseIntelligentPointer::GetPItem 0x00A01B50 (PCreature +0x08,
//   PTarget +0xA8), CTCWillResponse::SetThingAsNotBloodyWillableAtAll 0x007E4040, the physics component's slots 84 SetAsPushableByHero
//   (+0x150), 31 ResetPosition (+0x7C) and 75 SetRHSet (+0x12C), CTCGraphicAppearance::SetAlpha 0x004BFAC0, CThing::GetPos
//   0x004C73D0, C3DVector::AccurateNormalise 0x00A14440, CVectorMap::LowerBound 0x0040F020 (GetTC, expanded: the mode manager is
//   bit 17 of +0x24, the particle attacher bit 2 of +0x30), CDefClassBase::GetSubDef<CBalverineBattleDef> 0x008CD0D0, operator new
//   0x00BFEA1A, the two constructors of CCreatureAction_BalverineDropInFromSky 0x008CCC10 (owner, target) and 0x008CCBD0 (owner),
//   NCreatureMode::CModeIntangible 0x008E72D0, CCountedPointer<CModeBase>(CModeBase*) 0x00718A00, CTCCreatureModeManager::AddMode
//   0x0073ACC0, CTCParticleAttacher::DetachParticles 0x007F8860.
// Shape: the facing is `C3DVector(to.X - from.X, to.Y - from.Y, 0)`, normalised and copied into a CRightHandedSet temporary with Up (0,0,1);
//   the target is a named local, read before the creature's position. The mode's time is CBalverineBattleDef::TimeInTrees, 5 seconds
//   when the creature has no such def.
// The unused copy of GetSubDef in this object has the bytes of 0x008CD0D0.
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_ADDMODEPOINTER
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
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
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEDRAGONBASE_MODEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_SETALPHA
#define FABLE_RETAIL_CCREATUREACTION_BALVERINECORNEREDJUMPINTOSKY_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BALVERINEDROPINFROMSKY_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BALVERINEDROPINFROMSKY_CTORS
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
#include "engine/CThing.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CDefPointer.h"
#include "engine/CBalverineBattleDef.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CRightHandedSet.h"
#include "engine/ThingAlive.h"
#include "engine/CTCWillResponse.h"
#include "engine/CTCParticleAttacher.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NCreatureMode_CModeIntangible.h"
#include "engine/CCreatureAction_BalverineCorneredJumpIntoSky.h"
#include "engine/CCreatureAction_BalverineDropInFromSky.h"

void CCreatureAction_BalverineCorneredJumpIntoSky::FinishAction()
{
    CCombatActionBase::FinishAction();
    CTCWillResponse::SetThingAsNotBloodyWillableAtAll(PCreature.Get(), false);
    PCreature.Get()->GetPhysicsTC()->SetAsPushableByHero(true);
    PCreature.Get()->GetTCGraphicAppearance()->SetAlpha(0xff);
    if (TotalTime >= 0 && FramesRunning >= TotalTime) {
        if (IS_THING_ALIVE(PTarget)) {
            CTCPhysicsBase* physics = PCreature.Get()->GetPhysicsTC();
            physics->ResetPosition(*EndPos);
            CThing* target = PTarget.Get();
            const C3DVector& from = PCreature.Get()->GetPos();
            const C3DVector& to = target->GetPos();
            C3DVector forward(from.X - to.X, from.Y - to.Y, 0.0f);
            forward.AccurateNormalise();
            physics->SetRHSet(CRightHandedSet(C3DVector(0.0f, 0.0f, 1.0f), forward));
        }
        CTCCreatureModeManager* ptc_modes;
        if (PCreature.Get()->GetTC(TCI_ENTITY_MODE_MANAGER, &ptc_modes)) {
            CDefPointer<const CBalverineBattleDef> def;
            float time = 5.0f;
            if (PCreature.Get()->PeekBaseDef().GetSubDef(&def))
                time = def->TimeInTrees;
            CCreatureActionBase* next;
            if (IS_THING_ALIVE(PTarget))
                next = new CCreatureAction_BalverineDropInFromSky(*PCreature.Get(), *PTarget.Get());
            else
                next = new CCreatureAction_BalverineDropInFromSky(*PCreature.Get());
            ptc_modes->AddMode(CCountedPointer<CTCCreatureModeManager::CModeBase>(new NCreatureMode::CModeIntangible(*PCreature.Get(), time, next)));
        }
        CTCParticleAttacher* ptc_particles;
        if (PCreature.Get()->GetTC(TCI_PARTICLE_ATTACHER, &ptc_particles))
            ptc_particles->DetachParticles();
    }
}
