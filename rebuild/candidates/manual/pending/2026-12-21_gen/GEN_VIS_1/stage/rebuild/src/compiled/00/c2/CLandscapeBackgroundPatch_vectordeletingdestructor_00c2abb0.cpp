// CSoundResourceUpdateVisitor::`scalar deleting destructor'(unsigned int) -- calls the implicit destructor 0x00C2ABA0, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCSoundResourceUpdateVisitor@@UAEPAXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2ABB0, 30 bytes, thiscall `ret 4`.
// Identity: slot 1 of vtable 0x012B4170; slot 0 is 0x00C2A460, landed as CSoundResourceUpdateVisitor::Visit. libpk has no PDB or RTTI; the class name is descriptive (landed on the same table).
// Shape: /EHsc -- without it VC7.1 expands the destructor here (31 bytes).
// Naming (GEN5, 2026-12-22, kit GEN_VIS_1): the self was the stand-in ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
#include "libpk/CResourceVisitors.h"   // descriptive libpk model

namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the class's vtable and this row's leaf. File-local; never called.
void* MakeOne(const CSoundResourceUpdateVisitor& other)
{
    return new CSoundResourceUpdateVisitor(other);
}
}
