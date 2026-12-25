// NCameraModes::CScriptModuleSelfTerminateBase::CScriptModuleSelfTerminateBase(long duration) -- constructor: CScriptModuleBase, WFDuration = duration, EndFrame = current frame + WFDuration
// Leaf: ??0CScriptModuleSelfTerminateBase@NCameraModes@@QAE@J@Z
// Naming (NF450 gen, 2026-11-25): callee-only respell of this row's base / member construct calls to the PDB constructor spelling
//   (T1 tracker; target self rows' Leaf): the row's own bodiless model ctor takes the PDB parameter types, call sites pass *x:
//   0x005ED070 ??0CScriptModuleBase@NCameraModes@@QAE@XZ (was ??0CScriptModuleBase@@QAE@XZ); the model class is wrapped in namespace NCameraModes (PDB scope) with a using-declaration; the ctor is reached by implicit base initialisation (no call-site edit); r449a
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00852490, length 38 bytes.
// Callees: NCameraModes::CScriptModuleBase::CScriptModuleBase() @ 0x005ED070, GFGetCurrentFrame @ 0x0049D870
// (`__fastcall`, no arguments; the manifest's "GFGetPreMainMemoryUsed" label is propagated).
// Vtable: 0x012759CC (NCameraModes::CScriptModuleSelfTerminateBase, rtti-vtables.tsv).
// Shape: WFDuration in the initialiser list (stored before the call), EndFrame assigned in the body from
// the frame plus the member re-read from memory (`add eax,[esi+4Ch]`, the call clobbering the argument).
// Layout: PDB WFDuration +0x4c, EndFrame +0x50 (sizeof 0x54) over the 0x4c-byte CScriptModuleBase;
// the landed IsFinished 0x00851E50 compares the frame with EndFrame. Header: engine/NCameraModes_CScriptModuleBase.h.
// TU: thin row of 0x008530B0, whose object makes this function. No code of its own.
#include "../src/compiled/00/85/NCameraModesCScriptModuleOpenChest_CScriptModuleOpenChest_008530b0.cpp"
