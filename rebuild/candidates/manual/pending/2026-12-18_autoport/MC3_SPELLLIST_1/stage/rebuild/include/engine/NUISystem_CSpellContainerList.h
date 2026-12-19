#ifndef FABLE_ENGINE_NUISYSTEM_CSPELLCONTAINERLIST_H
#define FABLE_ENGINE_NUISYSTEM_CSPELLCONTAINERLIST_H
// NUISystem::CSpellContainerList (new, chunk 849, row 0x0041D21B NUISystem::CManager::CreateComponent allocates it): RTTI .?AVCSpellContainerList@NUISystem@@
// with the single direct base NUISystem::CChangingStateComponent at +0 (ghidra_out/rtti_bases.tsv). Ego_r.pdb members (struct_layouts_egor.tsv) sit 0x30
// lower in retail (on the retail CChangingStateComponent, sizeof 0x15c), minus 4 after each STLport vector; constructor 0x00544B70 (retail
// `push 0x1a8 ; call operator new` in CreateComponent). Name set: Ego_r.pdb / FableWin.pdb ??0CSpellContainerList@NUISystem@@QAE@J@Z.
// Only the constructor is declared (the factory row calls nothing else). The guarded opt-ins below declare the rest.
#include "engine/NUISystem_CChangingStateComponent.h"
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
namespace NUISystem {
class CSpellContainerList : public CChangingStateComponent {
public:
    CSpellContainerList(long);                                                       // 0x00544B70
#ifdef FABLE_RETAIL_CSPELLCONTAINERLIST_VIRTUALS
    // Retail opt-in (chunk 886, row 0x0041E6D3 NUISystem::CManager::Action): the five virtuals CSpellContainerList adds after
    // CChangingStateComponent's 142 slots (vtable 0x012475C4; FableWin.pdb ?AddSpellSelectionChild / ?AddSpellIndicationChild /
    // ?SetSpellToAssign@CSpellContainerList@NUISystem@@UAEXJ@Z / ?ShowSpellSelectionChild / ?HideSpellSelectionChild, declaration
    // order = slot order, 0x00544310 / 0x00544330 / 0x00544100 / 0x00544110 / 0x00544190). Action calls slots 144 and 145
    // (`call [eax+240h]` 0x0041FC1F, `call [eax+244h]` 0x00420BDD). The Add*Child parameter is the AAV reference FableWin shows.
    virtual void AddSpellSelectionChild(CCountedPointer<CComponent>& child);        // slot 142 0x00544310
    virtual void AddSpellIndicationChild(CCountedPointer<CComponent>& child);       // slot 143 0x00544330
    virtual void SetSpellToAssign(long spell);                                      // slot 144 0x00544100
    virtual void ShowSpellSelectionChild();                                         // slot 145 0x00544110
    virtual void HideSpellSelectionChild();                                         // slot 146 0x00544190
#ifdef FABLE_RETAIL_CSPELLCONTAINERLIST_OFFSETS
    // PDB AddChildAndSetOffsets / InitialiseOffsets; retail calls +0x24c / +0x250.
    virtual void AddChildAndSetOffsets(CCountedPointer<CComponent>&);
    virtual void InitialiseOffsets(unsigned long);
#ifdef FABLE_RETAIL_CSPELLCONTAINERLIST_NEXT_SETTERS   // MC3 opt-in: slots 149 / 150 of vtable 0x012475C4, FableWin.pdb names (Alpha also Ego_r.pdb); no layout change
    virtual void SetNextSpellContainerAlpha(float alpha);                          // slot 149 0x005455A0
    virtual void SetNextSpellContainerPosition(C2DVector& position);               // slot 150 0x005455B0
#endif
#endif
#endif
protected:
    float LastInputTime;                                            // +0x15c (Ego_r +0x18c)
    unsigned long SpellIndex;                                       // +0x160
    unsigned long SelectedChild;                                    // +0x164
    CComponent* SpellSelectionChild;                                // +0x168
    CComponent* SpellIndicationChild;                               // +0x16c
    std::vector<CComponent*> SpellContainers;                       // +0x170 (STLport 12 bytes; Ego_r +0x1a0, 16)
    long SpellToAssign;                                             // +0x17c (Ego_r +0x1b0)
    C2DVector PositionOffset;                                       // +0x180
    float AlphaOffset;                                              // +0x188
    float NextSpellContainerAlpha;                                  // +0x18c
    C2DVector NextSpellContainerPosition;                           // +0x190
    C2DVector PositionOffsetToUse;                                  // +0x198
    float AlphaOffsetToUse;                                         // +0x1a0
#if defined(FABLE_RETAIL_CSPELLCONTAINERLIST_VTABLE)   // MC3 opt-in (owner 0x00544B70 with thunks 0x005455D0 / 0x005455E0; needs _VIRTUALS, _OFFSETS, _NEXT_SETTERS): Ego_r InputDelay (+472 = retail +0x1a4), the overrides (AddChild slot 59 0x00545370, Initialise 43, ChangeState 48, ProcessEvent 1 of the CObserver table) and the new protected slots 151 ScrollUp 0x00544520 / 152 ScrollDown 0x00544810 of vtable 0x012475C4
    float InputDelay;                                               // +0x1a4 (Ego_r +472)
public:
    virtual ~CSpellContainerList();                                 // 0x00544C10
    void GetDataFromDef();                                          // 0x00544480
    virtual void Initialise();                                      // slot 43 0x00544290
    virtual void ChangeState(unsigned long);                        // slot 48 0x00544350
    virtual void ProcessEvent(EEvent);                              // CObserver slot 1 0x00544D20
    virtual void AddChild(CCountedPointer<CComponent>& child);      // slot 59 0x00545370
protected:
    virtual void ScrollUp();                                        // slot 151 0x00544520
    virtual void ScrollDown();                                      // slot 152 0x00544810
#elif defined(FABLE_RETAIL_CSPELLCONTAINERLIST_ADDCHILD)   // MC3 opt-in (row 0x00545370): Ego_r + FableWin ?AddChild@CSpellContainerList@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z, the CComponent slot-59 override; declaration only
    unsigned char _pad_0x1a4[0x4];                                  // +0x1a4 pad as below
public:
    virtual void AddChild(CCountedPointer<CComponent>& child);      // slot 59 0x00545370
#else
    unsigned char _pad_0x1a4[0x4];                                  // +0x1a4 (Ego_r 476 bytes: tail padding / unnamed)
#endif
};
}
FABLE_STATIC_ASSERT_AT(49, sizeof(NUISystem::CSpellContainerList) == 0x1a8);
#endif
