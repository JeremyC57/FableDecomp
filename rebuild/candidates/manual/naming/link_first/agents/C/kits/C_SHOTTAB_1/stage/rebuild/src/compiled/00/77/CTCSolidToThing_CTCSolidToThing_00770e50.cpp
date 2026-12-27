// CTCSolidToThing::CTCSolidToThing(CThing& thing) -- the base's constructor, then the class's own table and an empty list of things
// Leaf: ??0CTCSolidToThing@@QAE@AAVCThing@@@Z
// Retail: Fable.exe 0x00770E50, 36 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: CTCBase::CTCBase 0x00686800.
#define FABLE_RETAIL_CTCSOLIDTOTHING
#define FABLE_RETAIL_CTCSOLIDTOTHING_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CTCSOLIDTOTHING_CTOR_PASS23
#define FABLE_RETAIL_SOLID_TO_THING_LIFETIME_PASS33
#define FABLE_RETAIL_CTCSOLIDTOTHING_FRAME_PASS33
#define FABLE_RETAIL_CTCSOLIDTOTHING_VSLOTS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/CThing.h"
#include "engine/CTCSolidToThing.h"

CTCSolidToThing::CTCSolidToThing(CThing& thing) : CTCBase(thing)
{
}
