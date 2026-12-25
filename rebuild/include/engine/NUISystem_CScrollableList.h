#ifndef FABLE_ENGINE_NUISYSTEM_CSCROLLABLELIST_H
#define FABLE_ENGINE_NUISYSTEM_CSCROLLABLELIST_H
#ifdef FABLE_RETAIL_CSCROLLABLELIST_OVERRIDES
#ifndef FABLE_RETAIL_CSCROLLABLELIST_PROCESSEVENT
#define FABLE_RETAIL_CSCROLLABLELIST_PROCESSEVENT
#endif
#endif
// NUISystem::CScrollableList (new, chunk 765): RTTI .?AVCScrollableList@NUISystem@@, single direct base NUISystem::CChangingStateComponent at +0 (ghidra_out/rtti_bases.tsv).
// Vtables 0x0124A72C (+0, slot 0 the ??_G 0x005562F0), 0x0124A708 (+4, CObserver) and 0x0124A700 (+0x18, CActionParam) (rtti-vtables.tsv).
// Name set: Ego_r.pdb / FableWin.pdb ??0CScrollableList@NUISystem@@QAE@J@Z, ??0CScrollableList@NUISystem@@QAE@ABV01@@Z, ??1CScrollableList@NUISystem@@UAE@XZ.
// Ego_r.pdb members (struct_layouts_egor.tsv, 428 bytes) TopOfList +396, VisibleListItems +400, PositionOffset +404, ScrollTimer
// +412, PUpArrow +416, PDownArrow +420, UpArrowActive +424, DownArrowActive +425 sit 0x30 lower in retail: the constructor
// 0x00555180 clears +0x16C / +0x170 / +0x174 and the bytes +0x178 / +0x179 (sizeof 0x17C, CRedefinerList's first member +0x17C).
// Overrides are not declared (no row calls them).
#include "engine/NUISystem_CChangingStateComponent.h"
namespace NUISystem {
class CScrollableList : public CChangingStateComponent {
public:
#ifdef FABLE_RETAIL_REDEFINER_KEY_LIST_PASS33
    virtual void Update(float);
    virtual void OnActivate();
#endif
    CScrollableList(long);
    CScrollableList(const CScrollableList&);
    virtual ~CScrollableList();
#ifdef FABLE_RETAIL_CSCROLLABLELIST_OVERRIDES
    // Opt-in (kit C_UITABLES_2): the slots in which the tables 0x0124A72C and 0x0124A708 differ from the base class's, as in Fable.exe;
    // Ego_r.pdb / FableWin.pdb spellings. Declarations only, no layout change. It takes the older switches for the other slots along (top of the file).
    virtual void Update(float);                                         //   1 0x00555220
    virtual void Initialise();                                          //  43 0x00555EB0
    virtual void OnActivate();                                          // 140 0x00556200
    virtual void OnDeactivate();                                        // 141 0x005562A0
#endif
protected:
    unsigned long TopOfList;                                        // +0x15c
    unsigned long VisibleListItems;                                 // +0x160
    C2DVector PositionOffset;                                       // +0x164
    float ScrollTimer;                                              // +0x16c
    CComponent* PUpArrow;                                           // +0x170
    CComponent* PDownArrow;                                         // +0x174
    bool UpArrowActive;                                             // +0x178
    bool DownArrowActive;                                           // +0x179
#ifdef FABLE_RETAIL_CSCROLLABLELIST_VISIBLELIST
    // Retail opt-in (Q17, row 0x00555A90 UpdateVisibleList): Ego_r.pdb protected members
    // ?HideComponent@CScrollableList@NUISystem@@IAEXPAVCComponent@2@MMVC2DVector@@E@Z (retail 0x00555440, landed),
    // ?UnhideComponent@CScrollableList@NUISystem@@IAEXPAVCComponent@2@MMVC2DVector@@@Z (retail 0x005556F0, landed) and
    // ?UpdateVisibleList@CScrollableList@NUISystem@@IAEXMM@Z (retail 0x00555A90). Declarations only; no layout change.
protected:
    void HideComponent(CComponent* component, float position_time, float fade_time, C2DVector position, unsigned char alpha);
    void UnhideComponent(CComponent* component, float position_time, float fade_time, C2DVector position);
    void UpdateVisibleList(float move_time, float fade_time);
#endif
#ifdef FABLE_RETAIL_CSCROLLABLELIST_PROCESSEVENT
    // Opt-in (agent DEF25, 2026-12-06, row 0x00555CF0): the CObserver::ProcessEvent override ?ProcessEvent@CScrollableList@NUISystem@@UAEXW4EEvent@2@@Z
    // (Ego_r.pdb + FableWin.pdb, public virtual), retail 0x00555CF0 in the CObserver vtable 0x0124A708 slot 1 (rtti-vtables.tsv). Declaration only;
    // an override of an existing slot: no layout or vtable change.
public:
    virtual void ProcessEvent(EEvent);
#endif
};
}
FABLE_STATIC_ASSERT_AT(38, sizeof(NUISystem::CScrollableList) == 0x17c);
#endif
