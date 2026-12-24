// Leaf: ?AddChildDynamically@CMenuEntry@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z
// NUISystem::CMenuEntry::AddChildDynamically(CCountedPointer<CComponent>&) -- query the child's type (result unused) and hand it to the base AddChildDynamically
// Retail 0x0053D170, 31 bytes (vtable 0x0124662C slot 60). Callees: child->GetType (slot 65, +0x104; the release build
// keeps the virtual call of a compiled-out type check), CChangingStateComponent::AddChildDynamically 0x0052CAB0.
// Name: Ego_r.pdb and FableWin.pdb ?AddChildDynamically@CMenuEntry@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z.
#define FABLE_RETAIL_CCLICKABLE
#include "engine/NUISystem_CClickable.h"
#include "stlport/fable_containers.h"
template <class T> class CCountedPointer;
namespace NUISystem { class CAction; class CActionParam; class CComponent; enum EEvent; }
namespace NUISystem {

// CMenuEntry (vtable 0x0124662C).
class CMenuEntry : public CClickable {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CMenuEntry();
    virtual void Initialise();
    virtual void ProcessEvent(NUISystem::EEvent);
    virtual void ChangeState(unsigned long);
    virtual void Update(float);
    virtual void AddChildDynamically(CCountedPointer<NUISystem::CComponent> &);
    virtual void AddChild(CCountedPointer<NUISystem::CComponent> &);
    virtual void RemoveChild(unsigned long);
    virtual void AddThingActionParam(long);
    virtual void AddUIActionParam(NUISystem::CActionParam *);
    virtual void MakeUnavailable();
    virtual void MakeUnavailableDynamically();
    virtual void MakeAvailable();
    virtual void MakeAvailableDynamically();
    virtual void AddAction(CCountedPointer<NUISystem::CAction> &);
    virtual void AddActionOnSelected(CCountedPointer<NUISystem::CAction> &);
    virtual void AddActionOnUnselected(CCountedPointer<NUISystem::CAction> &);
    virtual void AddActionOnBack(CCountedPointer<NUISystem::CAction> &);
    virtual void AddPreAction(CCountedPointer<NUISystem::CAction> &);
    virtual void AddActionOnVisible(CCountedPointer<NUISystem::CAction> &);
    virtual bool IsClickable() const;
    virtual void OnLeftClicked();
    virtual void OnLeftUnclicked();
    virtual void OnRightClicked();
    virtual void OnRightUnclicked();
    virtual std::list<CCountedPointer<NUISystem::CAction>,std::allocator<CCountedPointer<NUISystem::CAction> > > *GetActions();
protected:
    virtual void OnHovered();
    virtual void OnUnhovered();
    virtual void OnObserverRemove();
    virtual void GoForward();
    virtual void GoBackwards();
};
void CMenuEntry::AddChildDynamically(CCountedPointer<NUISystem::CComponent> & child)
{
 child.Data->GetType();
 CClickable::AddChildDynamically(child);
}
}
