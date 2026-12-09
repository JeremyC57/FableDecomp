#ifndef FABLE_ENGINE_CGLOBAL_TOGGLETIMEDISPLAYSCRIPT_H
#define FABLE_ENGINE_CGLOBAL_TOGGLETIMEDISPLAYSCRIPT_H
// NEW header (agent BEH70, 2026-12-08, run scripts; the landing_beh68_uTD AGENT_HEADER_REQUESTS.tsv request, in the
// engine/CGlobal_DebugCycleThroughSpeechScript.h / engine/CExpression_FishScript.h form): NScript::CGlobal_ToggleTimeDisplayScript, the global
// "Global_ToggleTimeDisplay" script (CScriptInfoManager::RegisterScripts 0x00CD52D0 stores its Alloc 0x00EED060).
// PDB scope and base: namespace NScript, class key V, base CLevelScriptNoMasterBase in both Ego_r.pdb and FableWin.pdb (LF_BCLASS of the class's
// field list); ??0CGlobal_ToggleTimeDisplayScript@NScript@@QAE@AAVCGameScriptInterfaceBase@@@Z, ?Alloc@CGlobal_ToggleTimeDisplayScript@NScript@@
// SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z, ?RegisterMain / ?Main / ?Init / ?OnPersist@CGlobal_ToggleTimeDisplayScript@...
// Layout: Ego_r.pdb CGlobal_ToggleTimeDisplayScript 92 bytes, TimeDisplayActive +88; retail CScriptBase is 0x40 (Ego_r 0x54), so Game +0x40 (the
// base's member) and TimeDisplayActive +0x44 (the landed Init 0x00EECF10 / OnPersist 0x00EED030 write it), sizeof 0x48.
// Retail methods: the script vtable 0x012F57A0 (stored by the Alloc 0x00EED060 and the ctor copy 0x00EECEF0): slot 0 the scalar deleting
// destructor 0x00EED090 (the destructor is implicit), 1 RegisterMain 0x00EECF70, 2 Main 0x00EECF20, 3 Init 0x00EECF10, 4 OnPersist 0x00EED030.
// The constructor is in the class, as the Alloc inlines it; a row that inlines it needs FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE (the
// base constructor in its class, R57-2). Its out-of-line copy 0x00EECEF0 is pick-any.
#ifndef FABLE_RETAIL_NSCRIPT
#error engine/CGlobal_ToggleTimeDisplayScript.h is the retail NScript model: define FABLE_RETAIL_NSCRIPT before including it
#else
#include "rebuild_abi.h"
#include "engine/CLevelScriptNoMasterBase.h"
class CGameScriptInterfaceBase;
class CPersistContext;
class CScriptDataBase;
namespace NScript {
class CGlobal_ToggleTimeDisplayScript : public CLevelScriptNoMasterBase {
public:
    CGlobal_ToggleTimeDisplayScript(CGameScriptInterfaceBase& game) : CLevelScriptNoMasterBase(game) {}   // out-of-line copy 0x00EECEF0
    virtual void RegisterMain();                                         // 0x00EECF70 (slot 1)
    virtual void Main();                                                 // 0x00EECF20 (slot 2)
    virtual void Init();                                                 // 0x00EECF10 (slot 3)
    virtual void OnPersist(CPersistContext&);                            // 0x00EED030 (slot 4)
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase*, CGameScriptInterfaceBase&);   // 0x00EED060
    bool TimeDisplayActive;                                              // +0x44
};
}
FABLE_STATIC_ASSERT(sizeof(NScript::CGlobal_ToggleTimeDisplayScript) == 0x48);

#endif // FABLE_RETAIL_NSCRIPT
#endif // FABLE_ENGINE_CGLOBAL_TOGGLETIMEDISPLAYSCRIPT_H
