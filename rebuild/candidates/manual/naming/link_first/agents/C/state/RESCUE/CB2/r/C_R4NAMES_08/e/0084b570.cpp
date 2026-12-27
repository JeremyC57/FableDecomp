// public: virtual void * __thiscall CCreatureAction_PickUpJugToFill::`scalar deleting dtor'(unsigned int)
// Leaf: ??_GCCreatureAction_PickUpJugToFill@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0084B570.
// Name: as in the PDB name sets; the class is the one of the shared header.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_TAVERN_FILL_JUG_PASS30
#include "engine/CCreatureAction_PickUpJugToFill.h"

void* MakeOne_0084b570(const CCreatureAction_PickUpJugToFill& other) { return new CCreatureAction_PickUpJugToFill(other); }   // forces the vtable and with it the deleting destructor; not part of the retail body
