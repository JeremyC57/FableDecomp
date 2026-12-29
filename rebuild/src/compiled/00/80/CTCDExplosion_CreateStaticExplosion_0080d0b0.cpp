// CTCDExplosion::CreateStaticExplosion() -- puts particle emitters along the line from StartPos to EndPos, one per damage radius, remembers them with the frame, and shakes the camera when the definition says so
// Leaf: ?CreateStaticExplosion@CTCDExplosion@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0080D0B0, 580 bytes.
// Name: Ego_r.pdb and FableWin.pdb; private.
// Callees: NParticleEngine::GetParticleEmitterManager 0x00AEAAF0, C3DVector::AccurateNormalise 0x00A14440, GetExplosionEffectInterpolate 0x0080C190,
//   CTCDParticleEmitter::Create 0x006E11F0, CTCBase::GetWorld 0x00686A70, CWorld::GetFrame 0x0049D870, CBaseIntelligentPointer 0x00A01B10 / 0x00A01B90 / 0x00A01B50 /
//   0x00A01C10, push_back 0x00789515, CTCDRumble::Create 0x007F1B70. DELTA_NOTIONAL_ZERO is 0x0129BA3C.
// Text: the statements are those of FableWin.exe 0x0276A440 (the named distance and spacing, make_pair, the test `!=` of the loop).
//   Its debug message is not in Fable.exe; its call of IS_THING_ALIVE is written out here: with the call two bytes of the function differ.
#define FABLE_RETAIL_DYNAMIC_EXPLOSION_PASS29
#define FABLE_RETAIL_CEXPLOSIONDEF_ASSIGN_DECL
#define FABLE_RETAIL_CEXPLOSIONDEF_MEMBERS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_COMPONENT
#define FABLE_RETAIL_CTCBASE_GETPARENTTHING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ACCURATE_MAGNITUDE
#define FABLE_RETAIL_C3DVECTOR_ISNONZERO_ZYX
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_METHODS_ONLY
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_RUMBLE_CREATE_PASS31
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/NCreatureActionEvents.h"
#include "engine/CTCDriverBase.h"
#include "engine/CExplosionDef.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CTCDRumble.h"
#include "engine/CWorld.h"
// Local class, tried with engine/CTCDExplosion.h: with PExplosionDef as CDefPointer<const CExplosionDef> the same text gives 575 bytes, not 580. The bases, the
// element types and the definition are the shared ones.
class CTCDExplosion : public CTCDriverBase {
private:
    float DamageRadius;                                                  // +0x0c
    float PhysicsRadius;
    float MaxDamage;
    long  FireDamage;
    long  ExplosionLifeTimer;
    C3DVector StartPos;                                                  // +0x20
    C3DVector EndPos;                                                    // +0x2c
    const CExplosionDef* PExplosionDef;                                  // +0x38
    bool  CreatedEmitter;                                                // +0x3c
    bool  NeedToTriggerExplosion;
    std::vector<std::pair<CIntelligentPointer<CThing>, long> > Emitters; // +0x40
    void CreateStaticExplosion();
};

namespace NParticleEngine { class CParticleEmitterManager; CParticleEmitterManager& FABLE_FASTCALL GetParticleEmitterManager(); }   // 0x00AEAAF0
namespace { float FABLE_FASTCALL GetExplosionEffectInterpolate(const CExplosionDef& def, float radius); }   // 0x0080C190
namespace std { template<> void vector<pair<CIntelligentPointer<CThing>, long> >::push_back(const pair<CIntelligentPointer<CThing>, long>& x); }   // 0x00789515

void CTCDExplosion::CreateStaticExplosion()
{
    float radius = DamageRadius;
    NParticleEngine::CParticleEmitterManager& manager = NParticleEngine::GetParticleEmitterManager();
    if (PExplosionDef->ExplosionBlendSmall >= 0) {
        float distance = (EndPos - StartPos).GetAccurateMagnitude();
        float spacing = radius;
        long count = (long)(distance / spacing + 1.0f);
        C3DVector direction = EndPos - StartPos;
        if (direction.IsNonZero())
            direction.AccurateNormalise();
        float interpolate = GetExplosionEffectInterpolate(*PExplosionDef, radius);
        for (long i = 0; i != count; ++i) {
            CThing* emitter = CTCDParticleEmitter::Create(PExplosionDef->ExplosionBlendSmall, PExplosionDef->ExplosionBlendLarge, interpolate,
                StartPos + direction * (float)i * spacing, false);
            if (emitter && !emitter->IsDead())
                Emitters.push_back(std::make_pair(CIntelligentPointer<CThing>(emitter), GetWorld().GetFrame()));
        }
        CreatedEmitter = true;
    }
    if (PExplosionDef->CausesRumble) {
        C3DVector middle = (StartPos + EndPos) * 0.5f;
        CTCDRumble::Create(middle, PExplosionDef->RumbleStrength, PExplosionDef->RumbleLength, false);
    }
}
