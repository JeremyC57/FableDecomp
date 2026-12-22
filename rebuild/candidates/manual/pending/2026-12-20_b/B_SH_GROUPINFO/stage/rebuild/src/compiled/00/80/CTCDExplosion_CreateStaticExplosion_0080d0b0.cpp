// CTCDExplosion::CreateStaticExplosion() -- when the explosion def has an emitter: place emitters along the explosion line
// (one per damage radius, plus one) and remember each live one with its creation frame; then, when the def asks for it,
// shake the camera at the middle of the line
// Leaf: ?CreateStaticExplosion@CTCDExplosion@@AAEXXZ
// Naming wave 18: the shared const float 1e-4f at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record; was EPSILON).
//
// Retail 0x0080D0B0, 580 bytes, plain `ret` (8-aligned frame).
// Callees: NParticleEngine::GetParticleEmitterManager @ 0x00AEAAF0 (__fastcall), __ftol2 @ 0x00BFEA70, C3DVector::AccurateNormalise @ 0x00A14440, the
// explosion def's emitter spacing @ 0x0080C190, CTCDParticleEmitter::Create @ 0x006E11F0 (static __fastcall), CTCBase::GetWorld
// @ 0x00686A70, CWorld::GetFrame @ 0x0049D870 (static), CBaseIntelligentPointer ctor @ 0x00A01B10 / SetPItem @ 0x00A01B90 /
// GetPItem @ 0x00A01B50 / dtor @ 0x00A01C10 (vtable 0x01238C6C), the emitter vector's push_back @ 0x00789515,
// CreateCameraShake @ 0x007F1B70 (__fastcall). Constants: 1.0f, 1e-4f, 0.5f.
// Layout: Ego_r.pdb CTCDExplosion as the landed FrameUpdate (0x0080D750): DamageRadius +0x0c, StartPos +0x20, EndPos +0x2c,
// PExplosionDef +0x38, CreatedEmitter +0x3c, Emitters +0x40; CExplosionDef emitter def +0x3c / +0x40, camera shake flag
// +0x66, shake strength +0x68 / +0x6c (descriptive).
#include <math.h>
#pragma intrinsic(sqrt)
class C3DVector { public:
    float X, Y, Z;
    C3DVector() { }
    C3DVector(float x, float y, float z) : X(x), Y(y), Z(z) { }
    float MagnitudeSquared() const { return Z * Z + Y * Y + X * X; }
    float Magnitude() const { return (float)sqrt(X * X + Y * Y + Z * Z); }
    C3DVector& AccurateNormalise();                                        // 0x00A14440 (Ego_r ?AccurateNormalise@C3DVector@@QAEAAV1@XZ)
};
inline C3DVector operator+(const C3DVector& a, const C3DVector& b) { return C3DVector(a.X + b.X, a.Y + b.Y, a.Z + b.Z); }
inline C3DVector operator-(const C3DVector& a, const C3DVector& b) { return C3DVector(a.X - b.X, a.Y - b.Y, a.Z - b.Z); }
inline C3DVector operator*(const C3DVector& a, float s) { return C3DVector(a.X * s, a.Y * s, a.Z * s); }
#include "engine/CThing.h"
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "engine/CIntelligentPointer.h"

struct SEmitter {                                            // pair<CIntelligentPointer<CThing>, long>
    CIntelligentPointer<CThing> first;
    long                second;
    SEmitter(const CIntelligentPointer<CThing>& a, const long& b) : first(a), second(b) { }
};
struct CEmitterVector {
    SEmitter* _M_start;
    SEmitter* _M_finish;
    SEmitter* _M_end_of_storage;
    void push_back(const SEmitter& value);                   // 0x00789515
};
class CExplosionDef { public:
    unsigned char _pad00[0x3c];
    long  EmitterDefIndex;                                   // +0x3c
    long  EmitterParam;                                      // +0x40
    unsigned char _pad44[0x66 - 0x44];
    bool  ShakeCamera;                                       // +0x66
    long  ShakeStrength;                                     // +0x68
    long  ShakeDuration;                                     // +0x6c
};
namespace { float __fastcall GetExplosionEffectInterpolate(const CExplosionDef& def, float radius); }   // 0x0080C190 (file-local in Ego_r.pdb)
// NF158 (q4754): 0x00AEAAF0 is Ego_r.pdb / FableWin.pdb ?GetParticleEmitterManager@NParticleEngine@@YIAAVCParticleEmitterManager@1@XZ
//   (free __fastcall in NParticleEngine, reference return; the declaration of engine/CParticleEmitterManager.h, which this row cannot
//   include because it models C3DVector locally); was the stand-in static CParticleEmitterManager::Get() (a local class model, dropped).
namespace NParticleEngine {
class CParticleEmitterManager;
CParticleEmitterManager& FABLE_FASTCALL GetParticleEmitterManager();   // 0x00AEAAF0
}
// NF122 (2026-11-20, q6226): 0x006E11F0 is Ego_r.pdb / FableWin.pdb ?Create@CTCDParticleEmitter@@SIPAVCThing@@JJMABVC3DVector@@_N@Z
//   (static __fastcall; Ego_r 0x00535970, FableWin 0x01D62B20), declared by engine/CTCDParticleEmitter.h (partial mode METHODS_ONLY:
//   this row models CThing locally); was the stand-in static CParticleEmitterManager::CreateEmitter(long, long, float, const C3DVector&, long).
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_METHODS_ONLY
#include "engine/CTCDParticleEmitter.h"
enum EQuakeStrength { };                                  // agentNF19: CTCDRumble quake enums (values unused here)
enum EQuakeLength { };
class CTCDRumble { public:
    static CThing* __fastcall Create(const C3DVector& position, EQuakeStrength strength, EQuakeLength length, bool flag);   // 0x007F1B70 ?Create@CTCDRumble@@SIPAVCThing@@ABVC3DVector@@W4EQuakeStrength@@W4EQuakeLength@@_N@Z (Ego_r 0x007EB500)
};
extern const float DELTA_NOTIONAL_ZERO;           // 0x0129BA3C (1e-4f)
class CWorld { public: static long __fastcall GetFrame(); };   // 0x0049D870
class CTCBase
{
public:
    virtual void v00();
protected:
    CWorld& GetWorld() const;   // 0x00686A70
};
class CTCDriverBase : public CTCBase
{
public:
};

class CTCDExplosion : public CTCDriverBase { public:
    CThing* ParentThing;                                     // +0x04
    unsigned char _pad08[0x0c - 0x08];
    float DamageRadius;                                      // +0x0c
    float PhysicsRadius;                                     // +0x10
    float MaxDamage;                                         // +0x14
    long  FireDamage;                                        // +0x18
    long  ExplosionLifeTimer;                                // +0x1c
    C3DVector StartPos;                                      // +0x20
    C3DVector EndPos;                                        // +0x2c
    const CExplosionDef* PExplosionDef;                      // +0x38
    bool  CreatedEmitter;                                    // +0x3c
    bool  NeedToTriggerExplosion;                            // +0x3d
    CEmitterVector Emitters;                                 // +0x40
    private:
    void CreateStaticExplosion();
    public:
};

void CTCDExplosion::CreateStaticExplosion()
{
    float radius = DamageRadius;
    NParticleEngine::CParticleEmitterManager& manager = NParticleEngine::GetParticleEmitterManager();
    if (PExplosionDef->EmitterDefIndex >= 0) {
        long count = (long)((EndPos - StartPos).Magnitude() / radius + 1.0f);
        C3DVector direction = EndPos - StartPos;
        if (direction.MagnitudeSquared() > DELTA_NOTIONAL_ZERO * DELTA_NOTIONAL_ZERO)
            direction.AccurateNormalise();
        float spacing = GetExplosionEffectInterpolate(*PExplosionDef, radius);
        for (long i = 0; i != count; ++i) {
            C3DVector pos = StartPos + direction * (float)i * radius;
            CThing* emitter = CTCDParticleEmitter::Create(PExplosionDef->EmitterDefIndex, PExplosionDef->EmitterParam, spacing, pos, false);
            if (emitter && !emitter->IsDead()) {
                long frame = GetWorld().GetFrame();
                Emitters.push_back(SEmitter(CIntelligentPointer<CThing>(emitter), frame));
            }
        }
        CreatedEmitter = true;
    }
    if (PExplosionDef->ShakeCamera) {
        C3DVector middle = (StartPos + EndPos) * 0.5f;
        CTCDRumble::Create(middle, (EQuakeStrength)PExplosionDef->ShakeStrength, (EQuakeLength)PExplosionDef->ShakeDuration, false);
    }
}