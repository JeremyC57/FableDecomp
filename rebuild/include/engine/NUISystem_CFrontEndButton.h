#ifndef FABLE_ENGINE_NUISYSTEM_CFRONTENDBUTTON_H
#define FABLE_ENGINE_NUISYSTEM_CFRONTENDBUTTON_H
#ifdef FABLE_RETAIL_CFRONTENDBUTTON_OVERRIDES
#ifndef FABLE_RETAIL_CFRONTENDBUTTON_HP31_DECLS
#define FABLE_RETAIL_CFRONTENDBUTTON_HP31_DECLS
#endif
#endif
// NUISystem::CFrontEndButton (new, chunk 765): RTTI .?AVCFrontEndButton@NUISystem@@, single direct base NUISystem::CClickable at +0 (ghidra_out/rtti_bases.tsv).
// Vtables 0x01249554 (+0, slot 0 the ??_G 0x0054E1C0), 0x01249530 (+4, CObserver) and 0x01249528 (+0x18, CActionParam) (rtti-vtables.tsv).
// Name set: Ego_r.pdb / FableWin.pdb ??0CFrontEndButton@NUISystem@@QAE@J@Z, ??0CFrontEndButton@NUISystem@@QAE@ABV01@@Z, ??1CFrontEndButton@NUISystem@@UAE@XZ.
// The destructor 0x0054DED0 stores the vptrs, destroys the UIActionParams list and the two CCountedPointer<CAction> vectors,
// then ~CClickable; its user body is empty.
// Data members are not modelled (no row needs them), hence no sizeof assertion. The overrides come with FABLE_RETAIL_CFRONTENDBUTTON_OVERRIDES.
#include "engine/NUISystem_CClickable.h"
#ifdef FABLE_RETAIL_CFRONTENDBUTTON_MEMBERS
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#endif
namespace NUISystem {
class CFrontEndButton : public CClickable {
public:
    CFrontEndButton(long);
    CFrontEndButton(const CFrontEndButton&);
    virtual ~CFrontEndButton();
#ifdef FABLE_RETAIL_CFRONTENDBUTTON_OVERRIDES
    // Opt-in (kit C_UITABLES_1): the slots in which the tables 0x01249554 and 0x01249530 differ from the base class's, as in Fable.exe;
    // Ego_r.pdb / FableWin.pdb spellings. Declarations only, no layout change. It takes the older switches for the other slots along (top of the file).
    virtual void ProcessEvent(EEvent);                                  //   1 0x0054DBC0 (CObserver's table)
    virtual void Initialise();                                          //  43 0x0054DB50
    virtual void AddAction(CCountedPointer<CAction>&);                  //  66 0x0054E1E0
    virtual void AddActionOnDelete(CCountedPointer<CAction>&);          // 150 0x0054E230, the one new slot
protected:
    virtual void OnObserverRemove();                                    // 109 0x0054DE70
    virtual void OnHovered();                                           // 143 0x0054DC30
    virtual void OnUnhovered();                                         // 144 0x0054DCC0
    virtual void OnLeftClicked();                                       // 146 0x0054DD50
    virtual void OnLeftUnclicked();                                     // 147 0x0054DDB0
    virtual void OnRightClicked();                                      // 148 0x0054DE10
public:
#endif
    void GetDataFromDef();
#ifdef FABLE_RETAIL_CFRONTENDBUTTON_HP31_DECLS
    // Add-only opt-in (header agent HP31, 2026-11-30, row 0x0054DB40): the CClickable override of slot 149 of the retail vtable
    // 0x01249554 (rtti-vtables-full: that one slot only), Ego_r.pdb / FableWin.pdb ?OnRightUnclicked@CFrontEndButton@NUISystem@@MAEXXZ
    // (protected). Declaration only.
protected:
    virtual void OnRightUnclicked();                                // slot 149, 0x0054DB40
public:
#endif
#ifdef FABLE_RETAIL_CFRONTENDBUTTON_MEMBERS
    // Retail opt-in (chunk 849, row 0x0041D21B NUISystem::CManager::CreateComponent: `push 0x1b4 ; call operator new` before the
    // constructor 0x0054E0B0): the Ego_r.pdb data members (struct_layouts_egor.tsv) 0x30 lower in retail (STLport 4.6 container sizes),
    // so sizeof is retail's 0x1b4. Members only: no row reads them yet.
protected:
    float m_fLastInputTime;                      // +0x194 (Ego_r +452)
    std::vector<CCountedPointer<CAction> > Actions; // +0x198 (STLport 12 bytes; Ego_r +456)
    std::vector<CCountedPointer<CAction> > ActionsOnDelete; // +0x1a4 (Ego_r +472)
    std::list<CActionParam*> UIActionParams;     // +0x1b0 (STLport 4 bytes; Ego_r +488)
#endif
};
}
#ifdef FABLE_RETAIL_CFRONTENDBUTTON_MEMBERS
FABLE_STATIC_ASSERT_AT(34, sizeof(NUISystem::CFrontEndButton) == 0x1b4);
#endif
#endif
