// 006e11f0 CTCDParticleEmitter::Create(long, long, float, const C3DVector&, bool): an interpolating emitter thing between two particle types
// Leaf: ?Create@CTCDParticleEmitter@@SIPAVCThing@@JJMABVC3DVector@@_N@Z
#define FABLE_RETAIL_CRIGHTHANDEDSET_DEFAULT_IDENTITY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MANAGERACCESS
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
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTC_DRIVER_BASE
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

namespace { extern const CRightHandedSet DEFAULT_RHSET; }   // 0x01380104, file static of tcd_particle_emitter.obj (Ego_r.pdb, FableWin.pdb, Ego_d.pdb)
static const float NUMBER_OF_SECONDS_TO_WAIT_FOR_PARTICLE_TO_CREATE = 0.9f;   // 0x0125FEDC, constant of tcd_particle_emitter.cpp (FableWin.pdb)

CThing* FABLE_FASTCALL CTCDParticleEmitter::Create(long start_id, long end_id, float blend, const C3DVector& pos, bool force)
{
    if (!force && CMainGameComponent::Get()->PeekWorld().PeekWorldMap().IsLoadingAnyMap())
        force = true;
    CThing* pthing = 0;
    long map_no = CThing::PeekPCurrentThingManager()->PeekWorldMap().GetMapNumberAt(pos);
    if (map_no > 0) {
        long def_global_index = CGameDefinitionManager::Get().GetDefGlobalIndexFromName("PARTICLE_EMITTER_NORMAL");
        pthing = CThing::Create(def_global_index, 4, map_no, true);
        CRightHandedSet axes = DEFAULT_RHSET;
        pthing->GetPhysicsTC()->ConstructFromParams(CTCParamsPhysicsBase(pos, axes));   // +0x60; take the header's accessor if the member is not reachable
        CTCDParticleEmitter* ptcd = 0;
        pthing->GetTCDriver(&ptcd);
        ptcd->ParticleTypeID = 0;
        ptcd->ForceParticleToLoad = force;               // retail writes bits 1 and 2 in one store (and 0xF9, or)
        ptcd->IndependantObject = false;
        pthing->DoActivationSequence();
        NParticleEngine::CParticleEmitterManager& manager = NParticleEngine::GetParticleEmitterManager();
        NParticleEngine::CParticleEmitter* emitter = manager.CreateInterpolatedEmitter(start_id, end_id, blend, pos, axes, force);
        if (emitter)
            ptcd->SetPEmitter(emitter);
        else if (!force) {
            ptcd->WaitingForParticleToLoad = true;
            ptcd->FramesLeftToWaitForParticleToCreate = long(CMainGameComponent::GetConstantFPS() * NUMBER_OF_SECONDS_TO_WAIT_FOR_PARTICLE_TO_CREATE);
            ptcd->PCreationParameters.Reset(new CParticleCreationParameters(start_id, end_id, blend, axes));
        } else {
            pthing->Kill(false);
            pthing = 0;
        }
    }
    return pthing;
}
