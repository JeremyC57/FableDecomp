#ifndef FABLE_ENGINE_CV_MAZERESEARCHSCRIPT_H
#define FABLE_ENGINE_CV_MAZERESEARCHSCRIPT_H
// Retail opt-in (agent T1B2, 2026-12-08, row 0x00EA85E0 UnLimboSword): NScript::CV_MazeResearchScript, new header (no includer before).
// Layout: Ego_r.pdb CV_MazeResearchScript (struct_layouts_egor.tsv, 124 bytes) at retail offsets = PDB - 0x14 (retail CLevelScriptBase
// is 0x48), then - 4 for the STLport map cs_flags (PDB 16, retail 12): SwordTaken +0x48, BookRead +0x49, Sword (CScriptThing) +0x4c,
// cs_flags map<CCharString,bool> +0x58, sizeof 0x64 (the Alloc 0x00EA8690 news 0x64). Checked against retail: UnLimboSword 0x00EA85E0
// looks up cs_flags["UNLIMBO"] at `lea edi,[esi+58h]` and passes Sword at `lea edi,[esi+4Ch]`; the landed CEmptyGrave::Init 0x00EA80F0
// clears ParentClass->cs_flags["UNLIMBO"] at +0x58.
// Retail methods: Ego_r.pdb name set ?<Name>@CV_MazeResearchScript@NScript@@ (script vtable 0x012EE444: dtor 0x00EA86C0, RegisterMain
// 0x00EA7760, Main 0x00EA7800, Init 0x00EA7750, OnPersist 0x00EA80A0, all landed); UnLimboSword (Ego_r.pdb + FableWin.pdb).
// Nested entity scripts CEmptyGrave (Alloc 0x00EA7990) and CHistoryBookcase (Alloc 0x00EA7A60), forward-declared only.
// Base: CLevelScriptBase<CQ_SunnyvaleMasterData> (the landed CEmptyGrave::Init row's model).
#ifdef FABLE_RETAIL_NSCRIPT   // the retail NScript model only; no #error branch (VC7.1 under Wine spins on #error)
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CLevelScriptBase.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
class CPersistContext;
namespace NScript {
class CQ_SunnyvaleMasterData;
class CV_MazeResearchScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
#ifdef FABLE_RETAIL_CV_MAZERESEARCHSCRIPT_EMIT_VFTABLE
public:
    // Opt-in (row 0x00EA86C0, the deleting destructor). Fidelity: scaffolding, not retail -- a constructor without a retail counterpart, so that
    // the unit emits the vftable and with it ??_G, and no copy of the real constructor, whose home is its own row.
    struct EmitVftable;
    CV_MazeResearchScript(CScriptDataBase* data, CGameScriptInterfaceBase& game, EmitVftable*) : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game) { }
#endif
#ifdef FABLE_RETAIL_CV_MAZERESEARCHSCRIPT_CTOR
public:
    // Opt-in (row 0x00EA76E0): the constructor, FableWin.pdb ??0CV_MazeResearchScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z.
    CV_MazeResearchScript(CScriptDataBase* data, CGameScriptInterfaceBase& game);   // 0x00EA76E0
#endif
public:
    virtual void RegisterMain();                                         // 0x00EA7760 (slot 1)
    virtual void Main();                                                 // 0x00EA7800 (slot 2)
    virtual void Init();                                                 // 0x00EA7750 (slot 3)
    virtual void OnPersist(CPersistContext&);                            // 0x00EA80A0 (slot 4)
    void UnLimboSword();                                                 // 0x00EA85E0
    bool SwordTaken;                                                     // +0x48
    bool BookRead;                                                       // +0x49
    CScriptThing Sword;                                                  // +0x4c
    std::map<CCharString,bool> cs_flags;                                 // +0x58
    class CEmptyGrave;                                                   // Alloc 0x00EA7990
    class CHistoryBookcase;                                              // Alloc 0x00EA7A60
};
}
FABLE_STATIC_ASSERT_AT(39, sizeof(NScript::CV_MazeResearchScript) == 0x64);
#ifdef FABLE_RETAIL_CV_MAZERESEARCHSCRIPT_CHISTORYBOOKCASE
// Opt-in (C_SCRIPTNAMES_1): the nested entity script CHistoryBookcase, from the PDBs (Ego_r.pdb and FableWin.pdb name sets,
// ?<Name>@CHistoryBookcase@CV_MazeResearchScript@NScript@@; Ego_r.pdb layout, sizeof 0x1c: ParentClass +0x14 (a reference, as in the sibling entities),
// PMasterData +0x18). Main / Init are private virtual (EAE), GetParentScript public (UBE).
#include "engine/CEntityScriptBase.h"
class CScriptDataBase;
namespace NScript {
class CV_MazeResearchScript::CHistoryBookcase : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_MazeResearchScript&, CScriptDataBase*, const CScriptThing&);   // 0x00EA7A60
    virtual CScriptBase* GetParentScript() const;
protected:
    CV_MazeResearchScript& ParentClass;
    CQ_SunnyvaleMasterData* PMasterData;
private:
    virtual void Main();
    virtual void Init();
};
}
FABLE_STATIC_ASSERT_AT(66, sizeof(NScript::CV_MazeResearchScript::CHistoryBookcase) == 0x1c);
#endif // FABLE_RETAIL_CV_MAZERESEARCHSCRIPT_CHISTORYBOOKCASE
#endif // FABLE_RETAIL_NSCRIPT
#endif // FABLE_ENGINE_CV_MAZERESEARCHSCRIPT_H
