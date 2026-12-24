// CSystemFont::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the implicit
//   ~CSystemFont, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCSystemFont@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0A920, 30 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x0129C998, whose RTTI type
//   descriptor is .?AVCSystemFont@@ (rtti-vtables-full.tsv; its only slot).
// Name (NF528, 2026-11-30, HP30 header_lane screen "yes"): FableWin.pdb ??_GCSystemFont@@UAEPAXI@Z; Ego_d carved names ??_ECSystemFont@@UAEPAXI@Z, the vftable slot spelling.
//   Was ?CSystemFont_scalar_deleting_destructor@@YIPAXPAUCSystemFont@@HI@Z on a row-local model; now the member VC7.1 emits for the shared
//   header class (engine/CSystemFont.h; no header declaration needed: the destructor is implicit and virtual through the base).
#include "engine/CSystemFont.h"
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCSystemFontDeletingDestructor(const CSystemFont* p)
{
    delete new CSystemFont(*p);   // implicit copy constructor (ruling NF526-1)
}
}
