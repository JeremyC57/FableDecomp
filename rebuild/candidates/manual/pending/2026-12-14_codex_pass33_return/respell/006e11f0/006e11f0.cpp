// Leaf: ?Create@CTCDParticleEmitter@@SIPAVCThing@@JJMABVC3DVector@@_N@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CTHING_CREATE
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_WORLDMAP
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_MOVEPLAYERPOS
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_EMITTER_CAMERA_ATTACHMENT_PASS29
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_CREATE_PASS33
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_INTERPOLATED_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingManager.h"
#include "engine/CWorldMap.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCParamsPhysicsBase.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CParticleEmitterManager.h"

extern const CRightHandedSet g_IdentityRHSet;

CThing* __fastcall CTCDParticleEmitter::Create(long start, long end, float blend,
                                               const C3DVector& position, bool force)
{
    if (!force && CMainGameComponent::Get()->PeekWorld().PeekWorldMap().IsLoadingAnyMap())
        force = true;
    CThing* thing = 0;
    long map = CThing::PeekPCurrentThingManager()->PeekWorldMap().GetMapNumberAt(position);
    if (map > 0) {
        long definition;
        {
            CCharString name("PARTICLE_EMITTER_NORMAL");
            definition = CGameDefinitionManager::Get().GetDefGlobalIndexFromName(name);
        }
        thing = CThing::Create(definition, 4, map, true);
        CRightHandedSet axes = g_IdentityRHSet;
        CTCPhysicsBase* physics = thing->GetPhysicsTC();
        physics->ConstructFromParams(CTCParamsPhysicsBase(position, axes));
        CTCDParticleEmitter* driver = 0;
        thing->GetTCDriver(&driver);
        driver->ParticleTypeID = 0;
        driver->IndependantObject = false;
        driver->ForceParticleToLoad = force;
        thing->DoActivationSequence();
        NParticleEngine::CParticleEmitterManager& manager = NParticleEngine::GetParticleEmitterManager();
        NParticleEngine::CParticleEmitter* emitter =
            manager.CreateInterpolatedEmitter(start, end, blend, position, axes, force);
        if (emitter)
            driver->SetPEmitter(emitter);
        else if (!force) {
            driver->WaitingForParticleToLoad = true;
            driver->FramesLeftToWaitForParticleToCreate = long(CMainGameComponent::GetConstantFPS() * 0.9f);
            driver->PCreationParameters.Reset(new CParticleCreationParameters(start, end, blend, axes));
        } else {
            thing->Kill(false);
            thing = 0;
        }
    }
    return thing;
}
