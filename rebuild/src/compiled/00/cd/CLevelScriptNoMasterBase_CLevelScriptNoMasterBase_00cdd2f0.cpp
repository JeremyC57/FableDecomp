// CLevelScriptNoMasterBase::CLevelScriptNoMasterBase(CGameScriptInterfaceBase& game) -- CScriptBase(), Game = &game (+0x40), then
// this class's vtable 0x012C2F50
// Leaf: ??0CLevelScriptNoMasterBase@@QAE@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CDD2F0, length 27 bytes, `ret 4`; unreferenced (an /OPT:NOREF-kept COMDAT: every
//   derived script inlines it, e.g. CGlobal_ToggleTimeDisplayScript::Alloc 0x00EED060 / CGlobal_DebugCycleThroughSpeechScript::Alloc
//   0x00EE9450 `call CScriptBase ; mov [esi+40h],edi`).
// Identity: FableWin.pdb ??0CLevelScriptNoMasterBase@@QAE@AAVCGameScriptInterfaceBase@@@Z is the one CScriptBase-derived
//   constructor taking only the game interface whose class adds nothing but Game (Ego_r.pdb record: CGameScriptInterfaceBase* Game
//   right after CScriptBase); its vtable 0x012C2F50 keeps CScriptBase's empty RegisterMain / Main / Init / OnPersist (it is not
//   abstract), and its deleting destructor 0x00CDD310 calls ~CScriptBase directly (implicit destructor, FableWin ??1 UAE).
// R57-2 (agent BEH66, 2026-12-08): re-landed in retail's form, the header's inline constructor
//   (FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE, engine/CLevelScriptNoMasterBase.h) emitted here as a pick-any COMDAT. Evidence:
//   FableWin.pdb register_scripts.obj S_FRAMEPROC marks it `marked inline` (register_scripts.cpp's own functions are not), and emits it
//   right after its first user (CGlobal_WatchForHeroDeathScript's inline ctor, fablewin_obj_functions.tsv 5968 / 5969); retail has no
//   caller of this copy (the script Allocs 0x00EE90A0 .. 0x00EED060 expand it). HEAD's strong definition made every derived Alloc that
//   expands the inline body fail a VC7.1 link with this row (LNK2005).
// Callee: CScriptBase::CScriptBase() 0x00CB8110.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE
#include "engine/CLevelScriptNoMasterBase.h"
#include <new>                                         // placement new (the scaffolding use below)

namespace {
// Fidelity: scaffolding, not retail (the NF535-1 / NF542 form, as 0x00873A10): this internal, never-called use makes VC7.1 emit the
//   header's inline constructor as a pick-any COMDAT, the copy retail kept at 0x00CDD2F0.
#pragma inline_depth(0)
void EmitLevelScriptNoMasterBaseConstructor(void* where, CGameScriptInterfaceBase& game)
{
    new (where) CLevelScriptNoMasterBase(game);
}
#pragma inline_depth()
}
