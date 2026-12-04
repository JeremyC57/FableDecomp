// Leaf: ?Alloc@CTCTavernBar@@SIPAVCTCBase@@AAVCThing@@@Z
// Flags: /O1
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/CTCTavernBar.h"

CTCBase* __fastcall CTCTavernBar::Alloc(CThing& thing)
{
    return new CTCTavernBar(thing);
}
