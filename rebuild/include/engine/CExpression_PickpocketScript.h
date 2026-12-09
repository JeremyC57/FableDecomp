#ifndef FABLE_ENGINE_CEXPRESSION_PICKPOCKETSCRIPT_H
#define FABLE_ENGINE_CEXPRESSION_PICKPOCKETSCRIPT_H
// Retail model (B12A run 14, row 0x00EEAEF0; new header, the chunk-841 draft model in the engine/CExpression_StealScript.h form):
// NScript::CExpression_PickpocketScript, the global "Expression_Pickpocket" script. PDB scope: namespace NScript (Ego_r.pdb
// ?Main@CExpression_PickpocketScript@NScript@@UAEXXZ; Ego_d.pdb proc NScript::CExpression_PickpocketScript::Main).
// Layout: Ego_r.pdb CExpression_PickpocketScript 88 bytes = CScriptBase 0x54 + Game; retail CScriptBase is 0x40, so Game +0x40
// (every Game call of Main 0x00EEAEF0 reads [esi+40h]; the landed ctor 0x00EEAEC0 stores it), sizeof 0x44.
// Retail methods: the script vtable 0x012F56A0 (stored by the landed Alloc 0x00EEB730): slot 0 scalar deleting dtor 0x00EEB760,
// 1 RegisterMain 0x00EEB670 (landed), 2 Main 0x00EEAEF0, 3 Init 0x00EEAEE0.
#ifndef FABLE_RETAIL_NSCRIPT
#error engine/CExpression_PickpocketScript.h is the retail NScript model: define FABLE_RETAIL_NSCRIPT before including it
#else
#include "rebuild_abi.h"
#include "engine/CScriptBase.h"
class CGameScriptInterfaceBase;
class CScriptDataBase;
#ifdef FABLE_RETAIL_CEXPRESSION_PICKPOCKETSCRIPT_NOMASTERBASE
// Add-only opt-in (agent BEH70, 2026-12-08, run scripts; the landing_beh68_uTD AGENT_HEADER_REQUESTS.tsv request): the class as both PDBs declare
// it, on CLevelScriptNoMasterBase (the LF_BCLASS of NScript::CExpression_PickpocketScript in Ego_r.pdb and FableWin.pdb; Game +0x40 is the base's
// member), the constructor in the class as the Alloc 0x00EEB730 inlines it (a row that inlines it needs
// FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE; its out-of-line copy 0x00EEAEC0 is pick-any). Same layout (asserted below). The default
// path is unchanged.
#include "engine/CLevelScriptNoMasterBase.h"
namespace NScript {
class CExpression_PickpocketScript : public CLevelScriptNoMasterBase {
public:
    CExpression_PickpocketScript(CGameScriptInterfaceBase& game) : CLevelScriptNoMasterBase(game) {}   // out-of-line copy 0x00EEAEC0
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase*, CGameScriptInterfaceBase&);   // 0x00EEB730
    virtual void RegisterMain();                                         // 0x00EEB670 (slot 1)
    virtual void Main();                                                 // 0x00EEAEF0 (slot 2)
    virtual void Init();                                                 // 0x00EEAEE0 (slot 3)
};
}
#else
namespace NScript {
class CExpression_PickpocketScript : public CScriptBase {
public:
    CExpression_PickpocketScript(CGameScriptInterfaceBase&);             // 0x00EEAEC0
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase*, CGameScriptInterfaceBase&);   // 0x00EEB730
    virtual void RegisterMain();                                         // 0x00EEB670 (slot 1)
    virtual void Main();                                                 // 0x00EEAEF0 (slot 2)
    virtual void Init();                                                 // 0x00EEAEE0 (slot 3)
    CGameScriptInterfaceBase* Game;                                      // +0x40
};
}
#endif
FABLE_STATIC_ASSERT_AT(28, sizeof(NScript::CExpression_PickpocketScript) == 0x44);

#endif // FABLE_RETAIL_NSCRIPT
#endif // FABLE_ENGINE_CEXPRESSION_PICKPOCKETSCRIPT_H
