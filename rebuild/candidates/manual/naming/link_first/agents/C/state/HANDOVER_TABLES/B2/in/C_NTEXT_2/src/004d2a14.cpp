// CTCSimpleAppearanceMorph::Alloc(CThing&) -- the factory of the component: a new CTCSimpleAppearanceMorph for the thing
// Leaf: ?Alloc@CTCSimpleAppearanceMorph@@SIPAVCTCBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D2A14, 29 bytes, `__fastcall`; size-optimised TU.
// Callees: operator new 0x00BFEA1A (0x14 bytes), CTCSimpleAppearanceMorph::CTCSimpleAppearanceMorph 0x00727580.
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_VT_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_map.h"
#include "engine/CTCSimpleAppearanceMorph.h"
CTCBase* FABLE_FASTCALL CTCSimpleAppearanceMorph::Alloc(CThing& thing)
{
    return new CTCSimpleAppearanceMorph(thing);
}
