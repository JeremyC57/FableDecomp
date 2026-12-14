// Leaf: ??0CTCSolidToThing@@QAE@AAVCThing@@@Z
// Flags: /O2 /Oy /W3
// Inline-budget: the native virtual cleanup calls the NotSolidToThings destructor.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCSOLIDTOTHING
#define FABLE_RETAIL_CTCSOLIDTOTHING_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CTCSOLIDTOTHING_CTOR_PASS23
#define FABLE_RETAIL_CTCSOLIDTOTHING_VSLOTS
#define FABLE_RETAIL_CTCSOLIDTOTHING_FRAME_PASS33
#define FABLE_RETAIL_SOLID_TO_THING_LIFETIME_PASS33
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCSolidToThing.h"

CTCSolidToThing::CTCSolidToThing(CThing& owner) : CTCBase(owner)
{
}
