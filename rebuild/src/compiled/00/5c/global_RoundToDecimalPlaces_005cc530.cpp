// GFRoundFloatNear(float value, long places) -- round value to the given number of decimal places: scale = 10^places (1.0f times 10.0f per place), value * scale rounded to the nearest integer, divided back by scale
// Grade: RELOCATION_MATCH (1 grade) -- rasm1 retail_asm: C++ body + a minimal 2-instruction inline-asm (no control flow) + the Retail-asm evidence line
// Retail-asm: 0x005CC552 `fstp [esp+0Ch]` / 0x005CC556 `fld dword ptr [esp+0Ch]` + 0x005CC55A `fistp dword ptr [esp+4]` -- the engine's inline-assembly float-to-long helper (the product stored to its by-value copy in the dead `value` slot and reloaded, a bare dword fistp into a frame word; the asm barrier also spills `scale` to [esp]). VC7.1 C++ `(long)x` calls __ftol2 and /QIfist (RTM 3077 and QFE 4035, with /Op, /Og or /G5-/G7) emits `fistp qword` into an 8-byte slot, /arch:SSE2 a cvttss2si: no C/C++ form gives the bare dword fistp, so it is the original's inline-asm.
// Helper (2026-11-03 asm twins): the retail inline-asm block is the shared engine/GFFloatToLongNear.h (two-path: the byte-matching asm, and a FABLE_PORTABLE C++ twin); this row carries no asm of its own.
// Leaf: ?GFRoundFloatNear@@YIMMJ@Z
// Retail: Fable.exe @ 0x005CC530, 59 bytes, `ret 4`: __fastcall (places in ecx, the float on the stack), result in st(0). No
//   direct callers (xref finds none).
// Name (acctB_b12b19 queue line, NFB14 2026-12-08): FableWin.pdb ?GFRoundFloatNear@@YIMMJ@Z @0x021BC850 (float __fastcall
//   GFRoundFloatNear(float, long)); not in Ego_r or the carved Ego_d names: one PDB, used as proven. The same body: the shared
//   engine/GFPackFloat.h GFRoundFloatNear text compiles to a 59-byte COMDAT pk-EQ to this address (B's row 0x00B1BC80 object).
//   Was the catalog's descriptive RoundToDecimalPlaces(long, float); the fastcall register use is the same either way.
// Constants: 0x0122DED8 = 1.0f (the scale's start), 0x01237F0C = 10.0f (one decimal place).
// Body: the engine/GFPackFloat.h text written out of line (the GFPackFloat 0x00AF8D50 precedent: the header's functions are
//   __forceinline, so the row defines the plain function); the scale lives in st(0) through the loop with `fst [esp]` copies on
//   both paths; the division reads the frame copy.
// Coordinator fix (pass 33 rows, route R-LNK2005-HEADER, 2026-12-14): retail emitted ?GFRoundFloatNear@@YIMMJ@Z
//   once per user as a pick-any COMDAT; the row defined it strongly, so Codex pass 33 row 0x00AFAE50, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its prelude below) and emits the
//   one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; form of 0x004CDAE0 / 0x008C7A70).
//   Was: a row-local model and strong definition (8 lines).
// Coordinator fix (pass 33 rows, route R-LNK2005-HEADER, 2026-12-14): retail emitted ?GFRoundFloatNear@@YIMMJ@Z
//   once per user as a pick-any COMDAT; the row defined it strongly, so Codex pass 33 row 0x00AFAE50, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its prelude below) and emits the
//   one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; form of 0x004CDAE0 / 0x008C7A70).
//   Was: a row-local model and strong definition (63 lines).
// Coordinator fix (pass 33 rows, route R-LNK2005-HEADER, 2026-12-14): retail emitted ?GFRoundFloatNear@@YIMMJ@Z
//   once per user as a pick-any COMDAT; the row defined it strongly, so Codex pass 33 row 0x00AFAE50, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its prelude below) and emits the
//   one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; form of 0x004CDAE0 / 0x008C7A70).
//   Was: a row-local model and strong definition (63 lines).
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
// 0x005CC530 is that out-of-line copy). Internal to this TU; never called.
typedef float (__fastcall *OwnerFn)(float, long);
OwnerFn ReferenceOwner() { return &GFRoundFloatNear; }
}
