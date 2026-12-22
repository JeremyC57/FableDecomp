// NParticleEngine::CParticle::ClearParentHandle(long group) -- clear the handle of one primitive group and its id list; the storage of both stays
// Leaf: ?ClearParentHandle@CParticle@NParticleEngine@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF70D0.
// Identity: Ego_r.pdb members PrimIDList (+0x84) and ParentHandleList (+0x90) are the two vectors the body indexes in step; the only void(long) method of
//   the class that clears one entry; FableWin.pdb lists the name. Inline in the retail ClearParticle / ClearDecal; this is the out-of-line copy
//   (no xrefs). The twin 0x00AF7170 has the other class's offsets.
// Callees: the primitive's slot 3 (last handle released) and slot 1 (count reached zero), memmove 0x00BFEAE6.
// Was modelled over a row-local CEngineInternalPrimitive2DViewport::ClearChildPrimitive.
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_INNER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_DTOR
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CQUATERNION_PARTICLE_UPDATE
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CPARTICLE_CLEARPARTICLE
#define FABLE_RETAIL_CPARTICLE_CLEARPARENTHANDLE_ERASE
#include "engine/CParticle.h"

namespace {   // Fidelity: scaffolding, not retail (emits the header's inline body as the pick-any COMDAT its callers' copies are; never called)
typedef void (NParticleEngine::CParticle::*ClearParentHandlePtr)(long);
ClearParentHandlePtr AddressOfClearParentHandle() { return &NParticleEngine::CParticle::ClearParentHandle; }
}
