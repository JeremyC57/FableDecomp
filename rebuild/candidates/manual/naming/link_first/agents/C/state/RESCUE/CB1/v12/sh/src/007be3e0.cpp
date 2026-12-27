// NThingShot::CTCShotDefinitionForcePushBall::InitAttachedEffects() -- creates the definition's continuous effect at the shot, fastens it to the shot at
//   weapon_pos_a and gives it the shot's direction
// Leaf: ?InitAttachedEffects@CTCShotDefinitionForcePushBall@NThingShot@@MAEXXZ
// Retail: Fable.exe 0x007BE3E0, 256 bytes. Slot 34 of the class table 0x01240FAC (CTCShotDefinitionForcePushBall).
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: CThing::GetPos 0x004C73D0, CTCDParticleEmitter::Create 0x006E0880, IS_THING_ALIVE 0x0040DCE0, CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10,
//   CCharString::CCharString 0x0099EBF0, CTCDParticleEmitter::AttachToThing 0x006E0BE0, CCRC::Calc 0x004014A0, CTCDParticleEmitter::SetEmitterUpdateParameters
//   0x006E11A0, CCharString::~CCharString 0x0099EAE0.
// Slot 70 of the thing's physics component is CTCPhysicsBase::GetFacingVector().
// Size mode with a frame pointer (`#pragma optimize("y", off)` and `("s", on)`), as the entry at an odd address and `leave` show.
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
