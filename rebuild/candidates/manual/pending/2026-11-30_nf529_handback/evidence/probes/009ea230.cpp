// CGenericVar::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the inline
//   ~CGenericVar (the vtable store, ValString's ~CCharString 0x0099EAE0), then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCGenericVar@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009EA230, 39 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x0129C3E4, whose RTTI type
//   descriptor is .?AVCGenericVar@@ (rtti-vtables-full.tsv; slots 1-5 the Init overloads 0x009EA210 .. 0x009EA190).
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#include "engine/CGenericVar.h"
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace); never called.
void EmitCGenericVarDeletingDestructor()
{
    delete new CGenericVar;
}
}
