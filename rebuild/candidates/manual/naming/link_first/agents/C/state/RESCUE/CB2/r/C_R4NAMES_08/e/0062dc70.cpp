// public: virtual void * __thiscall CCreatureAction_PlayerInteractionInsult::`scalar deleting dtor'(unsigned int)
// Leaf: ??_GCCreatureAction_PlayerInteractionInsult@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0062DC70.
// Name: as in the PDB name sets; the class is the one of the shared header.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONINSULT_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_PLAYERINTERACTIONINSULT_CTOR
#include "engine/CCreatureAction_PlayerInteractionInsult.h"

void* MakeOne_0062dc70(const CCreatureAction_PlayerInteractionInsult& other) { return new CCreatureAction_PlayerInteractionInsult(other); }   // forces the vtable and with it the deleting destructor; not part of the retail body
