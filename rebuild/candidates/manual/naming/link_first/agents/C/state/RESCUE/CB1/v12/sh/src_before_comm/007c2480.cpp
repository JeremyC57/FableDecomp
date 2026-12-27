// Leaf: ?UpdateEffects@CTCShotDefinitionBase@NThingShot@@MAEXXZ
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#define FABLE_RETAIL_CARRAY_PUSHBACK_NOINLINE
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_LASTPOSITION
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#include "fable_string.h"
#include "engine/NThingShot_CTCShotDefinitionBase.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CCRC.h"
#include "engine/NParticleEngine_CParticleUpdateParameters.h"
#include "engine/ThingAlive.h"
extern const float DELTA_NOTIONAL_ZERO;           // 0x0129BA3C (1e-4f)

void NThingShot::CTCShotDefinitionBase::UpdateEffects()
{
    if (!IS_THING_ALIVE(PEffect))
        return;
    CTCDParticleEmitter* emitter = 0;
    PEffect->GetTCDriver(&emitter);
    CTCPhysicsBase* physics = ParentThing->GetPhysicsTC();
    C3DVector movement = physics->GetPosition() - physics->GetLastPosition();
    if (!(movement.GetSquaredMagnitude() > DELTA_NOTIONAL_ZERO * DELTA_NOTIONAL_ZERO)) {
        unsigned long key = CCRC::Calc(0, "MOVE_DIRECTION", 14);
        std::pair<unsigned long, C3DVector> move_direction(key, movement);
        NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long> parameters;
        parameters.VectorParams.push_back(move_direction);
        emitter->SetEmitterUpdateParameters(parameters);
    }
}
