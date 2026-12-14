// Store both stack arguments at this+0 / this+4 and return `this`.
// __fastcall this=ecx (ret 8).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c1bd20 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0CFloatPair@@QAE@MM@Z
// Flags: /O2 /Oy /W3
// Descriptive: both calls in the position holder pass two floating-point bounds.
// Coordinator fix (pass 33 rows, route R-LNK2005-HEADER, 2026-12-14): retail emitted ??0CFloatPair@@QAE@MM@Z
//   once per user as a pick-any COMDAT; the row defined it strongly, so Codex pass 33 row 0x00C461E0, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its prelude below) and emits the
//   one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; form of 0x004CDAE0 / 0x008C7A70).
//   Was: a row-local model and strong definition (8 lines).
// Coordinator fix (pass 33 rows, route R-LNK2005-HEADER, 2026-12-14): retail emitted ??0CFloatPair@@QAE@MM@Z
//   once per user as a pick-any COMDAT; the row defined it strongly, so Codex pass 33 row 0x00C461E0, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its prelude below) and emits the
//   one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; form of 0x004CDAE0 / 0x008C7A70).
//   Was: a row-local model and strong definition (13 lines).
// Coordinator fix (pass 33 rows, route R-LNK2005-HEADER, 2026-12-14): retail emitted ??0CFloatPair@@QAE@MM@Z
//   once per user as a pick-any COMDAT; the row defined it strongly, so Codex pass 33 row 0x00C461E0, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its prelude below) and emits the
//   one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; form of 0x004CDAE0 / 0x008C7A70).
//   Was: a row-local model and strong definition (13 lines).
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_RAMPED_PARAM_SET_TARGET_PASS29
#define FABLE_RETAIL_AMBIENT_INTERPOLATORS_PASS32
#include "engine/CAmbientCube.h"
#include "engine/CFloatQuad.h"
#include <new>                                         // placement new (the scaffolding use below)

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared body out of line as a pick-any COMDAT (retail
// 0x00C1BD20 is that out-of-line copy). Internal to this TU; never called.
#pragma inline_depth(0)
void EmitOwnerConstructor(void* where) { new (where) CFloatPair(0.0f, 0.0f); }
#pragma inline_depth()
}
