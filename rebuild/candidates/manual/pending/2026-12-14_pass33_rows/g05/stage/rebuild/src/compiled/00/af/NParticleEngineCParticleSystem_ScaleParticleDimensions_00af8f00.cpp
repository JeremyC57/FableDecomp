// NParticleEngine::CParticleSystem::ScaleParticleDimensions(C2DVector&) const -- when ScaleParticles is set, scale the 2D size by the largest component of the system scale
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AF8F00, length 117 bytes (padded to 128).
// Leaf: ?ScaleParticleDimensions@CParticleSystem@NParticleEngine@@QBEXAAVC2DVector@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Callees: none.
// Layout: Ego_r.pdb CParticleSystem minus 0x1c (retail 12-byte CVectorMap / 4-byte STLport lists / 0x24-byte update
// parameters): the bool bit-field byte +0x50 (ScaleParticles = bit 7, tested with `test al,al ; jns`), Scale (C3DVector) +0x60.
// Shape: the largest scale component comes from the nested macro MAX(MAX(x, y), z) (`(a) > (b) ? (a) : (b)`), which
// re-evaluates the inner MAX on the taken arm -- hence the second x/y compare; the size is scaled by an inline
// C2DVector::operator*=(float) (`fld st(0) ; fmul [eax] ; fstp [eax] ; fmul [eax+4] ; fstp [eax+4]`), tail-duplicated per arm.
// Coordinator fix (pass 33 rows, route R-LNK2005-HEADER, 2026-12-14): retail emitted ?ScaleParticleDimensions@CParticleSystem@NParticleEngine@@QBEXAAVC2DVector@@@Z
//   once per user as a pick-any COMDAT; the row defined it strongly, so Codex pass 33 row 0x00AFAE50, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its prelude below) and emits the
//   one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; form of 0x004CDAE0 / 0x008C7A70).
//   Was: a row-local model and strong definition (31 lines).
// Coordinator fix (pass 33 rows, route R-LNK2005-HEADER, 2026-12-14): retail emitted ?ScaleParticleDimensions@CParticleSystem@NParticleEngine@@QBEXAAVC2DVector@@@Z
//   once per user as a pick-any COMDAT; the row defined it strongly, so Codex pass 33 row 0x00AFAE50, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its prelude below) and emits the
//   one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; form of 0x004CDAE0 / 0x008C7A70).
//   Was: a row-local model and strong definition (63 lines).
// Coordinator fix (pass 33 rows, route R-LNK2005-HEADER, 2026-12-14): retail emitted ?ScaleParticleDimensions@CParticleSystem@NParticleEngine@@QBEXAAVC2DVector@@@Z
//   once per user as a pick-any COMDAT; the row defined it strongly, so Codex pass 33 row 0x00AFAE50, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its prelude below) and emits the
//   one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; form of 0x004CDAE0 / 0x008C7A70).
//   Was: a row-local model and strong definition (63 lines).
// Coordinator fix (pass 33 rows, route R-LNK2005-HEADER, 2026-12-14): retail emitted ?ScaleParticleDimensions@CParticleSystem@NParticleEngine@@QBEXAAVC2DVector@@@Z
//   once per user as a pick-any COMDAT; the row defined it strongly, so Codex pass 33 row 0x00AFAE50, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its prelude below) and emits the
//   one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; form of 0x004CDAE0 / 0x008C7A70).
//   Was: a row-local model and strong definition (55 lines).
#define FABLE_RETAIL_CPARTICLE_BOUNDING_ACTIVE_OWNER_PASS32
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMPOINT_COMPONENT_PRODUCTS
#define FABLE_RETAIL_C3DVECTOR_ACCURATE_MAGNITUDE
#define FABLE_RETAIL_CPARTICLE_BOUNDING_POS_PASS32
#define FABLE_RETAIL_CPARTICLE_BOUNDING_ACTIVE_PASS24
#define FABLE_RETAIL_CPARTICLE_BOUNDING_RECORDED_PASS24
#define FABLE_RETAIL_CPARTICLESYSTEM_BOUNDING_TRANSFORM_PASS24
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHIC
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHICINFOFRAME
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMVECTOR
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CGRAPHICDATABANK_ORIGINAL_METHODS_PASS22
#define FABLE_RETAIL_CGRAPHICINFO_PASS22_SPRITE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CQUATERNION_MULASSIGN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMPOINT
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_C3DBOUNDINGSPHERE_ADDTOBOUNDS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CPARTICLESYSTEM
#define FABLE_RETAIL_CPARTICLESYSTEM_UPDATE
#define FABLE_RETAIL_CPARTICLESYSTEM_SCALE
#define FABLE_RETAIL_CPARTICLESYSTEM_SCALEPARTICLEDIMENSIONS_C2DVECTOR_INLINE
#define FABLE_RETAIL_CPARTICLE_SPRITE
#define FABLE_RETAIL_CPSCRENDERSPRITE_BOUNDING_PASS24
#define FABLE_RETAIL_CGRAPHICINFO_SPRITE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/C3DBoundingSphere.h"
#include "engine/GFPackFloat.h"
#include "engine/GFGetInterpolatedValue.h"
#include "engine/GFFloatToLongCeil.h"
#include "engine/GFFastFloatToLong.h"
#include "engine/CPSCRenderSprite.h"
#include "engine/CParticleSystem.h"
#include "engine/CParticle.h"
#include "engine/CGraphicDataBank.h"
#include "engine/CGraphicInfo.h"
#include "engine/CGraphicInfoFrame.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared body out of line as a pick-any COMDAT (retail
// 0x00AF8F00 is that out-of-line copy). Internal to this TU; never called.
typedef void (NParticleEngine::CParticleSystem::*OwnerFn)(C2DVector&) const;
OwnerFn ReferenceOwner() { return &NParticleEngine::CParticleSystem::ScaleParticleDimensions; }
}
