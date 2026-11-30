// CCreatureAction_UnsheatheItemFromInventory::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the
//   destructor, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCCreatureAction_UnsheatheItemFromInventory@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006A08B0, 30 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x0125CCBC, whose RTTI type
//   descriptor is .?AVCCreatureAction_UnsheatheItemFromInventory@@ (rtti-vtables-full.tsv).
// Name (NF529, 2026-11-30, NF525 PORT_SCREEN port_onto_header candidate): Ego_d carved names ??_GCCreatureAction_UnsheatheItemFromInventory@@UAEPAXI@Z; Ego_r.pdb + FableWin.pdb ??_ECCreatureAction_UnsheatheItemFromInventory@@UAEPAXI@Z, the vftable slot spelling.
//   Was ?CCreatureAction_UnsheatheItemFromInventory_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_UnsheatheItemFromInventory@@HI@Z on a row-local model; now the member VC7.1 emits for the shared
//   header class (engine/CCreatureAction_UnsheatheItemFromInventory.h under the existing opt-in(s) FABLE_RETAIL_CCHARSTRING+FABLE_RETAIL_BASE_OBJECT+FABLE_RETAIL_CCREATUREACTIONBASE, defined row-side (R522-1); no header edit).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "fable_string.h"
#include "engine/CCreatureAction_UnsheatheItemFromInventory.h"
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCCreatureAction_UnsheatheItemFromInventoryDeletingDestructor(const CCreatureAction_UnsheatheItemFromInventory* p)
{
    delete new CCreatureAction_UnsheatheItemFromInventory(*p);   // implicit copy constructor (rulings NF526-1, NF528-2)
}
}
