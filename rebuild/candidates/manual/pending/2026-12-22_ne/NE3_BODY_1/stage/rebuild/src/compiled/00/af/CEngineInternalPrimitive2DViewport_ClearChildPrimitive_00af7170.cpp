// NParticleEngine::CDecal::ClearParentHandle(long group) -- clear the handle of one primitive group and its id list; the storage of both stays
// Leaf: ?ClearParentHandle@CDecal@NParticleEngine@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF7170.
// Identity: Ego_r.pdb members PrimIDList (+0x5C) and ParentHandleList (+0x68) are the two vectors the body indexes in step; the only void(long) method of
//   the class that clears one entry; FableWin.pdb lists the name. Inline in the retail ClearParticle / ClearDecal; this is the out-of-line copy
//   (no xrefs). The twin 0x00AF70D0 has the other class's offsets.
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
#define FABLE_RETAIL_CDECAL
#define FABLE_RETAIL_CDECAL_CLEAR
#define FABLE_RETAIL_CDECAL_CLEARPARENTHANDLE_ERASE
#include "engine/CDecal.h"

namespace {   // Fidelity: scaffolding, not retail (emits the header's inline body as the pick-any COMDAT its callers' copies are; never called)
typedef void (NParticleEngine::CDecal::*ClearParentHandlePtr)(long);
ClearParentHandlePtr AddressOfClearParentHandle() { return &NParticleEngine::CDecal::ClearParentHandle; }
}
