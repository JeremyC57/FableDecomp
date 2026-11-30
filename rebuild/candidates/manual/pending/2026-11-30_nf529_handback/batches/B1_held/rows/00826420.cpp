// CCachedFile::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the
//   destructor, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCCachedFile@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00826420, 30 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x012724D4, whose RTTI type
//   descriptor is .?AVCCachedFile@@ (rtti-vtables-full.tsv).
// Name (NF529, 2026-11-30, NF525 PORT_SCREEN port_onto_header candidate): Ego_r.pdb ??_GCCachedFile@@UAEPAXI@Z; FableWin.pdb ??_ECCachedFile@@UAEPAXI@Z, the vftable slot spelling.
//   Was ?ScalarDeletingDestructor@CCachedFile@@QAEPAXI@Z on a row-local model; now the member VC7.1 emits for the shared
//   header class (engine/CCachedFile.h under the existing opt-in(s) FABLE_RETAIL_SUSPENDABLE_PROCESS+FABLE_RETAIL_CAFILE, defined row-side (R522-1); no header edit).
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CAFILE
#include "engine/CCachedFile.h"
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCCachedFileDeletingDestructor(CCachedFile* p)
{
    p->CCachedFile::~CCachedFile();
}
}
