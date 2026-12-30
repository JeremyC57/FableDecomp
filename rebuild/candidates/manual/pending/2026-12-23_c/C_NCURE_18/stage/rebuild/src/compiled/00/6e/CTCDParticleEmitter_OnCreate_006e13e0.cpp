// CTCDParticleEmitter::OnCreate() -- mark a dependent emitter's thing as not game-state persisted, clear the attachments, then create the particle emitter at the thing's position; if the manager cannot create it yet, wait ~0.9 s for the particle to load, keeping the creation parameters
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Naming wave 18: the global stand-in g_framesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E13E0, 251 bytes (+ int3 padding), plain `ret`.
// Callees: CThing::SetThingScanInclusion(bool) @ 0x004C9C10, CTCDParticleEmitter::ClearAttachments @ 0x006E0AF0,
//   CThing::GetPos @ 0x004C73D0, NParticleEngine::GetParticleEmitterManager @ 0x00AEAAF0 (__fastcall; manifest "GFGetPreMainMemoryUsed"
//   is a byte twin), CParticleEmitterManager::CreateEmitter(long, const C3DVector&, bool, const CRightHandedSet&) @
//   0x00AEB6D0, SetPEmitter @ 0x006E1080, __ftol2 @ 0x00BFEA70, operator new @ 0x00BFEA1A, CTCDParticleEmitter::CParticleCreationParameters(
//   long, const CRightHandedSet&) @ 0x006E25C0, CCountedPointer<CTCDParticleEmitter::CParticleCreationParameters>::Reset @ 0x006E2710.
// Globals: the particles-enabled flag @ 0x01375754, CMainGameComponent::GetConstantFPS() @ 0x01375550, `anonymous namespace'::DEFAULT_RHSET @
//   0x01380104 (file static of tcd_particle_emitter.obj (Ego_r.pdb, FableWin.pdb, Ego_d.pdb)), NUMBER_OF_SECONDS_TO_WAIT_FOR_PARTICLE_TO_CREATE (0.9f) @ 0x0125FEDC.
// Layout = Ego_r.pdb CTCDParticleEmitter (matches retail): ParentThing +0x04, ParticleTypeID +0x10,
//   FramesLeftToWaitForParticleToCreate +0x38, PCreationParameters +0x3c, the flag bits of +0x44
//   (WaitingForParticleToLoad 0, ForceParticleToLoad 1, IndependantObject 2).
// Shape: the parent thing is a named local read before the orientation (its `mov ecx,[esi+4]` precedes the bit read;
//   read inline in the call it is loaded after the force bit and the type before GetPos); the orientation is a
//   named identity CRightHandedSet (six immediate stores interleaved with the argument
//   pushes); CreateEmitter's arguments evaluate right to left (the set, the force bit, GetPos, the type) before
//   the manager getter; the new creation record is `p = new T(..)` handed to Reset (the null arm pushes eax=0).
// Naming (NF198, 2026-11-20, q11973): 0x004C9C10 is CThing::SetThingScanInclusion (Ego_r.pdb 0x004CB6B0 + FableWin.pdb 0x01CF8070
//   ?SetThingScanInclusion@CThing@@QAEX_N@Z; it sets IncludeInThingScans, bit 2 of +0x91, then calls UpdateThingScanInclusion): the local
//   CThing member was the stand-in SetAsGameStatePersisted_004c9c10 (respelled in place).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NF158 (q4754): in-place respells of the row's existing local model (same class token, now `class` in its PDB namespace).
//   0x00AEAAF0 is Ego_r.pdb / FableWin.pdb ?GetParticleEmitterManager@NParticleEngine@@YIAAVCParticleEmitterManager@1@XZ (free
//   __fastcall, reference return; was the stand-in static CParticleEmitterManager::Get()); 0x00AEB6D0 is Ego_r.pdb 0x00AAF9C0 /
//   FableWin.pdb 0x02EF5EF0 ?CreateEmitter@CParticleEmitterManager@NParticleEngine@@QAEPAVCParticleEmitter@2@JABVC3DVector@@_NABVCRightHandedSet@@@Z
//   (the spelling the landed 0x00643D8C binds).
//   NF486 class port (2026-11-29, R484-5 via the direct base / R483-1): the base is the shared CTCDriverBase (its engine header under the landed
//   define block below, copied from the landed includer 00/77/CTCDExperienceOrb_CTCDExperienceOrb_00779cd0.cpp). CTCDParticleEmitter stays the row's local retail-offset model, now derived
//   from it; the fields it modelled for the base's bytes (+0 .. sizeof(base)) are dropped, so its override is virtual (the
//   Ego_r / FableWin U spelling of the self).
//   0x006E1080
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/006e13e0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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

namespace { extern const CRightHandedSet DEFAULT_RHSET; }   // 0x01380104
extern bool g_bParticlesEnabled;
static const float NUMBER_OF_SECONDS_TO_WAIT_FOR_PARTICLE_TO_CREATE = 0.9f;   // 0x0125FEDC, constant of tcd_particle_emitter.cpp (FableWin.pdb)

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
        FramesLeftToWaitForParticleToCreate = long(CMainGameComponent::GetConstantFPS() * NUMBER_OF_SECONDS_TO_WAIT_FOR_PARTICLE_TO_CREATE);
        PCreationParameters.Reset(new CParticleCreationParameters(ParticleTypeID, DEFAULT_RHSET));
    }
}
