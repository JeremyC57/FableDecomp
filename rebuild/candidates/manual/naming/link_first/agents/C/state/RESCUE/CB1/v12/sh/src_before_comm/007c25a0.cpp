// Leaf: ?InitAttachedEffects@CTCShotDefinitionBase@NThingShot@@MAEXXZ
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#define FABLE_RETAIL_CARRAY_PUSHBACK_NOINLINE
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CPARTICLEUPDATEPARAMETERS_CTOR_FORCEINLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_HELPERNAMES
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_TINT
#include "fable_string.h"
class CRGBColour;
#include "engine/NThingShot_CTCShotDefinitionBase.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CCRC.h"
#include "engine/NParticleEngine_CParticleUpdateParameters.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
extern const CCharString SHOT_CREATION_DUMMY;     // 0x013BACB4 "SHOT_CREATION_DUMMY"

void NThingShot::CTCShotDefinitionBase::InitAttachedEffects()
{
    long effect_type = PShotDef->AttachedContinuousEffect;
    if (!effect_type)
        return;
    CThing* effect = CTCDParticleEmitter::Create(effect_type, ParentThing->GetPos(), false);
    if (!effect || effect->IsDead())
        return;
    PEffect = CIntelligentPointer<CThing>(effect);
    CTCDParticleEmitter* emitter;
    effect->GetTCDriver(&emitter);
    CCharString helper_name;
    NGraphicAppearance::CTCGraphicAppearance* appearance = ParentThing->GetTCGraphicAppearance();
    long attach_type;
    if (appearance->HasDummyObject(SHOT_CREATION_DUMMY)) {
        helper_name = SHOT_CREATION_DUMMY;
        attach_type = 10;
    } else if (appearance->HasHelperPoint("weapon_pos_a")) {
        helper_name = "weapon_pos_a";
        attach_type = 12;
    } else
        attach_type = 0x28;
    if (PShotDef->UseEndTimeLineOnContinousEffect)
        attach_type |= 0x10;
    emitter->AttachToThing(*ParentThing, attach_type, helper_name, 0, 0.0f);
    unsigned long key = CCRC::Calc(0, "MOVE_DIRECTION", 14);
    std::pair<unsigned long, C3DVector> move_direction(key, ParentThing->GetPhysicsTC()->GetFacingVector());
    NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long> parameters;
    parameters.VectorParams.push_back(move_direction);
    emitter->SetEmitterUpdateParameters(parameters);
}
