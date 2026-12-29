// NParticleEngine::CPSCOrbit::StartUpdate(const CParticleUpdateParameters<unsigned long, unsigned long>& params) -- per-frame orbit update: on the first frame seed the three orbit states and run four warm-up steps, then advance each orbit around the component's current centre
// Leaf: ?StartUpdate@CPSCOrbit@NParticleEngine@@UAEXABV?$CParticleUpdateParameters@KK@2@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Naming wave 35c (caller respell): calls 0x00AEAA00 under its PDB name NParticleEngine::GetOneOverTickRate (?GetOneOverTickRate@NParticleEngine@@YIMXZ; no arguments, so the __fastcall call site is unchanged). Calls 0x00AEAAD0 as NParticleEngine::GetRandomSeed (?GetRandomSeed@NParticleEngine@@YIAAKXZ, FableWin.pdb + Ego_r.pdb; was ?GetParticleRandomSeed@@YAPAKXZ; no arguments, the call site is unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B16D50, length 339 bytes (padded to 352), `ret 4`.
// Callees: particle frame-time getter @ 0x00AEAA00 (fld of the float @ 0x01399508; manifest "GetMaxDrawDistance"),
//          particle random-seed getter @ 0x00AEAAD0 (returns &seed @ 0x013D2E10; manifest "AddChildPrimitive" is wrong),
//          COrbitState::Initialise(const COrbitSettings&, unsigned long*) @ 0x00B161A0 (landed),
//          CPSCBase::GetCurrentPositionLocal(params, const unsigned long& param, float, bool, unsigned long) const @ 0x00AF2780
//          (by-value C3DVector, hidden result pointer; manifest "CParticleUpdateParameters_TransformPosition"),
//          COrbitState::Update(const COrbitSettings&, CMatrix3x4&, float) @ 0x00B16410.
// Identity: Ego_r.pdb `?StartUpdate@CPSCOrbit@NParticleEngine@@UAEXABV?$CParticleUpdateParameters@KK@2@@Z`.
// Layout: engine/NParticleEngine_CPSCOrbit.h: CPSCBase (vptr, ParticleSystem +4, UpdateStarted bit 0 of +8),
//   CentreParam +0xc, Orbits[3] (0x30) +0x10, OrbitStates[3] (0x44) +0xa0, LifeTimer +0x16c, LifeTimeSecs +0x170.
// Shape: the warm-up count is 1 or 4 (an unsigned loop VC turns into a down-counter in the dead `params` slot); the transform
//   handed to every Update is rebuilt each pass as an identity rotation (chained zero/one assignments, stored from E32/E33
//   downwards) with the centre as translation.
#define FABLE_RETAIL_CPSCBASE_GETCURRENTPOSITIONLOCAL
#include "engine/C3DVector.h"
#include "engine/CMatrix3x4.h"
#include "engine/NParticleEngine_CPSCOrbit.h"

namespace NParticleEngine {

float __fastcall GetOneOverTickRate();                       // 0x00AEAA00
unsigned long& __fastcall GetRandomSeed();                   // 0x00AEAAD0

void CPSCOrbit::StartUpdate(const CParticleUpdateParameters<unsigned long, unsigned long>& params)
{
    SetUpdateStarted(true);
    float frameTime = NParticleEngine::GetOneOverTickRate();
    unsigned long updates = 1;
    if (LifeTimer == 0) {
        for (int i = 0; i < 3; ++i)
            OrbitStates[i].Initialise(Orbits[i], &NParticleEngine::GetRandomSeed());
        updates = 4;
        LifeTimeSecs = -frameTime;
    }
    C3DVector centre = GetCurrentPositionLocal(params, CentreParam, 1.0f, false, 0);
    for (unsigned long n = 0; n < updates; ++n) {
        CMatrix3x4 transform;
        transform.E12 = transform.E13 = transform.E21 = transform.E23 = transform.E31 = transform.E32 = 0.0f;
        transform.E11 = transform.E22 = transform.E33 = 1.0f;
        transform.E41 = centre.X;
        transform.E42 = centre.Y;
        transform.E43 = centre.Z;
        for (int i = 0; i < 3; ++i)
            OrbitStates[i].Update(Orbits[i], transform, LifeTimeSecs);
        LifeTimeSecs = frameTime + LifeTimeSecs;
    }
    ++LifeTimer;
}

} // namespace NParticleEngine