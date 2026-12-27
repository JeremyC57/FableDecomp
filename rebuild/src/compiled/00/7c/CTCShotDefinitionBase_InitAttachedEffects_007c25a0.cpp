// NThingShot::CTCShotDefinitionBase::InitAttachedEffects() -- creates the definition's continuous effect at the shot, fastens it at the creation dummy, else at
//   weapon_pos_a, else at the thing itself, and gives it the shot's direction
// Leaf: ?InitAttachedEffects@CTCShotDefinitionBase@NThingShot@@MAEXXZ
// Retail: Fable.exe 0x007C25A0, 452 bytes. Slot 34 of 11 of the 14 class tables of the shot definitions.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: CThing::GetPos 0x004C73D0, CTCDParticleEmitter::Create 0x006E0880, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10,
//   CBaseIntelligentPointer::SetPItem 0x00A01B90, CBaseIntelligentPointer::GetPItem 0x00A01B50, CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10,
//   CCharString::CCharString 0x0099E4B0, NGraphicAppearance::CTCGraphicAppearance::HasDummyObject 0x004BE2C0, CCharString::CCharString 0x0099EBF0,
//   NGraphicAppearance::CTCGraphicAppearance::HasHelperPoint 0x004BE170, CCharString::~CCharString 0x0099EAE0, CTCDParticleEmitter::AttachToThing 0x006E0BE0,
//   CCRC::Calc 0x004014A0, CBaseClass::CBaseClass 0x0099A2D0, CTCDParticleEmitter::SetEmitterUpdateParameters 0x006E11A0.
// Slot 70 of the thing's physics component is CTCPhysicsBase::GetFacingVector().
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
