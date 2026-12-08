#ifndef FABLE_ENGINE_CEMPTYSCRIPT_H
#define FABLE_ENGINE_CEMPTYSCRIPT_H
// NScript::CEmptyScript (NF434, new header; no includer before NF434). The quest-script default shape: CLevelScriptBase<NScript::CEmptyData> with no
// members of its own.
// Layout: Ego_r.pdb CEmptyScript (struct_layouts_egor.tsv, 92 bytes) at retail size = PDB - 0x14 = 0x48 (retail CScriptBase is
// 0x40); the landed Alloc 0x00EEE940 news 0x48.
// Methods (FableWin.pdb LF_CLASS field list; the ctor is user-declared and Ego_r.pdb has no out-of-line copy, so it is inline; the
// destructor is compiler-generated): ctor (CScriptDataBase*, CGameScriptInterfaceBase&), static Alloc, and the public virtual overrides
// below, in the FableWin.pdb ??_7CEmptyScript@NScript@@6B@ slot order (retail vftable 0x012F5954).
// Includers define FABLE_RETAIL_CLEVELSCRIPTBASE as well: the implicit destructor then calls ~CScriptBase 0x00CBD510 directly, as retail.
#ifdef FABLE_RETAIL_NSCRIPT   // the retail NScript model only; no #error branch (VC7.1 under Wine spins on #error)
#include "rebuild_abi.h"
#include "engine/CLevelScriptBase.h"
class CScriptDataBase;
class CGameScriptInterfaceBase;
namespace NScript {
class CEmptyData;
class CEmptyScript : public CLevelScriptBase<CEmptyData> {
public:
    CEmptyScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) : CLevelScriptBase<CEmptyData>(data, game) { }
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game); // 0x00EEE940
    virtual void RegisterMain();                            // slot 1  0x00EEE760
    virtual void Main();                                    // slot 2  0x00EEE800
#ifdef FABLE_RETAIL_CEMPTYSCRIPT_BUM
    // Agent T1B1 (tier 1b): Ego_r.pdb + FableWin.pdb ?Bum@CEmptyScript@NScript@@QAEXXZ. Declaration only.
    void Bum();                                             // 0x00EEE8B0
#endif
};
}
FABLE_STATIC_ASSERT_AT(26, sizeof(NScript::CEmptyScript) == 0x48);

#endif // FABLE_RETAIL_NSCRIPT
#endif // FABLE_ENGINE_CEMPTYSCRIPT_H
