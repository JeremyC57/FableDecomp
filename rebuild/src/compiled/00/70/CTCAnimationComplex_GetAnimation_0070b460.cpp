//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0070b460 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetAnimation@CTCAnimationComplex@@QAEAAVCAnimateThing@@XZ
// Flags: /O2 /Oy /W3
// FableWin 01EADC00. The non-null animator is returned by reference.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCANIMATIONCOMPLEX_FULL
#define FABLE_RETAIL_CTCANIMATIONCOMPLEX_GETANIMATION_PASS26
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CTCAnimationComplex.h"

CAnimateThing& CTCAnimationComplex::GetAnimation()
{
    return *PAnimation;
}
