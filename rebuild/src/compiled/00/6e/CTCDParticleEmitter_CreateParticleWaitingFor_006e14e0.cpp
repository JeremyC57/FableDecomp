// CTCDParticleEmitter::CreateParticleWaitingFor() -- create the particle emitter the component has been waiting for from its pending creation parameters (interpolated or plain), copy the pending update parameters / creation-disabled / always-update state onto it, adopt it and drop the parameters
// Leaf: ?CreateParticleWaitingFor@CTCDParticleEmitter@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E14E0, 309 bytes (+ int3 padding), plain `ret`.
// Callees: CThing::GetPos @ 0x004C73D0, NParticleEngine::GetParticleEmitterManager @ 0x00AEAAF0 (__fastcall), CreateInterpolatedEmitter(long,
//   long, float, const C3DVector&, const CRightHandedSet&, bool) @ 0x00AEB8C0, CreateEmitter(long, const C3DVector&, bool,
//   const CRightHandedSet&) @ 0x00AEB6D0, NParticleEngine::CParticleEmitter::SetUpdateParameters @ 0x00AF0610,
//   CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (x3), CThing::IsAffectedByBulletTime @ 0x004C9920, SetPEmitter @
//   0x006E1080, the count block's DeleteFunc (+4, the object in ecx) and operator delete @ 0x00BFE9BC.
// Layout = Ego_r.pdb CTCDParticleEmitter as the landed SetAlwaysUpdate 0x006E0590 / SetParticleCreationDisabled 0x006E0690:
//   ParentThing +0x04, ParticleTypeID +0x10, PAttachedToThing +0x1c, PCreationParameters {object +0x3c, count block +0x40},
//   flags +0x44 (WaitingForParticleToLoad bit 0), +0x45 (AttachedToThing bit 0, AlwaysUpdate bit 1);
//   CParticleCreationParameters (Ego_r.pdb): the four bools +0..+3, StartParticleID +4, EndParticleID +8, Interpolate +0xc,
//   RHSet +0x10, UpdateParameters +0x28; the retail emitter's bit groups at +0x40 (ParticleCreationDisabled bit 6,
//   WaitingToSleep bit 9) and +0x44 (AlwaysUpdate bit 4).
// Shape: the parent thing and the parameters are named locals read first; each emitter setup statement re-reads the
//   parameters through the counted pointer; the emitter's inline setters give the 16-bit insert and the `or 200h` on the
//   combined word; the always-update test is the inline alive test plus a third GetPItem; the parameters are dropped with
//   CCountedPointer::ReleaseData (count block re-read after the decrement, block then object zeroed).
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_EMITTER_CAMERA_ATTACHMENT_PASS29
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_CREATE_PASS33          // CreateEmitter
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_INTERPOLATED_ONLY
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_CPARTICLEEMITTER_STARTFRAME_PASS23
#define FABLE_RETAIL_CPARTICLEEMITTER_INTERPOLATE
#define FABLE_RETAIL_CPARTICLEEMITTER_SETUPDATEPARAMETERS
#include "engine/CThing.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CParticleEmitterManager.h"
#include "engine/CParticleEmitter.h"

void CTCDParticleEmitter::CreateParticleWaitingFor()
{
    CThing* thing = ParentThing;
    CParticleCreationParameters* params = PCreationParameters.Get();
    NParticleEngine::CParticleEmitter* emitter;
    if (params->InterpolatingParticle)
        emitter = NParticleEngine::GetParticleEmitterManager().CreateInterpolatedEmitter(params->StartParticleID, params->EndParticleID,
            params->Interpolate, thing->GetPos(), params->RHSet, false);
    else
        emitter = NParticleEngine::GetParticleEmitterManager().CreateEmitter(ParticleTypeID, thing->GetPos(), false, params->RHSet);
    if (emitter) {
        if (PCreationParameters->UpdateParametersSet)
            emitter->SetUpdateParameters(PCreationParameters->UpdateParameters);
        emitter->SetParticleCreationDisabled(PCreationParameters->ParticleCreationDisabled);
        if (PCreationParameters->ParticleCreationDisabled)
            emitter->Sleep();
        if (AttachedToThing && PAttachedToThing.Get() && !PAttachedToThing.Get()->IsDead() &&
            !PAttachedToThing.Get()->IsAffectedByBulletTime()) {
            emitter->SetAlwaysUpdate(true);
            AlwaysUpdate = true;
        } else
            emitter->SetAlwaysUpdate(PCreationParameters->AlwaysUpdateFlag);
        SetPEmitter(emitter);
        WaitingForParticleToLoad = false;
        PCreationParameters.ReleaseData();
    }
}