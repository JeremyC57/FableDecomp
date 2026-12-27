// NThingShot::CTCShotDefinitionDrainLife::SetSoulEffect(long effectType) -- create the soul effect thing at the shot's position; when it is alive keep it in PSoulEffect and attach its particle emitter to the shot's "weapon_pos_a" helper
// Leaf: ?SetSoulEffect@CTCShotDefinitionDrainLife@NThingShot@@QAEXJ@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x007BE05C, 157 bytes (`ret 4`; ebp frame); Ego_r.pdb ?SetSoulEffect@CTCShotDefinitionDrainLife@NThingShot@@QAEXJ@Z.
// Pragmas: optimize("y", off) + ("s", on), the size TU mode of the landed shot-definition rows.
// Callees: CThing::GetPos() const 0x004C73D0, static __fastcall CTCDParticleEmitter::Create(long, const C3DVector&, bool) 0x006E0880,
//   IS_THING_ALIVE<CThing*> 0x0040DCE0 (out of line, __fastcall), CIntelligentPointer<CThing>(CThing*) 0x004A96F0 / operator= 0x004A9760,
//   ~CBaseIntelligentPointer 0x00A01C10, CThing::GetTCDriver<CTCDParticleEmitter> 0x004ACB50, CCharString(const char*, long) 0x0099EBF0 /
//   ~CCharString 0x0099EAE0, CTCDParticleEmitter::AttachToThing(CThing&, long, const CCharString&, long, float) 0x006E0BE0.
// Layout: PSoulEffect (CIntelligentPointer<CThing>) at retail +0xAC (Ego_r.pdb +0xB0).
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
