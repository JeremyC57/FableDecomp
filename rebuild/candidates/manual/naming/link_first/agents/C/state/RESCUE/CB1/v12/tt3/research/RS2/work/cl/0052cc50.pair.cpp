// NUISystem::CChangingStateComponent::CChangingStateComponent(long owner) -- CComponent(owner), the three vtables of this class (primary, +4, +0x18), then the state list at +0x13c: one self-linked sentinel node
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0052CC50, length 68 bytes.
// Callees: NUISystem::CComponent::CComponent(long) @ 0x005334A0, malloc @ 0x00BFEA0E (0xc-byte sentinel node; `add esp,4` after it).
// Vtables 0x01245DE4 / 0x01245DBC / 0x01245DB4 (rtti-vtables.tsv: NUISystem::CChangingStateComponent): the class overrides virtuals of its primary base and of the two interface
// bases at +4 and +0x18, so its constructor stores three vtables right after the base constructor returns. The bases' sizes are not in
// the PDB; the base is modelled as an opaque block up to the first own member. The chunk label "CDraggableInto::CDraggableInto" names the
// third body of the three; the other two are its ancestors (rtti-vtables.tsv).
// TU: the destructor 0x0052CCF0 is in the same file. Only then the deleting destructor 0x0052D770 beside the class table takes it in line, as Fable.exe has it.
#define FABLE_RETAIL_COBSERVER_DESTRUCTOR
#define FABLE_RETAIL_NUISYSTEM_CUIINTERFACE_INLINE_DTOR
extern "C" void* __cdecl malloc(unsigned int size);   // 0x00BFEA0E

struct CRetailList_node0xc {                     // VC6 Dinkumware list with 4-byte values: one sentinel node pointer
    struct node { node* next; node* prev; long value; };
    node* head;
    CRetailList_node0xc()
        : head(0)
    {
        node* sentinel = (node*)malloc(sizeof(node));   // linked to itself before it is stored
        sentinel->next = sentinel;
        sentinel->prev = sentinel;
        head = sentinel;
    }
};

namespace NUISystem {

struct IComponentA {                             // the interface base at +0x04 (vtable, 0x10 bytes of state)
    virtual void va00();
    unsigned char _state[0x10];
};

struct IComponentB {                             // the interface base at +0x18 (vtable only)
    virtual void vb00();
};

struct CComponentRoot {                          // the primary base: vptr at +0
    virtual void v00();
};

class CComponent : public CComponentRoot, public IComponentA, public IComponentB { public:
    unsigned char _body[0x13c - 0x1c];      // +0x1c .. +0x13c: the base's state
    CComponent(long owner);                            // 0x005334A0
};

class CChangingStateComponent : public CComponent { public:                        // vtables 0x01245DE4 / 0x01245DBC / 0x01245DB4
    virtual void v00();
    virtual void va00();
    virtual void vb00();
    CRetailList_node0xc m_stateList;           // +0x13c (list<long>: one sentinel pointer)
    CChangingStateComponent(long owner);
};

CChangingStateComponent::CChangingStateComponent(long owner)
    : CComponent(owner), m_stateList()
{
}

}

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
