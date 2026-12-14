// CParticleEmitter::ClearAllParticles(CIEngine* engine) -- once (guarded by the ClearedParticles bit-field, bit 3 of +0x45): every particle system clears its particles from the emitter's primitive group, then the flag is set
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AED140, length 52 bytes (`ret 4`; the engine argument is not read).
// Callees: NParticleEngine::CParticleSystem::ClearAllParticles(const CEnginePrimitiveHandle&) @ 0x00AF58A0 (walks the system's Particles list (+0x1c)).
// Identity: the manifest names both this body and its twin "CParticleEmitter::ClearAllDecals"; the
// callee walks the system's Particles list (+0x1c) (PDB NParticleEngine::CParticleSystem: Particles +32 / Decals +44, retail +0x1c /
// +0x20) and the guard is the PDB bit-field ClearedParticles, so this one is ClearAllParticles. The twin uses bit 4 and ClearAllDecals 0x00AF58D0 (0x00AED1E0); every
// caller calls both in a row.
// Layout (retail; PDB CParticleEmitter with the 12-byte retail vector and 16-byte CVectorMaps, i.e.
// 0xc below the PDB from PrimitiveGroupHandle on): ParticleSystems +0x08, UpdateParameters +0x14
// (0x24 bytes, see 0x00AF0610), PrimitiveGroupHandle +0x38, the PDB bit-field groups at +0x40
// (ushort: Priority..Emitter2D), +0x42 (Emitter2DLayer), +0x44 and +0x45 (EnableDithering,
// CalcBoundingSphereOnceOnly, BoundingSphereValid, ClearedParticles, ClearedDecals).
// engine/CParticleEmitter.h carries the PDB offsets and opaque bit-field bytes, so the emitter is
// modelled locally.
// Shape: the bit-field test/set are `test byte ptr [edi+45h],8` / `or byte ptr [edi+45h],8`; the
// handle's address is formed in ebp once, inside the non-empty path; `last` re-read each pass.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NF502 scope route: CParticleEmitter lives in NParticleEngine (the PDB spelling's scope)
//   Naming (NF502 scope route, R499-5): CParticleEmitter moved into NParticleEngine from the PDB spelling (was ?ClearAllParticles@CParticleEmitter@@QAEXPAVCIEngine@@@Z); body unchanged
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00aed140 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?ClearAllParticles@CParticleEmitter@NParticleEngine@@QAEXPAVCIEngine@@@Z
// Flags: /O2 /Oy /W3
// STLport iterator by mutable reference, matching the shared particle system.
#define FABLE_RETAIL_CPARTICLESYSTEM_CLEAR_ALL_PASS33
#define FABLE_RETAIL_CPARTICLEEMITTER_CLEAR_ALL_PASS33
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_INNER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_DTOR
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CQUATERNION_PARTICLE_UPDATE
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CPARTICLE_CLEARPARTICLE
#define FABLE_RETAIL_CPARTICLESYSTEM
#define FABLE_RETAIL_CPARTICLESYSTEM_UPDATE
class CIEngine;
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CParticleSystem.h"
#include "engine/CParticle.h"
#include "engine/CIEngine.h"

namespace NParticleEngine {
void CParticleEmitter::ClearAllParticles(CIEngine* engine)
{
    if (!ClearedParticles) {
        for (std::vector<CCountedPointer<CParticleSystem> >::iterator it=ParticleSystems.begin();
             it!=ParticleSystems.end(); ++it)
            (*it)->ClearAllParticles(PrimitiveGroupHandle);
        ClearedParticles=true;
    }
}
}
