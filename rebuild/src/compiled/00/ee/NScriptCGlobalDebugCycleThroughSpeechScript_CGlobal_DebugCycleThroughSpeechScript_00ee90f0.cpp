// NScript::CGlobal_DebugCycleThroughSpeechScript::CGlobal_DebugCycleThroughSpeechScript(CGameScriptInterfaceBase& game) -- CLevelScriptNoMasterBase(game)
//   inlined (CScriptBase(), Game = &game at +0x40), then the script vtable 0x012F54B4
// Leaf: ??0CGlobal_DebugCycleThroughSpeechScript@NScript@@QAE@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EE90F0, 27 bytes, thiscall, `ret 4`; calls CScriptBase::CScriptBase 0x00CB8110; unreferenced (every caller, the
//   Alloc 0x00EE9450, inlines it): an /OPT:NOREF-kept COMDAT, as the base's 0x00CDD2F0.
// Identity: FableWin.pdb ??0CGlobal_DebugCycleThroughSpeechScript@NScript@@QAE@AAVCGameScriptInterfaceBase@@@Z (the Alloc's inlined constructor; Alloc
//   ?Alloc@CGlobal_DebugCycleThroughSpeechScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z, Ego_r + FableWin, bound,
//   witness 0x00CD52D0 RegisterScripts, name "Global_DebugCycleThroughSpeech"). Naming wave 35 respelt it from ??0CVtable_012f54b4@@QAE@PAX@Z.
// Re-port (agent BEH67, run uDC; BEH66 DEBT): was a row-local class on CScriptBase with Game +0x40 and a user-declared virtual destructor, whose vtable
//   COMDAT named CScriptBase's RegisterMain / Init in its slots (vtnortti BAD). Now engine/CGlobal_DebugCycleThroughSpeechScript.h (: CLevelScriptNoMasterBase,
//   FableWin) with its add-only opt-ins FABLE_RETAIL_CGLOBAL_DEBUGCYCLETHROUGHSPEECHSCRIPT_ALLOC (the constructor in the class, as 0x00EE9450 uses it) and
//   FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE (the base constructor inline, retail calls CScriptBase directly); the destructor is implicit (FableWin).
// Shape: the NF542 pick-any emitter, 0x00CDD2F0's form: a placement new under inline_depth(0) keeps the constructor out of line; the user-defined
//   inline constructors are compiled with their own inlining (the base CScriptBase call is direct, as retail). Unlike uHV's implicit destructor
//   (RN67-1) no define-first use is needed: a probe with one gives the same 27 bytes.
// Fidelity: scaffolding, not retail (the emitter helper; the constructor is the graded body).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE
#define FABLE_RETAIL_CGLOBAL_DEBUGCYCLETHROUGHSPEECHSCRIPT_ALLOC
#include "engine/CGlobal_DebugCycleThroughSpeechScript.h"
#include <new>                                         // placement new (the scaffolding use below)

namespace {
#pragma inline_depth(0)
void EmitDebugCycleThroughSpeechScriptConstructor(void* where, CGameScriptInterfaceBase& game)
{
    new (where) NScript::CGlobal_DebugCycleThroughSpeechScript(game);
}
#pragma inline_depth()
}
