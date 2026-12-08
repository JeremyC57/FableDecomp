// NScript::CGlobal_DebugCycleThroughSpeechScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- the script-info factory: a new
//   CGlobal_DebugCycleThroughSpeechScript(game) (operator new(0x44) 0x00BFEA1A, null-checked, the constructor inlined), returned as its CScriptBase
// Leaf: ?Alloc@CGlobal_DebugCycleThroughSpeechScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EE9450, 46 bytes, static __fastcall (data in ecx, unused; the interface in edx): operator new,
//   then CScriptBase::CScriptBase 0x00CB8110, Game (+0x40) = &game, vftable 0x012F54B4 (no RTTI; bound ??_7CGlobal_DebugCycleThroughSpeechScript@NScript@@6B@).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CGlobal_DebugCycleThroughSpeechScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
//   (bound, witness 0x00CD52D0 RegisterScripts, name "Global_DebugCycleThroughSpeech"). Out-of-line ctor copy 0x00EE90F0 (landed).
// Model: engine/CGlobal_DebugCycleThroughSpeechScript.h (: CLevelScriptNoMasterBase, FableWin) with the add-only opt-ins
//   FABLE_RETAIL_CGLOBAL_DEBUGCYCLETHROUGHSPEECHSCRIPT_ALLOC (ctor in the class + Alloc) and FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE
//   (drafted by agent BEH57; landed by agent BEH66 after R57-2 re-landed the base ctor 0x00CDD2F0 as the pick-any COMDAT of that inline).
// Link (Option S, R57-1): the in-class ctor's pick-any copy meets the landed strong ctor row 0x00EE90F0 of the same retail compiland
//   (FableWin register_scripts.obj); the base ctor's copy is pick-any on both sides after R57-2.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE
#define FABLE_RETAIL_CGLOBAL_DEBUGCYCLETHROUGHSPEECHSCRIPT_ALLOC
#include "engine/CGlobal_DebugCycleThroughSpeechScript.h"
CScriptBase* FABLE_FASTCALL NScript::CGlobal_DebugCycleThroughSpeechScript::Alloc(CScriptDataBase*, CGameScriptInterfaceBase& game)
{
    return new CGlobal_DebugCycleThroughSpeechScript(game);
}