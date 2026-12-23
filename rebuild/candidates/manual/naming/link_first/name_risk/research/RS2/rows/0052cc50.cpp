// NUISystem::CChangingStateComponent::CChangingStateComponent(long owner) -- CComponent(owner), the three vtables of this class (primary, +4, +0x18), then the state list at +0x13c: one self-linked sentinel node
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0052CC50, length 68 bytes.
// Callees: NUISystem::CComponent::CComponent(long) @ 0x005334A0, malloc @ 0x00BFEA0E (0xc-byte sentinel node; `add esp,4` after it).
// Vtables 0x01245DE4 / 0x01245DBC / 0x01245DB4 (rtti-vtables.tsv: NUISystem::CChangingStateComponent): the class overrides virtuals of its primary base and of the two interface
// bases at +4 and +0x18, so its constructor stores three vtables right after the base constructor returns. The bases' sizes are not in
// the PDB; the base is modelled as an opaque block up to the first own member. The chunk label "CDraggableInto::CDraggableInto" names the
// third body of the three; the other two are its ancestors (rtti-vtables.tsv).
#define FABLE_RETAIL_CCOMPONENT
#include "engine/NUISystem_CComponent.h"
template <class T> class CCountedPointer;
namespace NUISystem { class CComponent; class CUIState; }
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
 public:                        // vtables 0x01245DE4 / 0x01245DBC / 0x01245DB4
    unsigned char _tail_of_base[8];                      // the shared base class is 8 bytes shorter than retail's
    CRetailList_node0xc m_stateList;           // +0x13c (list<long>: one sentinel pointer)
    CChangingStateComponent(long owner);
};

CChangingStateComponent::CChangingStateComponent(long owner)
    : CComponent(owner), m_stateList()
{
}

}