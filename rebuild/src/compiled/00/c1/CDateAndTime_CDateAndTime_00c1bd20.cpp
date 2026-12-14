// Store both stack arguments at this+0 / this+4 and return `this`.
// __fastcall this=ecx (ret 8).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c1bd20 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0CFloatPair@@QAE@MM@Z
// Flags: /O2 /Oy /W3
// Descriptive: both calls in the position holder pass two floating-point bounds.
#define FABLE_RETAIL_LIBPK_SOUND_RANGES_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/CSoundPosition.h"

CFloatPair::CFloatPair(float minimum, float maximum)
    : X(minimum), Y(maximum)
{
}
