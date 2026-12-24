// CScriptThing::MsgGetThingsKilled -- forwards to the implementation object through the private PImp (null -> false)
// Leaf: ?MsgGetThingsKilled@CScriptThing@@UBE_NAAV?$vector@KV?$allocator@K@std@@@std@@@Z
// Signature port (NF320, 2026-11-23): defined on the real class of engine/CScriptThing.h under FABLE_RETAIL_NSCRIPT with the PDB parameter
//   type (was ?MsgGetThingsKilled@CScriptThing_Methods@@QAE_NH@Z); the retail RTTI vftable placement (ghidra_out/labels_rtti_port.tsv) names this PDB member here.
//   The body forwards through the private PImp (CCountedPointer<CScriptThing>, Data at +0x04) as the landed NScript in-TU copies spell
//   it; the forwarded call is the pointee's own virtual (vtable slot / address: 55 0x004AAEE0).
// CScriptThing::MsgGetThingsKilled @ 0x004aaee0
// mov ecx,[ecx+4]; test; jne L; xor al,al; ret 4; L: mov eax,[ecx]; jmp [eax+0xdc]
// Selection (C_RESLOT_3): the text is the opt-in FABLE_RETAIL_CSCRIPTTHING_THINGSKILLED_INLINE of engine/CScriptThing.h. The function is inline in retail's header:
//   expanded in Fable.exe at 0x00EF5272 to 0x00EF5297, supplied by global_console.obj in both PDBs. So the home is pick-any, as every other unit that has it.
// Preamble: the landed precedent CThingSwitch_vectordeletingdestructor_00ea86c0.cpp (CCountedPointer before the NScript class model).
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_THINGSKILLED_INLINE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"

// Fidelity: scaffolding, not retail. A direct call that the compiler may not expand makes this unit emit the inline function (the graded leaf). Never called.
#pragma inline_depth(0)
namespace {
bool ReferenceMsgGetThingsKilled(const CScriptThing& thing, std::vector<unsigned long,std::allocator<unsigned long> >& killed)
{
    return thing.CScriptThing::MsgGetThingsKilled(killed);
}
}
#pragma inline_depth()
