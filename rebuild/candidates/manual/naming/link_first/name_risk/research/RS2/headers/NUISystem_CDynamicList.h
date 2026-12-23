#ifndef FABLE_ENGINE_NUISYSTEM_CDYNAMICLIST_H
#define FABLE_ENGINE_NUISYSTEM_CDYNAMICLIST_H
// NUISystem::CDynamicList (new, chunk 765): RTTI .?AVCDynamicList@NUISystem@@, single direct base NUISystem::CChangingStateComponent at +0 (ghidra_out/rtti_bases.tsv).
// Vtables 0x01246E44 (+0, slot 0 the ??_G 0x00541870), 0x01246E20 (+4, CObserver) and 0x01246E18 (+0x18, CActionParam) (rtti-vtables.tsv).
// Name set: Ego_r.pdb / FableWin.pdb ??0CDynamicList@NUISystem@@QAE@J@Z, ??0CDynamicList@NUISystem@@QAE@ABV01@@Z, ??1CDynamicList@NUISystem@@UAE@XZ.
// The destructor 0x00541350 stores the three vptrs, frees the 12-byte STLport vector at +0x174 and calls
// ~CChangingStateComponent 0x0052CCF0; its user body is empty.
// Data members are not modelled (no row needs them), hence no sizeof assertion. Overrides are not declared.
#include "engine/NUISystem_CChangingStateComponent.h"
#ifdef FABLE_RETAIL_CDYNAMICLIST_MEMBERS
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#endif
template <class T> class CCountedPointer;
namespace NUISystem { class CComponent; enum EEvent; }
namespace NUISystem {
class CDynamicList : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CDynamicList();
    virtual void Update(float);
    virtual void Initialise();
    virtual void ProcessEvent(NUISystem::EEvent);
    virtual void ChangeState(unsigned long);
    virtual void ResetPositions();
    virtual unsigned long GetSelectedIndex();
    virtual void SetSelectionIndex(unsigned long);
    virtual void ScrollSelectionUp();
    virtual void ScrollSelectionDown();
    virtual void RemoveChild(unsigned long);
    virtual void InsertChild(unsigned long, CCountedPointer<NUISystem::CComponent> &);
    virtual void DeleteChild(unsigned long);
    virtual std::vector<NUISystem::CComponent *,std::allocator<NUISystem::CComponent *> > &GetScrollingChildren();

public:
    CDynamicList(long);
    CDynamicList(const CDynamicList&);
protected:
    void GetDataFromDef();                                          // ?GetDataFromDef@CDynamicList@NUISystem@@IAEXXZ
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
};
}
#ifdef FABLE_RETAIL_CDYNAMICLIST_MEMBERS
FABLE_STATIC_ASSERT(sizeof(NUISystem::CDynamicList) == 0x180);
#endif
#endif
