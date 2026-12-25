#ifndef FABLE_ENGINE_NUISYSTEM_CSCROLLBAROUTSIDE_H
#define FABLE_ENGINE_NUISYSTEM_CSCROLLBAROUTSIDE_H
#ifdef FABLE_RETAIL_CSCROLLBAROUTSIDE_OVERRIDES   // kit C_UITABLES_2: every slot in which the table 0x0124B54C differs from CClickable's
#ifndef FABLE_RETAIL_CSCROLLBAROUTSIDE_SCROLLBAR_PASS26
#define FABLE_RETAIL_CSCROLLBAROUTSIDE_SCROLLBAR_PASS26
#endif
#ifndef FABLE_RETAIL_CSCROLLBAROUTSIDE_ONLEFTCLICKED
#define FABLE_RETAIL_CSCROLLBAROUTSIDE_ONLEFTCLICKED
#endif
#ifndef FABLE_RETAIL_CSCROLLBAROUTSIDE_FORWARDS
#define FABLE_RETAIL_CSCROLLBAROUTSIDE_FORWARDS
#endif
#endif
// NUISystem::CScrollBarOutside (new, chunk 765): RTTI .?AVCScrollBarOutside@NUISystem@@, single direct base NUISystem::CClickable at +0 (ghidra_out/rtti_bases.tsv).
// Vtables 0x0124B54C (+0, slot 0 the ??_G 0x005595C0), 0x0124B528 (+4, CObserver) and 0x0124B520 (+0x18, CActionParam) (rtti-vtables.tsv).
// Name set: Ego_r.pdb / FableWin.pdb ??0CScrollBarOutside@NUISystem@@QAE@J@Z, ??0CScrollBarOutside@NUISystem@@QAE@ABV01@@Z, ??1CScrollBarOutside@NUISystem@@UAE@XZ.
// Ego_r.pdb members (464 bytes) PScrollBar +452, PActionsOnLeftClickedAbove +456, PActionsOnLeftClickedUnder +460 sit 0x30 lower
// in retail (on the 0x194-byte retail CClickable): the constructor 0x00559360 clears +0x194..+0x19C; sizeof 0x1A0.
// Overrides are not declared (no row calls them).
#include "engine/NUISystem_CClickable.h"
namespace NUISystem {
class CScrollBarOutside : public CClickable {
public:
    CScrollBarOutside(long);
    CScrollBarOutside(const CScrollBarOutside&);
    virtual ~CScrollBarOutside();
    void GetDataFromDef();                                          // 0x00559230
#ifdef FABLE_RETAIL_CSCROLLBAROUTSIDE_SCROLLBAR_PASS26
    // Primary slots 150 through 152 in retail 0x0124B54C. Both donor PDBs agree on the signatures.
    virtual void AddActionOnLeftClickedAbove(CCountedPointer<CAction>&); // 0x00559400
    virtual void AddActionOnLeftClickedUnder(CCountedPointer<CAction>&); // 0x00559490
    virtual void SetScrollBar(CComponent*);                            // 0x005590B0
#endif
#ifdef FABLE_RETAIL_CSCROLLBAROUTSIDE_ONLEFTCLICKED
    // Retail opt-in (wf2, row 0x005590C0): Ego_r.pdb / FableWin.pdb ?OnLeftClicked@CScrollBarOutside@NUISystem@@UAEXXZ, the override in
    // slot 146 of the primary vtable 0x0124B54C (rtti-vtables.tsv). Declaration only: no layout or vtable change.
    virtual void OnLeftClicked();                                   // 0x005590C0
#endif
protected:
    CComponent* PScrollBar;                                         // +0x194
    std::list<CCountedPointer<CAction> >* PActionsOnLeftClickedAbove; // +0x198
    std::list<CCountedPointer<CAction> >* PActionsOnLeftClickedUnder; // +0x19c
#ifdef FABLE_RETAIL_CSCROLLBAROUTSIDE_FORWARDS
    // Opt-in (PLAN6 producer P3, kit P3_NUIFWD; F1-H1, override of an existing NUISystem::CClickable slot, declaration only, no new slot, no layout change):
    // Ego_r.pdb + FableWin.pdb ?Initialise@CScrollBarOutside@NUISystem@@UAEXXZ: vtable slot 43 = 0x005590A0, a jmp to the base body.
public:
    virtual void Initialise();                                          // 43 0x005590A0
#endif
};
}
FABLE_STATIC_ASSERT_AT(28, sizeof(NUISystem::CScrollBarOutside) == 0x1a0);
#endif
