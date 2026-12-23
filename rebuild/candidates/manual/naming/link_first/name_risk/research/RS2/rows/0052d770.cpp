// NUISystem::CChangingStateComponent::`scalar deleting destructor'(unsigned int) -- stores the class's three vtables, destroys the StatesToDo list, runs ~CComponent, frees for flag bit 0
// Leaf: ??_GCChangingStateComponent
// Naming wave 30 (family stl): StatesToDo is the one-word STLport std::list<EChangingStateComponentState> (Ego_r.pdb; the landed own row 0x0052CCF0 model):
//   its out-of-line destructor 0x0052D5C0 is ??1?$_List_base@W4EChangingStateComponentState@CChangingStateComponent@NUISystem@@...
//   (was the invented ??1CStateList@NUISystem@@QAE@XZ); StatesBeingDone / StatesDone take the PDB enum type.
// Retail: Fable.exe 0x0052D770, 63 bytes; NUISystem::CChangingStateComponent vtable 0x01245DE4 slot 0
// (rtti-vtables.tsv). The manifest label "CThingTrackNode::`vector_deleting_destructor'" is propagated.
// Vtables: 0x01245DE4 (+0x00, primary), 0x01245DBC (+0x04, nine slots), 0x01245DB4 (+0x18, one slot);
// CComponent has the same three (0x0124608C/64/5C).
// Callees: the StatesToDo list destructor 0x0052D5C0 (out of line; labelled "SortTreeRecursively"),
// NUISystem::CComponent::~CComponent 0x00532D90, operator delete 0x00BFE9BC.
// Retail layout: StatesToDo at +0x13c (Ego_r.pdb +0x164: the retail CComponent is 0x134 bytes, its
// containers narrower). Local model: the three CComponent bases are descriptive.
// Shape: a user-declared inline virtual destructor (it stores all three vtables, unlike a generated one),
// the member destroyed before the out-of-line base destructor; `new` with an inline constructor pulls the
// vtable and the `??_G` into the TU.
#define FABLE_RETAIL_CCOMPONENT
#include "stlport/fable_containers.h"
#include "engine/NUISystem_CComponent.h"
template <class T> class CCountedPointer;
namespace NUISystem { class CComponent; class CUIState; }
namespace NUISystem {





class CChangingStateComponent : public CComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CChangingStateComponent() {}
    virtual void Initialise();
    virtual void Update(float);
    virtual void ForceState(unsigned long, bool);
    virtual void ChangeState(unsigned long, float);
    virtual void ChangeState(unsigned long);
    virtual NUISystem::CUIState *GetCurrentState();
    virtual NUISystem::CUIState *GetState(unsigned long);
    virtual const NUISystem::CUIState *GetState(unsigned long) const;
    virtual bool HasState(unsigned long);
    virtual void UpdateStateChange();
    virtual bool ChangedStateLastUpdate();
    virtual bool ChangedState();
    virtual bool InternalChanged();
    virtual unsigned long GetCurrentStateIndex();
    virtual unsigned long GetTargetStateIndex() const;
    virtual float GetUpdateTime() const;
    virtual void AddChildDynamically(CCountedPointer<NUISystem::CComponent> &);
    virtual bool IsPositionIndependent() const;
    virtual bool IsZoomIndependent() const;
protected:
    virtual void ProcessChangeState();
    virtual bool AllChildrenChangedState();
    virtual void OnActivate();
    virtual void OnDeactivate();
 public:
    enum EChangingStateComponentState { };
    EChangingStateComponentState StatesBeingDone;        // +0x134
    EChangingStateComponentState StatesDone;             // +0x138
    std::list<EChangingStateComponentState> StatesToDo;  // +0x13c (one-word STLport list)
    float      ParentUpdateTime;
    unsigned long CurrentState;
    unsigned long TargetState;
    unsigned long RequestedState;
    float      UpdateTime;
    bool       PreviousUpdateChanged;
    unsigned long PreviousState;
    CChangingStateComponent(long a0) : CComponent(a0) {}
};

} // namespace NUISystem

NUISystem::CChangingStateComponent* NewChangingStateComponent(long a0)
{
    return new NUISystem::CChangingStateComponent(a0);
}