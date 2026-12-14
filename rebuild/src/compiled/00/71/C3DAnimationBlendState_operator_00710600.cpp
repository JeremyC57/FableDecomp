// C3DAnimationBlendState::operator=(const C3DAnimationBlendState&) -- copies the intrusive counted pointer at +4 (release old, adopt new, addref) and returns *this
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00710600, length 59 bytes.
// Callees: CIVCountedPointeeBase vtable slot 1 (Delete, `call [eax+4]`) when the count reaches zero.
// The manifest label (C3DAnimationBlendState::operator=) is a propagated name: the body is the
// memberwise assignment of a {vptr, CIVCountedPointer} object (the same 8-byte layout as
// C3DAnimationBlendState / CEnginePrimitiveHandle, see engine/CIVCountedPointeeBase.h for the
// pointee: vptr + IVRefCount at +4). The inlined CIVCountedPointer::operator= skips when both
// hold the same object, releases the old one (`dec [ecx+4] ; jne`, virtual slot 1 at zero, then a
// null store), re-reads other's pointer (the argument is a reference, so it is reloaded after the
// virtual call), stores it and bumps the count. The vptr is not copied.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/0070e2a0/respell/00710600 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??4C3DAnimationBlendState@@QAEAAV0@ABV0@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_COUNT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_ISNULL
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_TYPED_DATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_GENERATED_SPECIALS_PASS23
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DAnimationBlendState.h"

namespace {
typedef C3DAnimationBlendState& (C3DAnimationBlendState::*Assignment)(const C3DAnimationBlendState&);
static Assignment const& assignment = &C3DAnimationBlendState::operator=;
}
