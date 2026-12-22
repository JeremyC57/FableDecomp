// Leaf: ?FinishAction@CCreatureAction_BalverineCorneredJumpIntoSky@@UAEXXZ
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_ADDMODEPOINTER
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEDRAGONBASE_MODEBASE
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCREATUREACTION_BALVERINECORNEREDJUMPINTOSKY_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BALVERINEDROPINFROMSKY_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BALVERINEDROPINFROMSKY_CTORS
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_SETALPHA
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/ThingAlive.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CRightHandedSet.h"
#include "engine/CBalverineBattleDef.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CTCWillResponse.h"
#include "engine/CTCParticleAttacher.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/NCreatureMode_CModeIntangible.h"
#include "engine/CCreatureAction_BalverineDropInFromSky.h"
#include "engine/CCreatureAction_BalverineCorneredJumpIntoSky.h"

void CCreatureAction_BalverineCorneredJumpIntoSky::FinishAction()
{
    CCombatActionBase::FinishAction();
    CTCWillResponse::SetThingAsNotBloodyWillableAtAll(&*PCreature, false);
    PCreature->GetPhysicsTC()->SetAsPushableByHero(true);
    PCreature->GetTCGraphicAppearance()->SetAlpha(0xff);
    if (TotalTime >= 0 && FramesRunning >= TotalTime) {
        if (IS_THING_ALIVE(PTarget)) {
            CTCPhysicsBase* physics = PCreature->GetPhysicsTC();
            physics->ResetPosition(*EndPos);
            CThing* target = &*PTarget;
            const C3DVector& from = PCreature->GetPos();
            const C3DVector& to = target->GetPos();
            C3DVector forward(to.X - from.X, to.Y - from.Y, 0.0f);
            forward.AccurateNormalise();
            physics->SetRHSet(CRightHandedSet(C3DVector(0.0f, 0.0f, 1.0f), forward));
        }
        CTCCreatureModeManager* mode_manager;
        if (PCreature->GetTC(TCI_ENTITY_MODE_MANAGER, &mode_manager)) {
            CDefPointer<const CBalverineBattleDef> def;
            float time = 5.0f;
            if (PCreature->PeekBaseDef().GetSubDef(&def))
                time = def->TimeInTrees;
            CCreatureActionBase* next;
            if (IS_THING_ALIVE(PTarget))
                next = new CCreatureAction_BalverineDropInFromSky(*PCreature, *PTarget);
            else
                next = new CCreatureAction_BalverineDropInFromSky(*PCreature);
            mode_manager->AddMode(CCountedPointer<CTCCreatureModeManager::CModeBase>(
                new NCreatureMode::CModeIntangible(*PCreature, time, next)));
        }
        CTCParticleAttacher* particles;
        if (PCreature->GetTC(TCI_PARTICLE_ATTACHER, &particles))
            particles->DetachParticles();
    }
}
