// Leaf: ?ProcessEvent@CDynamicList@NUISystem@@UAEXW4EEvent@2@@Z
// Empty member hook. __fastcall this=ecx.
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT
#include "engine/NUISystem_CChangingStateComponent.h"
#include "stlport/fable_containers.h"
template <class T> class CCountedPointer;
namespace NUISystem { class CComponent; enum EEvent; }
namespace NUISystem { 
struct CDynamicList : public NUISystem::CChangingStateComponent {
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
}namespace NUISystem {

void CDynamicList::ProcessEvent(NUISystem::EEvent a0)
{}

}