// CParticleEmitter::Update() -- initialise on first use, do nothing while sleeping, track the emitter's movement (the
// velocity is refreshed unless both the old position and the velocity are still near zero), disable particle creation
// while waiting to sleep or when a 3D emitter is out of spawn range of the engine camera, update every active,
// unfinished particle system, and kill the emitter once none is left running
// Leaf: ?Update@CParticleEmitter@NParticleEngine@@QAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Also: local GetLengthSquared respelled GetSquaredMagnitude (the header / FableWin.pdb method, same computation).
// Naming wave 35c (caller respell): calls 0x00AEAB10 as NParticleEngine::GetEnvironmentInteraction() (?GetEnvironmentInteraction@NParticleEngine@@YIAAVCAEnvironmentInteraction@1@XZ, FableWin.pdb; was CIEngine* GetParticleEngine()); CIEngine stays the Initialise argument type.
// Naming wave 31 (family pek): the class is NParticleEngine::CParticleEmitter (Ego_r.pdb / FableWin.pdb): own row ?Update@CParticleEmitter@NParticleEngine@@
//   QAEXXZ (bare Leaf "Update" before), callees ?Initialise@CParticleEmitter@NParticleEngine@@QAE_NPAVCIEngine@@@Z 0x00AEE240 and
//   ?Kill@CParticleEmitter@NParticleEngine@@QAEXXZ 0x00AEE8C0 (were the global-class spellings)
// Naming wave 18: the shared const float 1e-4f at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record; was EPSILON).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AEE9F0, 0x1A3 bytes (padded to 432), plain `ret`.
// Callees: CParticleEmitter::Initialise(CIEngine*) 0x00AEE240, the engine getter 0x00AEAB10 (returns the global at
//   0x013D2E2C), the engine's virtual slot 6 (camera position, returned by value), GFWorld3DDistanceSmallerThan
//   0x006614F0 (__fastcall), NParticleEngine::CParticleSystem::Update 0x00AF59A0, CParticleEmitter::Kill 0x00AEE8C0.
//   Data: the near-zero epsilon 0x0129BA3C (0.0001f, squared at run time).
// Layout: retail differs from the Ego_r PDB (rebuild/include/engine/CParticleEmitter.h): every vector/CArray is 12
//   bytes here, so ParticleSystems sits at +0x08, UpdateParameters at +0x14, the flag word at +0x40, OldPos at +0x46,
//   Velocity at +0x52, Transform's translation at +0xD4 and MaxDrawDistance at +0x15C (PDB +0x168). Local model.
// Shape: GFWorld3DDistanceSmallerThan is the header inline whose out-of-line __fastcall copy is 0x006614F0; its body is
//   defined here (auto_inline off, byte-exact to the retail copy), so VC7.1 knows the call leaves the emitter alone and
//   keeps the flag word loaded before it for the ParticleCreationDisabled store. The near-zero tests repeat the
//   epsilon square (CSE'd and spilled to a frame word) and branch to the velocity refresh on `>`. The disable flag is a
//   bool local built from (bool) bitfield reads, and the running counter is zeroed before it (ebx pushed early).
#include "engine/C3DVector.h"
extern const float DELTA_NOTIONAL_ZERO;     // 0x0129BA3C
#pragma auto_inline(off)
__declspec(noinline) bool __fastcall GFWorld3DDistanceSmallerThan(const C3DVector& a, const C3DVector& b, float distance)   // 0x006614F0
{
    float dx = a.X - b.X, dy = a.Y - b.Y, dz = a.Z - b.Z;
    return dx * dx + dy * dy + dz * dz < distance * distance;
}
#pragma auto_inline(on)
namespace NParticleEngine {
template <class A, class B> class CParticleUpdateParameters { unsigned char _data[0x2c]; };
class CParticleSystem { public:
    unsigned char _pad00[0x50];
    unsigned char _bit0 : 1;
    unsigned char Active : 1;                                       // +0x50 bit 1
    unsigned char Finished : 1;                                     // +0x50 bit 2
    void Update(const CParticleUpdateParameters<unsigned long, unsigned long>& parameters);             // 0x00AF59A0
};
}
#include "engine/CCountedPointer.h"
class CIEngine;
namespace NParticleEngine {
class CAEnvironmentInteraction {
public:
    virtual void _v0(); virtual void _v1(); virtual void _v2(); virtual void _v3(); virtual void _v4(); virtual void _v5();
    virtual C3DVector GetCameraPosition();                          // slot 6
};
CAEnvironmentInteraction& __fastcall GetEnvironmentInteraction();   // 0x00AEAB10
}
class CMatrix3x4 { public: float M[9]; C3DVector Translation; };
#pragma pack(push, 1)
namespace NParticleEngine {
class CParticleEmitter {
public:
    void*                     __vftable;                            // +0x00
    unsigned char             _base_0x04[0x4];                      // +0x04
    CCountedPointer<NParticleEngine::CParticleSystem>* ParticleSystems_first;   // +0x08
    CCountedPointer<NParticleEngine::CParticleSystem>* ParticleSystems_last;    // +0x0C
    CCountedPointer<NParticleEngine::CParticleSystem>* ParticleSystems_end;     // +0x10
    NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long> UpdateParameters;                     // +0x14
    unsigned short            Priority : 3;                         // +0x40
    unsigned short            IsScreenDisplacement : 1;
    unsigned short            ReadZBuffer : 1;
    unsigned short            Dead : 1;
    unsigned short            ParticleCreationDisabled : 1;
    unsigned short            ContinuousEmitter : 1;
    unsigned short            Initialised : 1;
    unsigned short            WaitingToSleep : 1;
    unsigned short            Sleeping : 1;
    unsigned short            Emitter2D : 1;
    unsigned short            _bits12 : 4;
    unsigned char             _pad42[4];                            // +0x42
    C3DVector                 OldPos;                               // +0x46
    C3DVector                 Velocity;                             // +0x52
    unsigned char             _pad5e[0x52];                         // +0x5E
    CMatrix3x4                Transform;                            // +0xB0
    unsigned char             _padE0[0x7c];                         // +0xE0
    float                     MaxDrawDistance;                      // +0x15C
    bool Initialise(CIEngine* engine);                              // 0x00AEE240
    void Kill();                                                    // 0x00AEE8C0
    void Update();
};
}
#pragma pack(pop)
void NParticleEngine::CParticleEmitter::Update()
{
    if (!Initialised)
        Initialise(0);
    if ((bool)Sleeping)
        return;
    C3DVector position(Transform.Translation.X, Transform.Translation.Y, Transform.Translation.Z);
    if (OldPos.GetSquaredMagnitude() > DELTA_NOTIONAL_ZERO * DELTA_NOTIONAL_ZERO
        || Velocity.GetSquaredMagnitude() > DELTA_NOTIONAL_ZERO * DELTA_NOTIONAL_ZERO) {
        Velocity = position - OldPos;
        OldPos = position;
    } else {
        OldPos = position;
    }
    C3DVector camera = NParticleEngine::GetEnvironmentInteraction().GetCameraPosition();
    long running = 0;
    bool disable = (bool)WaitingToSleep
        || (!(bool)Emitter2D && !GFWorld3DDistanceSmallerThan(camera, position, MaxDrawDistance));
    ParticleCreationDisabled = disable;
    for (CCountedPointer<NParticleEngine::CParticleSystem>* it = ParticleSystems_first; it != ParticleSystems_last; ++it) {
        NParticleEngine::CParticleSystem* system = it->Data;
        if (system->Active && !system->Finished) {
            system->Update(UpdateParameters);
            ++running;
        }
    }
    if (!running)
        Kill();
}
