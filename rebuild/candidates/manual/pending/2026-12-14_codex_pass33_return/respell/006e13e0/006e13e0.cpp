// Leaf: ?OnCreate@CTCDParticleEmitter@@UAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTHING_SETTHINGSCANINCLUSION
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
extern bool g_bParticlesEnabled;

void CTCDParticleEmitter::OnCreate()
{
    if (!IndependantObject)
        GetParentThing().SetThingScanInclusion(false);
    ClearAttachments();
    if (g_bParticlesEnabled && ParticleTypeID) {
        CThing& parent = GetParentThing();
        CRightHandedSet axes;
        NParticleEngine::CParticleEmitter* emitter =
            NParticleEngine::GetParticleEmitterManager().CreateEmitter(
                ParticleTypeID, parent.GetPos(), ForceParticleToLoad, axes);
        if (emitter) {
            SetPEmitter(emitter);
            return;
        }
        WaitingForParticleToLoad = true;
        FramesLeftToWaitForParticleToCreate = long(CMainGameComponent::GetConstantFPS() * 0.9f);
        PCreationParameters.Reset(new CParticleCreationParameters(ParticleTypeID, g_IdentityRHSet));
    }
}
