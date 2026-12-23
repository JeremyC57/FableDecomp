// NUISystem::CChangingStateComponent::~CChangingStateComponent() -- store the class's three vtables, destroy the StatesToDo list, then run ~CComponent
// Leaf: ??1CChangingStateComponent@NUISystem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052CCF0, 42 bytes, thiscall, tail `jmp` to ~CComponent.
// Identity (proven): it stores the three CChangingStateComponent vtables 0x01245DE4 (+0x00), 0x01245DBC (+0x04), 0x01245DB4 (+0x18)
//   (RTTI .?AVCChangingStateComponent@NUISystem@@ over CComponent : CUIInterface, CObserver +4, CActionParam +0x18); the class's own
//   ??_G 0x0052D770 (slot 0) expands the same body; 32 callers are derived-class destructors. Ego_r.pdb / FableWin.pdb:
//   ??1CChangingStateComponent@NUISystem@@UAE@XZ (already the binding of caller 0x00541870; 0x00549A00's "??1CDraggableInto@...QAE"
//   binding of this address is wrong). The catalog's "CTCIdleScheduler::Clear" is propagated.
// Callees: std::_List_base<EChangingStateComponentState>::~_List_base 0x0052D5C0 (StatesToDo +0x13C; clear() inlined, free
//   0x00BFEA14; landed caller bindings say ??1CStateList@NUISystem / catalog "SortTreeRecursively"), NUISystem::CComponent::~CComponent 0x00532D90.
// Layout: retail CComponent is 0x134 bytes (its STLport containers are narrower than Ego_r's); StatesBeingDone +0x134, StatesDone
//   +0x138, StatesToDo +0x13C (one-word STLport list). No engine header exists for these NUISystem classes.
// Shape: user-declared inline virtual dtor (stores all three vtables), as the landed ??_G 0x0052D770.
#define FABLE_RETAIL_NUISYSTEM_CUIINTERFACE_INLINE_DTOR
#define FABLE_RETAIL_COBSERVER_DESTRUCTOR
#define FABLE_RETAIL_CCOMPONENT
extern "C" void __cdecl free(void* block);                 // 0x00BFEA14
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
    EChangingStateComponentState StatesBeingDone;           // +0x134
    EChangingStateComponentState StatesDone;                // +0x138
    std::list<EChangingStateComponentState> StatesToDo;     // +0x13c
    float ParentUpdateTime;
    unsigned long CurrentState;
    unsigned long TargetState;
    unsigned long RequestedState;
    float UpdateTime;
    bool PreviousUpdateChanged;
    unsigned long PreviousState;
};
}
void DestroyChangingStateComponent(NUISystem::CChangingStateComponent* p) { p->NUISystem::CChangingStateComponent::~CChangingStateComponent(); }