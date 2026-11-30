// CStreamingFontBank::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the
//   destructor, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCStreamingFontBank@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009A4E40, 30 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x0129AB54, whose RTTI type
//   descriptor is .?AVCStreamingFontBank@@ (rtti-vtables-full.tsv).
// Name (NF529, 2026-11-30, NF525 PORT_SCREEN port_onto_header candidate): Ego_r.pdb ??_GCStreamingFontBank@@UAEPAXI@Z; FableWin.pdb ??_ECStreamingFontBank@@UAEPAXI@Z, the vftable slot spelling.
//   Was ?ScalarDeletingDestructor@CStreamingFontBank@@QAEPAXI@Z on a row-local model; now the member VC7.1 emits for the shared
//   header class (engine/CStreamingFontBank.h under the existing opt-in(s) FABLE_RETAIL_CFONTBANK+FABLE_RETAIL_CSTREAMINGFONTBANK+FABLE_RETAIL_CSTREAMINGFONTBANK_GLYPHLOOKUP+FABLE_RETAIL_CENGINEPRIMITIVEMANAGERTEXT_RENDER, defined row-side (R522-1); no header edit).
#define FABLE_RETAIL_CFONTBANK
#define FABLE_RETAIL_CSTREAMINGFONTBANK
#define FABLE_RETAIL_CSTREAMINGFONTBANK_GLYPHLOOKUP
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERTEXT_RENDER
#include "engine/C2DVector.h"
#include "engine/CStreamingFontBank.h"
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCStreamingFontBankDeletingDestructor(const CStreamingFontBank* p)
{
    delete new CStreamingFontBank(*p);   // implicit copy constructor (rulings NF526-1, NF528-2)
}
}
