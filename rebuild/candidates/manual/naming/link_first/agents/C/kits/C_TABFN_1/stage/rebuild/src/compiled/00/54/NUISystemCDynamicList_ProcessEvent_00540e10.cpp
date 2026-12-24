// NUISystem::CDynamicList::ProcessEvent(EEvent) -- does nothing
// Leaf: ?ProcessEvent@CDynamicList@NUISystem@@UAEXW4EEvent@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00540E10, 3 bytes, thiscall; slot 1 of the CObserver part's class table 0x01246E20.
// Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT
#include "engine/NUISystem_CChangingStateComponent.h"
#include "stlport/fable_containers.h"
template <class T> class CCountedPointer;
namespace NUISystem { class CComponent; enum EEvent; }
namespace NUISystem {
class CDynamicList : public NUISystem::CChangingStateComponent {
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
  };

void CDynamicList::ProcessEvent(NUISystem::EEvent)
{}

}
