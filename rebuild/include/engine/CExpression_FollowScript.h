#ifndef FABLE_ENGINE_CEXPRESSION_FOLLOWSCRIPT_H
#define FABLE_ENGINE_CEXPRESSION_FOLLOWSCRIPT_H
// NEW header (agent DEF63, 2026-12-09, run follow; PRIORITY beh71 nb1, in the engine/CGlobal_ToggleTimeDisplayScript.h form): NScript::CExpression_FollowScript,
// the global "Expression_Follow" script (CScriptInfoManager::RegisterScripts 0x00CD52D0 registers its Alloc 0x00EEA3E0 under that name).
// PDB scope and base: namespace NScript, class key V, base CLevelScriptNoMasterBase in both Ego_r.pdb and FableWin.pdb (the first LF_BCLASS of the
// class's field list); Ego_r sizeof 88 = the base's (no members of its own): retail CScriptBase is 0x40 (Ego_r 0x54), so Game +0x40 (the base's
// member) and sizeof 0x44. Ego_r field list: the constructor, Alloc, RegisterMain, Init, Main, FollowThread, the compiler-generated destructor.
// Retail methods: the script vtable 0x012F55B8 (stored by the Alloc 0x00EEA3E0 and the constructor copy 0x00EE9F50, no RTTI): slot 0 the
// scalar deleting destructor 0x00EEA410 (the destructor is implicit), 1 RegisterMain 0x00EE9F80, 2 Main 0x00EEA020, 3 Init 0x00EE9F70,
// 4 OnPersist = CScriptBase's 0x00CBD4E0.
// The constructor is in the class, as the Alloc inlines it; a row that inlines it needs FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE (the
// base constructor in its class, R57-2). Its out-of-line copy 0x00EE9F50 is pick-any.
#ifndef FABLE_RETAIL_NSCRIPT
#error engine/CExpression_FollowScript.h is the retail NScript model: define FABLE_RETAIL_NSCRIPT before including it
#else
#include "rebuild_abi.h"
#include "engine/CLevelScriptNoMasterBase.h"
class CGameScriptInterfaceBase;
class CScriptDataBase;
namespace NScript {
class CExpression_FollowScript : public CLevelScriptNoMasterBase {
public:
    CExpression_FollowScript(CGameScriptInterfaceBase& game) : CLevelScriptNoMasterBase(game) {}   // out-of-line copy 0x00EE9F50
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase*, CGameScriptInterfaceBase&);   // 0x00EEA3E0
    virtual void RegisterMain();                                         // 0x00EE9F80 (slot 1)
    virtual void Main();                                                 // 0x00EEA020 (slot 2)
    virtual void Init();                                                 // 0x00EE9F70 (slot 3)
    void FollowThread();                                                  // 0x00EEA240
};
}
FABLE_STATIC_ASSERT(sizeof(NScript::CExpression_FollowScript) == 0x44);

#endif // FABLE_RETAIL_NSCRIPT
#endif // FABLE_ENGINE_CEXPRESSION_FOLLOWSCRIPT_H
