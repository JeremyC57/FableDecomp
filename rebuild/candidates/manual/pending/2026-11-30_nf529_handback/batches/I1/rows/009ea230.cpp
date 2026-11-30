// CGenericVar::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor of the header class: the
//   inline ~CGenericVar (this class's vtable 0x0129C3E4, ValString's ~CCharString 0x0099EAE0 at +8), then free for flag bit 0; returns this
// Leaf: ??_GCGenericVar@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EA230, length 39 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x0129C3E4, whose
//   RTTI type descriptor is .?AVCGenericVar@@ (rtti-vtables-full.tsv; slots 1-5 the five Init overloads 0x009EA210 .. 0x009EA190).
// Name (NF529, 2026-11-30, NF523 SELF_TARGET_VERDICTS slot_spelling_wrong, port_onto_header R520-2): Ego_r.pdb ??_GCGenericVar@@UAEPAXI@Z;
//   the vftable slot spelling is ??_ECGenericVar@@UAEPAXI@Z (FableWin.pdb). The self is unchanged; the row-local model (a stand-in root
//   CGenericVarRoot_009ea230 whose `virtual void v00()` placeholder sat at slot 0, Type +4, a local CCharString +8) moves onto
//   engine/CGenericVar.h under its existing opt-ins FABLE_RETAIL_CGENERICVAR_PASS27 + FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29 (the
//   inline `virtual ~CGenericVar() {}`, Type +4, ValString +8; no header edit), so slot 0 of the emitted ??_7CGenericVar@@6B@ is ??_E.
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#include "engine/CGenericVar.h"
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called. The implicit copy
// constructor (rulings NF526-1, NF528-2): the default constructor ??0CGenericVar@@QAE@XZ is the landed strong row 0x009EA150.
void EmitCGenericVarDeletingDestructor(const CGenericVar* p)
{
    delete new CGenericVar(*p);
}
}
