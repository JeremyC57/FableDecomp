// NScript::CGlobal_DebugCycleThroughSpeechScript::`scalar deleting destructor'(unsigned int flags) -- the implicit destructor (~CScriptBase out of line),
//   then free this when bit 0 of flags is set; returns this
// Leaf: ??_GCGlobal_DebugCycleThroughSpeechScript@NScript@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EE9480, 30 bytes, thiscall, `ret 4`; calls CScriptBase::~CScriptBase 0x00CBD510, operator delete 0x00BFE9BC.
// Identity: slot 0 of the script vtable 0x012F54B4 (no RTTI; ??_7CGlobal_DebugCycleThroughSpeechScript@NScript@@6B@), the vtable 0x00EE90F0 / 0x00EE9450 store;
//   FableWin.pdb ??_GCGlobal_DebugCycleThroughSpeechScript@NScript@@UAEPAXI@Z and ??1 (implicit). Naming wave 35 respelt it from CVtable_012f54b4.
// Re-port (agent BEH67, run uDC; BEH66 DEBT): was a copy of 0x00EE90F0's row-local class (its vtable COMDAT named CScriptBase's slots). Now a thin row:
//   VC7.1 emits ??_G as a pick-any COMDAT beside the vtable in a TU whose code stores the vptr, here the out-of-line constructor 0x00EE90F0, included below
//   with no code of its own (Option S: one retail compiland, FableWin register_scripts.obj; the 0x007441A0 / 0x0073FCB0 form).
#include "../src/compiled/00/ee/NScriptCGlobalDebugCycleThroughSpeechScript_CGlobal_DebugCycleThroughSpeechScript_00ee90f0.cpp"
