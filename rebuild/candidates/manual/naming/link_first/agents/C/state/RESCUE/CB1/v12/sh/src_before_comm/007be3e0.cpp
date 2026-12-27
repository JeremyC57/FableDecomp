// NThingShot::CTCShotDefinitionForcePushBall::InitAttachedEffects() -- create the shot def's attached continuous effect at the shot, keep it as the shot's effect, attach its particle emitter to the shot at "weapon_pos_a" and seed the emitter's MOVE_DIRECTION with the shot's facing
// Leaf: ?InitAttachedEffects@CTCShotDefinitionForcePushBall@NThingShot@@MAEXXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x007BE3E0, 256 bytes (plain `ret`). NThingShot::CTCShotDefinitionForcePushBall vtable 0x01240FAC slot 34
//   (Ego_r.pdb ?InitAttachedEffects@CTCShotDefinitionForcePushBall@NThingShot@@MAEXXZ, protected virtual; the manifest's DrainLife label is
//   propagated from the byte twin 0x007BE4E0). Frame-pointer size TU: optimize("y", off) + ("s", on), as the landed shot rows.
// Callees: CThing::GetPos 0x004C73D0, CTCDParticleEmitter::Create 0x006E0880 (__fastcall), IS_THING_ALIVE<CThing*> 0x0040DCE0,
//   CIntelligentPointer<CThing>(CThing*) 0x004A96F0 / operator= 0x004A9760 / ~ 0x00A01C10, CThing::GetTCDriver<CTCDParticleEmitter>
//   0x004ACB50, CCharString 0x0099EBF0 / ~ 0x0099EAE0, CTCDParticleEmitter::AttachToThing 0x006E0BE0, CCRC::Calc 0x004014A0
//   ("MOVE_DIRECTION", 14), CTCPhysicsBase::GetFacingVector() const (virtual slot 70), CParticleUpdateParameters ctor 0x006E24D0 /
//   dtor 0x006E2500, vector<pair<unsigned long, C3DVector> >::push_back 0x0076B120, CTCDParticleEmitter::SetEmitterUpdateParameters 0x006E11A0.
// Model: the landed sibling SetSoulEffect 0x007BE05C (retail CThing / CTCBase / CIntelligentPointer headers, scoped pointer temporary: the
//   frame and the edi zero register follow); the push_back body is the one the landed CTCShotDefinitionBase::InitAttachedEffects 0x007C25A0
//   defines in its TU (auto_inline(off)): with it visible VC7.1 stores the {key, facing} pair as retail does (X, Y, key, Z).
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CARRAY_PUSHBACK_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CPARTICLEUPDATEPARAMETERS_CTOR_OUTOFLINE
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_THING_SPEED_OWNER
class CRGBColour;
#include "engine/NThingShot_CTCShotDefinitionForcePushBall.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CCRC.h"
#include "engine/NParticleEngine_CParticleUpdateParameters.h"
#include "engine/ThingAlive.h"

#pragma optimize("y", off)
#pragma optimize("s", on)
void NThingShot::CTCShotDefinitionForcePushBall::InitAttachedEffects()
{
    long effectType = GetShotDef().AttachedContinuousEffect;
    if (effectType) {
        CThing* effect = CTCDParticleEmitter::Create(effectType, GetParentThing().GetPos(), false);
        if (IS_THING_ALIVE(effect)) {
            {
                CIntelligentPointer<CThing> effectPointer(effect);
                PEffect = effectPointer;
            }
            CTCDParticleEmitter* emitter = 0;
            effect->GetTCDriver(&emitter);
            CCharString helperName("weapon_pos_a");
            emitter->AttachToThing(GetParentThing(), 0x3c, helperName, 0, 0.0f);
            unsigned long key = CCRC::Calc(0, "MOVE_DIRECTION", 14);
            std::pair<unsigned long, C3DVector> moveDirection(key, GetParentThing().GetPhysicsTC()->GetFacingVector());
            NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long> parameters;
            parameters.VectorParams.push_back(moveDirection);
            emitter->SetEmitterUpdateParameters(parameters);
        }
    }
}
#pragma optimize("", on)
