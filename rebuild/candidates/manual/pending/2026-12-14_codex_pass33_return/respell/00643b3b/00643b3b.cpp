// Leaf: ?IsAwareOfThing@CTCPerceiveThing@@QBE_NXZ
// Flags: /O2 /Oy /W3 /Os
// FableWin 01F43D20. The live awareness timer has a floating zero sentinel.
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARE_CALLED
#include "engine/CTCPerceiveThing.h"

bool CTCPerceiveThing::IsAwareOfThing() const
{
    return AwarenessTimer != 0.0f;
}
