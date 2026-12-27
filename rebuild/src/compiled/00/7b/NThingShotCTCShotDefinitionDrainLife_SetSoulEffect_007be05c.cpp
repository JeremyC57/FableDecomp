// NThingShot::CTCShotDefinitionDrainLife::SetSoulEffect(long effectType) -- creates the effect at the shot, keeps it as the soul effect and fastens it to the shot
//   at weapon_pos_a
// Leaf: ?SetSoulEffect@CTCShotDefinitionDrainLife@NThingShot@@QAEXJ@Z
// Retail: Fable.exe 0x007BE05C, 157 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: CThing::GetPos 0x004C73D0, CTCDParticleEmitter::Create 0x006E0880, IS_THING_ALIVE 0x0040DCE0, CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10,
//   CCharString::CCharString 0x0099EBF0, CTCDParticleEmitter::AttachToThing 0x006E0BE0, CCharString::~CCharString 0x0099EAE0.
// The pointer is assigned through a named local in a scope of its own, which Fable.exe destroys before the emitter is fetched.
// Size mode with a frame pointer (`#pragma optimize("y", off)` and `("s", on)`), as the entry at an odd address and `leave` show.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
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
#include "engine/NThingShot_CTCShotDefinitionDrainLife.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CCRC.h"
#include "engine/NParticleEngine_CParticleUpdateParameters.h"
#include "engine/ThingAlive.h"

#pragma optimize("y", off)
#pragma optimize("s", on)
void NThingShot::CTCShotDefinitionDrainLife::SetSoulEffect(long effectType)
{
    if (effectType) {
        CThing* effect = CTCDParticleEmitter::Create(effectType, GetParentThing().GetPos(), false);
        if (IS_THING_ALIVE(effect)) {
            {
                CIntelligentPointer<CThing> soulEffect(effect);
                PSoulEffect = soulEffect;
            }
            CTCDParticleEmitter* emitter = 0;
            effect->GetTCDriver(&emitter);
            CCharString helperName("weapon_pos_a");
            emitter->AttachToThing(GetParentThing(), 0x3c, helperName, 0, 0.0f);
        }
    }
}
#pragma optimize("", on)
