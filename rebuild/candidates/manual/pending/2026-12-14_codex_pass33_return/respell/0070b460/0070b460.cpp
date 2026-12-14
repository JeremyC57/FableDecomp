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
