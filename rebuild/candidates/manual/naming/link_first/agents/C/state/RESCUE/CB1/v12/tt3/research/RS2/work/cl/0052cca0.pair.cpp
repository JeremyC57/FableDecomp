// NUISystem::CChangingStateComponent::CChangingStateComponent(const CChangingStateComponent& other) -- copy constructor: copies the CComponent base and starts an empty StatesToDo list
// Leaf: ??0CChangingStateComponent@NUISystem@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052CCA0, 70 bytes, `ret 4`, no EH frame.
// Identity: the body stores NUISystem::CChangingStateComponent's own vtables (RTTI 0x01245DE4 +0, 0x01245DBC +4,
//   0x01245DB4 +0x18) after calling CComponent's copy constructor ??0CComponent@NUISystem@@QAE@ABV01@@Z (landed 0x00533720)
//   with the argument, so it is Ego_r.pdb ??0CChangingStateComponent@NUISystem@@QAE@ABV01@@Z. 21 callers: the copy
//   constructors of the derived UI components (CSprite, CTextSlider, ...). The landed 0x00533720 calls this row "the
//   CDraggableInto copy-style constructor"; the stored vtables say otherwise.
// Callees: CComponent::CComponent(const CComponent&) 0x00533720; malloc 0x00BFEA0E (the STLport list header node, 0x0C).
// Layout: retail CComponent is 0x134 bytes (landed 0x00533720: CUIInterface +0, CObserver +4 (0x14), CActionParam +0x18);
//   Ego_r.pdb CChangingStateComponent then has StatesBeingDone / StatesDone and the
//   list<EChangingStateComponentState> StatesToDo (retail 4-byte STLport list at +0x13C, PDB +0x164). Only the base and
//   the list are constructed: the user copy constructor leaves the remaining members uninitialised (GetDataFromDef in the
//   base copy constructor fills the component from its def). No engine header for the class.
// Shape: STLport 4.6 `_List_base()`: `_M_node(0)` (the `mov [esi+13Ch],0` dead store before the call), then a LOCAL node
//   self-linked before it is stored (as landed 0x00533720).
// TU: the destructor 0x0052CCF0 is in the same file. Only then the deleting destructor 0x0052D770 beside the class table takes it in line, as Fable.exe has it.
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_COPY_CTOR
#define FABLE_RETAIL_COBSERVER_DESTRUCTOR
#define FABLE_RETAIL_NUISYSTEM_CUIINTERFACE_INLINE_DTOR
#include <stdlib.h>
#include "engine/NUISystem_CComponent.h"
template <class T> class CCountedPointer;
namespace NUISystem { class CComponent; class CUIState; }

namespace std {
template <class T, class A = allocator<T> > } // namespace std

namespace NUISystem {



class CChangingStateComponent : public CComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CChangingStateComponent();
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
    enum EChangingStateComponentState { ECHANGING_STATE_NONE = 0 };
    CChangingStateComponent(const CChangingStateComponent& other);
    EChangingStateComponentState            StatesBeingDone;   // +0x134
    EChangingStateComponentState            StatesDone;        // +0x138
    std::list<EChangingStateComponentState> StatesToDo;        // +0x13C
    float                                   ParentUpdateTime;  // +0x140
    unsigned long                           CurrentState;      // +0x144
    unsigned long                           TargetState;       // +0x148
    unsigned long                           RequestedState;    // +0x14C
    float                                   UpdateTime;        // +0x150
    bool                                    PreviousUpdateChanged;   // +0x154
    unsigned long                           PreviousState;     // +0x158
};

CChangingStateComponent::CChangingStateComponent(const CChangingStateComponent& other)
    : CComponent(other)
{
}

} // namespace NUISystem

template <class T> class CCountedPointer;
namespace NUISystem { class CComponent; class CUIState; }
extern "C" void __cdecl free(void* block);                 // 0x00BFEA14
namespace std {
template <class _Tp, class _Alloc = allocator<_Tp> > template <class _Key, class _Compare = less<_Key>, class _Alloc = allocator<_Key> > class set {
public:
    ~set();
    void* _M_header;
    unsigned int _M_node_count;
    _Compare _M_key_compare;
};
}
namespace NUISystem {
enum EEvent { };
enum EActionParamType { };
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
