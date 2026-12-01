// CConsoleInputBase::`scalar deleting destructor'(unsigned int flags) -- compiler-generated: the inline destructor (own vtable, then the Name string), then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCConsoleInputBase@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00413480, 39 bytes (+ int3 padding), thiscall, `ret 4`:
//   `push esi ; mov esi,ecx ; lea ecx,[esi+4] ; mov [esi],offset vtable 0x0122E5B0 ; call ~CCharString 0x0099EAE0 ; test byte ptr [esp+8],1 ;
//   je skip ; push esi ; call operator delete 0x00BFE9BC ; add esp,4 ; skip: mov eax,esi ; pop esi ; ret 4`.
// Identity: slot 0 of vtable 0x0122E5B0 (RTTI .?AVCConsoleInputBase@@; slots 1-4 _purecall); Ego_r.pdb ??_GCConsoleInputBase@@UAEPAXI@Z (one PDB
//   set; FableWin.pdb has the ??_E twin; ??1CConsoleInputBase@@UAE@XZ is in Ego_r.pdb and FableWin.pdb; retail expands the destructor here, as in
//   0x00413780). The vtable is ??_7CConsoleInputBase@@6B@ (Ego_d name set; also bound by the constructor 0x00414F30).
// wfb1 / wfh4 (2026-12-01): was a free __fastcall stand-in on a row-local model that typed the vtable address as a number (purity grade baked_address).
//   Now the class of engine/CConsoleCommandBase.h (FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29: the PDB virtuals, Name +0x04) with its inline
//   empty destructor (FABLE_RETAIL_CCONSOLEINPUTBASE_INLINE_DTOR: retail has no out-of-line copy).
// Shape: the class is abstract, so nothing can construct it here; the vtable (and with it this ??_G, both pick-any COMDATs) is emitted
//   because a TU-internal scaffolding function runs the inline destructor, which stores the vtable.
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#define FABLE_RETAIL_CCONSOLEINPUTBASE_INLINE_DTOR
#include "engine/CGenericVar.h"
#include "engine/CConsoleCommandBase.h"

namespace {
// Fidelity: scaffolding, not retail: the smallest use of the inline destructor, so this TU emits CConsoleInputBase's vtable and with it the
// scalar deleting destructor (both pick-any COMDATs). Internal to this TU.
void ReferenceConsoleInputBaseVtable(CConsoleInputBase* input)
{
    input->CConsoleInputBase::~CConsoleInputBase();
}
}
