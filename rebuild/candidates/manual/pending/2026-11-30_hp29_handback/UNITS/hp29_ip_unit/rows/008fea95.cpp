// CIntelligentPointer<CVillageTaskSecuritySweep>::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: the implicit
//   ~CIntelligentPointer<CVillageTaskSecuritySweep> expanded (a direct call to the out-of-line ~CBaseIntelligentPointer, no vptr store), then operator delete
//   when bit 0 of the flags is set; returns this
// Leaf: ??_G?$CIntelligentPointer@VCVillageTaskSecuritySweep@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FEA95, 28 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x0128B098, whose RTTI type
//   descriptor is .?AV?$CIntelligentPointer@VCVillageTaskSecuritySweep@@@@ (rtti-vtables-full.tsv; its only slot).
// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10 (Ego_r.pdb / FableWin.pdb ??1CBaseIntelligentPointer@@UAE@XZ),
//   operator delete 0x00BFE9BC.
// Name (HP29, 2026-11-30, SLOT_PDB_CLASSES header_lane): FableWin.pdb ??_G?$CIntelligentPointer@VCVillageTaskSecuritySweep@@@@UAEPAXI@Z (one PDB set: used as proven); Ego_d carved names
//   ??_E?$CIntelligentPointer@VCVillageTaskSecuritySweep@@@@UAEPAXI@Z, the vftable slot spelling (witness 0x008FFA86). Was the free __fastcall stand-in ?CIntelligentPointer_ScalarDeletingDestructor@@YIPAXPAXHI@Z
//   on the shared header; now the member VC7.1 emits for the shared header class (no header declaration needed: the
//   template's destructor is implicit and virtual through CBaseIntelligentPointer), the 0x004A9710 / 0x0065E3A3 form.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#pragma optimize("s", on)   // size-optimised TU (the delete argument is cleaned with `pop ecx`), as the landed row had it
class CVillageTaskSecuritySweep;
namespace {
// Fidelity: scaffolding, not retail: constructing one makes VC7.1 emit this instantiation's vftable and its scalar deleting destructor (the
// row's leaf). Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitIntelligentPointerDeletingDestructor()
{
    delete new CIntelligentPointer<CVillageTaskSecuritySweep>;
}
}
