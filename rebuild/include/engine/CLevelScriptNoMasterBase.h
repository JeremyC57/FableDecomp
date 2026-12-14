#ifndef FABLE_ENGINE_CLEVELSCRIPTNOMASTERBASE_H
#define FABLE_ENGINE_CLEVELSCRIPTNOMASTERBASE_H
// NEW header (agentFAM08). CLevelScriptNoMasterBase : CScriptBase -- the base of the scripts that keep no master data (the
// CGlobal_* / CExpression_* scripts): FableWin.pdb ??0CLevelScriptNoMasterBase@@QAE@AAVCGameScriptInterfaceBase@@@Z,
// ??1CLevelScriptNoMasterBase@@UAE@XZ (implicit). Ego_r.pdb record: sizeof 0x58 = CScriptBase 0x54 + CGameScriptInterfaceBase* Game
// +0x54; retail CScriptBase is 0x40, so Game +0x40 and sizeof 0x44 (the derived CGlobal_ToggleTimeDisplayScript::Alloc 0x00EED060
// stores its Game argument at +0x40 after CScriptBase(), its own TimeDisplayActive following).
// Retail constructor 0x00CDD2F0 stores vtable 0x012C2F50 (no RTTI): slot 0 the deleting destructor 0x00CDD310 (calls ~CScriptBase:
// the destructor is implicit), slots 1..4 CScriptBase's RegisterMain / Main / Init / OnPersist (0x00CBD4B0 .. 0x00CBD4E0).
// Needs FABLE_RETAIL_NSCRIPT (engine/CScriptBase.h).
#include "engine/CScriptBase.h"
class CGameScriptInterfaceBase;
class CLevelScriptNoMasterBase : public CScriptBase {
public:
#ifdef FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE
    // Add-only opt-in (agents BEH57 / BEH66, 2026-12-07 / 08, R57-2; the CGlobal_ / CExpression_ script Allocs 0x00EE90A0 ..): the
    // constructor in the class, as retail inlines it in each derived Alloc (CScriptBase::CScriptBase 0x00CB8110, Game +0x40, then the
    // derived vtable; no call to the out-of-line copy). Its unreferenced out-of-line copy 0x00CDD2F0 is a pick-any COMDAT: that row emits
    // it from this definition. Same signature ??0CLevelScriptNoMasterBase@@QAE@AAVCGameScriptInterfaceBase@@@Z (FableWin).
#ifdef FABLE_RETAIL_LEVEL_NOMASTER_ORIGINAL_REFERENCE_PASS29
    CLevelScriptNoMasterBase(CGameScriptInterfaceBase& game) : Game(game) {}
#else
    CLevelScriptNoMasterBase(CGameScriptInterfaceBase& game) : Game(&game) {}
#endif
#else
    CLevelScriptNoMasterBase(CGameScriptInterfaceBase& game);
#endif
#ifdef FABLE_RETAIL_LEVEL_NOMASTER_ORIGINAL_REFERENCE_PASS29
    CGameScriptInterfaceBase& Game;
#else
    CGameScriptInterfaceBase* Game;
#endif                                      // +0x40
};
FABLE_STATIC_ASSERT_AT(18, sizeof(CLevelScriptNoMasterBase) == 0x44);
#endif
