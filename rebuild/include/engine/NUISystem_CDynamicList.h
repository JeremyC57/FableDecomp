#ifndef FABLE_ENGINE_NUISYSTEM_CDYNAMICLIST_H
#define FABLE_ENGINE_NUISYSTEM_CDYNAMICLIST_H
#ifdef FABLE_RETAIL_CDYNAMICLIST_OVERRIDES
#ifndef FABLE_RETAIL_CDYNAMICLIST_FORWARDS
#define FABLE_RETAIL_CDYNAMICLIST_FORWARDS
#endif
#endif
// NUISystem::CDynamicList (new, chunk 765): RTTI .?AVCDynamicList@NUISystem@@, single direct base NUISystem::CChangingStateComponent at +0 (ghidra_out/rtti_bases.tsv).
// Vtables 0x01246E44 (+0, slot 0 the ??_G 0x00541870), 0x01246E20 (+4, CObserver) and 0x01246E18 (+0x18, CActionParam) (rtti-vtables.tsv).
// Name set: Ego_r.pdb / FableWin.pdb ??0CDynamicList@NUISystem@@QAE@J@Z, ??0CDynamicList@NUISystem@@QAE@ABV01@@Z, ??1CDynamicList@NUISystem@@UAE@XZ.
// The destructor 0x00541350 stores the three vptrs, frees the 12-byte STLport vector at +0x174 and calls
// ~CChangingStateComponent 0x0052CCF0; its user body is empty.
// Data members are not modelled (no row needs them), hence no sizeof assertion. The overrides come with an opt-in below.
#include "engine/NUISystem_CChangingStateComponent.h"
#ifdef FABLE_RETAIL_CDYNAMICLIST_MEMBERS
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#endif
namespace NUISystem {
class CDynamicList : public CChangingStateComponent {
public:
    CDynamicList(long);
    CDynamicList(const CDynamicList&);
    virtual ~CDynamicList();
#ifdef FABLE_RETAIL_CDYNAMICLIST_OVERRIDES
    // Opt-in (kit C_UITABLES_2): the slots in which the tables 0x01246E44 and 0x01246E20 differ from the base class's, as in Fable.exe;
    // Ego_r.pdb / FableWin.pdb spellings. Declarations only, no layout change. It takes the older switches for the other slots along (top of the file).
    virtual void Update(float);                                         //   1 0x00541020
    virtual void Initialise();                                          //  43 0x00540DF0
    virtual void RemoveChild(unsigned long);                            //  64 0x00541120
    virtual void ProcessEvent(EEvent);                                  //   1 0x00540E10 (CObserver's table)
    virtual void ResetPositions();                                      // 142 0x005416B0
    virtual unsigned long GetSelectedIndex();                           // 143 0x00540E30
    virtual void SetSelectionIndex(unsigned long);                      // 144 0x00540F50
    virtual void ScrollSelectionUp();                                   // 145 0x00540E50
    virtual void ScrollSelectionDown();                                 // 146 0x00540EC0
    virtual void InsertChild(unsigned long, CCountedPointer<CComponent>&);// 147 0x005414A0
    virtual void DeleteChild(unsigned long);                            // 148 0x00541230
    virtual std::vector<CComponent*>& GetScrollingChildren();           // 149 0x00540E40
#endif
protected:
    void GetDataFromDef();                                          // ?GetDataFromDef@CDynamicList@NUISystem@@IAEXXZ
#ifdef FABLE_RETAIL_CDYNAMICLIST_VSLOTS
// agentFAM04 (2026-11-11): retail virtuals of vtable 0x01246E44 that the declarations above lack (Ego_r / FableWin
// ?GetSelectedIndex@CDynamicList@NUISystem@@UAEKXZ slot 143, ?GetScrollingChildren@CDynamicList@NUISystem@@UAEAAV?$vector@PAVCComponent@NUISystem@@...@XZ
// slot 149; slots from the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots, agentFAM03). Declarations only.
public:
    virtual unsigned long GetSelectedIndex();                       // slot 143, 0x00540E30
    virtual std::vector<CComponent*>& GetScrollingChildren();       // slot 149, 0x00540E40
#endif // FABLE_RETAIL_CDYNAMICLIST_VSLOTS
#ifdef FABLE_RETAIL_CDYNAMICLIST_MEMBERS
    // Retail opt-in (chunk 849, row 0x0041D21B NUISystem::CManager::CreateComponent: `push 0x180 ; call operator new` before the
    // constructor 0x005415F0): the Ego_r.pdb data members (struct_layouts_egor.tsv) 0x30 lower in retail (STLport 4.6 container sizes),
    // so sizeof is retail's 0x180. Members only: no row reads them yet.
protected:
    int BInitialised;                            // +0x15c (Ego_r +396)
    C2DVector PositionOffset;                    // +0x160
    long TopIndex;                               // +0x168
    long SelectionIndex;                         // +0x16c
    long NumVisible;                             // +0x170
    std::vector<CComponent*> ScrollingChildren;  // +0x174 (STLport 12 bytes; Ego_r +420)
#endif
#ifdef FABLE_RETAIL_CDYNAMICLIST_FORWARDS
    // Opt-in (PLAN6 producer P3, kit P3_NUIFWD; F1-H1, override of an existing NUISystem::CChangingStateComponent slot, declaration only, no new slot, no layout change):
    // Ego_r.pdb + FableWin.pdb ?ChangeState@CDynamicList@NUISystem@@UAEXK@Z: vtable slot 48 = 0x00540E20, a jmp to the base body.
public:
    virtual void ChangeState(unsigned long);                            // 48 0x00540E20
#endif
};
}
#ifdef FABLE_RETAIL_CDYNAMICLIST_MEMBERS
FABLE_STATIC_ASSERT_AT(51, sizeof(NUISystem::CDynamicList) == 0x180);
#endif
#endif
