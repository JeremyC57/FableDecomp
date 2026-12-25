#ifndef FABLE_ENGINE_NUISYSTEM_CREDEFINERLIST_H
#define FABLE_ENGINE_NUISYSTEM_CREDEFINERLIST_H
#ifdef FABLE_RETAIL_CREDEFINERLIST_OVERRIDES
#ifndef FABLE_RETAIL_CSCROLLABLELIST_OVERRIDES
#define FABLE_RETAIL_CSCROLLABLELIST_OVERRIDES
#endif
#endif
// NUISystem::CRedefinerList (new, chunk 765): RTTI .?AVCRedefinerList@NUISystem@@, single direct base NUISystem::CScrollableList at +0 (ghidra_out/rtti_bases.tsv).
// Vtables 0x0124A994 (+0, slot 0 the ??_G 0x00557360), 0x0124A970 (+4, CObserver) and 0x0124A968 (+0x18, CActionParam) (rtti-vtables.tsv).
// Name set: Ego_r.pdb / FableWin.pdb ??0CRedefinerList@NUISystem@@QAE@J@Z, ??0CRedefinerList@NUISystem@@QAE@ABV01@@Z, ??1CRedefinerList@NUISystem@@UAE@XZ.
// Ego_r.pdb members (448 bytes) IsActivated +428, RefreshAfterFade +429, FadeOutTime +432, HaveUndefinedControls +436,
// PUndefinedWarning +440, PAcceptButton +444 sit 0x30 lower in retail (on the 0x17C-byte retail CScrollableList): sizeof 0x190.
// Overrides are not declared (no row calls them).
#include "engine/NUISystem_CScrollableList.h"
namespace NUISystem {
class CRedefinerList : public CScrollableList {
public:
#ifdef FABLE_RETAIL_REDEFINER_LIST_GENERATE_PASS29
protected:
    bool IsRedefinableControl(const CActionInputControl&) const;
    CKeyRedefiner* FindRedefinerForAlias(EGameAction, std::list<CKeyRedefiner*>&, CKeyRedefiner::EGameActionSubType) const;
    void AddAlias(const std::map<unsigned long,unsigned long>::const_iterator&, std::list<CKeyRedefiner*>&, CKeyRedefiner::EGameActionSubType);
    void GenerateListItems(const std::vector<CActionInputControl>&);
public:
#endif
#ifdef FABLE_RETAIL_REDEFINER_KEY_LIST_PASS33
    virtual void Update(float);
    virtual void OnActivate();
protected:
    void BuildKeyList();
    void ClearList();
    void UpdateUndefinedWarning(float);
public:
#endif
    CRedefinerList(long);
    CRedefinerList(const CRedefinerList&);
    virtual ~CRedefinerList();
#ifdef FABLE_RETAIL_CREDEFINERLIST_OVERRIDES
    // Opt-in (kit C_UITABLES_3): the slots in which the table 0x0124A994 differs from CScrollableList's, as in Fable.exe;
    // Ego_r.pdb / FableWin.pdb spellings. Declarations only, no layout change. It takes FABLE_RETAIL_CSCROLLABLELIST_OVERRIDES along.
#ifndef FABLE_RETAIL_REDEFINER_KEY_LIST_PASS33
    virtual void Update(float);                                     //   1 0x00557080
    virtual void OnActivate();                                      // 140 0x005570F0
#endif
    virtual void Initialise();                                      //  43 0x005566A0
    virtual void OnDeactivate();                                    // 141 0x00556580
#endif
#ifdef FABLE_RETAIL_CREDEFINERLIST_CANACCEPTCHANGES
    // Opt-in (agent DEF25, 2026-12-06, row 0x00555CF0 CScrollableList::ProcessEvent): Ego_r.pdb + FableWin.pdb ?CanAcceptChanges@CRedefinerList@NUISystem@@SI_NXZ
    // (public static __fastcall), out of line at 0x00556540 (landed row; reloc_bindings witness 0x005966F2). Declaration only.
    static bool __fastcall CanAcceptChanges();                      // 0x00556540
#endif
#ifdef FABLE_RETAIL_CREDEFINERLIST_CANCEL
    // NF62 opt-in (2026-11-17, row 0x00587847 CTCInventory::ClosePCInventory): Ego_r.pdb ?Cancel@CRedefinerList@NUISystem@@SIXXZ (public static
    // __fastcall), out of line at 0x00556470 (the landed row). Declaration only.
    static void __fastcall Cancel();                                // 0x00556470
#endif
#ifdef FABLE_RETAIL_CREDEFINERLIST_PREDEFINERLIST
    // Opt-in (agent DEF26, 2026-12-06, rows 0x00556520 / 0x00556540): Ego_r.pdb + FableWin.pdb ?IsRedefinerListActive@CRedefinerList@NUISystem@@SI_NXZ
    // (public static __fastcall, out of line at 0x00556520; reloc_bindings witness 0x00689DF0) and the active list, the protected static
    // ?PRedefinerList@CRedefinerList@NUISystem@@1PAV12@A at 0x013B8AC4 (Ego_d carved name set only: one PDB), which IsRedefinerListActive,
    // CanAcceptChanges and Cancel read (`mov eax,ds:13B8AC4h`). Declarations only; static, no layout change.
    static bool __fastcall IsRedefinerListActive();                 // 0x00556520
protected:
    static CRedefinerList* PRedefinerList;                          // 0x013B8AC4
public:
#endif
#ifdef FABLE_RETAIL_CREDEFINERLIST_SETACCEPTBUTTON
    // Opt-in (chunk 880, row 0x0058AF10): ?SetAcceptButton@CRedefinerList@NUISystem@@QAEXPAVCComponent@2@@Z (Ego_r.pdb, public,
    // non-virtual), out of line in retail at 0x00556570 (`mov eax,[esp+4] ; mov [ecx+18Ch],eax ; ret 4`: PAcceptButton +0x18C).
    void SetAcceptButton(CComponent* button);                       // 0x00556570
#endif
protected:
    bool IsActivated;                                               // +0x17c
    bool RefreshAfterFade;                                          // +0x17d
    float FadeOutTime;                                              // +0x180
    bool HaveUndefinedControls;                                     // +0x184
    CComponent* PUndefinedWarning;                                  // +0x188
    CComponent* PAcceptButton;                                      // +0x18c
};
}
FABLE_STATIC_ASSERT_AT(30, sizeof(NUISystem::CRedefinerList) == 0x190);
#endif
