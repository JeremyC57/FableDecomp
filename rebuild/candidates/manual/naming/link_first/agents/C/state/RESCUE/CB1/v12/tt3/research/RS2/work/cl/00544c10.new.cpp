// NUISystem::CSpellContainerList::~CSpellContainerList() -- stop observing the front-end manager, send it a fresh action of type 0xd3 (through a temporary counted pointer), free the SpellContainers storage, then the CChangingStateComponent destructor
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00544C10, length 259 bytes (called by the deleting destructor 0x005455F0).
// Callees: CManager::GetInstance @ 0x0041E5F2 (static `__fastcall`, twice), its virtual slots 5 RemoveObserver(CObserver*)
// (+0x14) and 14 ExecuteAction(const CCountedPointer<CAction>&) (+0x38), operator new @ 0x00BFEA1A (the 0x10-byte CAction and
// the 12-byte count block), malloc @ 0x00BFEA0E (the two list heads), the block's destroy function 0x00429F43 (stored, and
// called through the block), operator delete @ 0x00BFE9BC, free @ 0x00BFEA14 (vector storage),
// NUISystem::CChangingStateComponent::~CChangingStateComponent @ 0x0052CCF0.
// Vtables 0x012475C4 / 0x012475A0 / 0x01247598 = NUISystem::CSpellContainerList (rtti-vtables.tsv).
// Layout: Ego_r.pdb CSpellContainerList members 0x30 lower in retail (CChangingStateComponent ends at +0x15c): SpellContainers
// (vector<CComponent*>, 12 bytes) +0x170. NUISystem::CAction (landed ~CAction 0x0053FD00): ActionType +0, the head-only lists
// UIActionParams +4 / ThingActionParams +8, Valid +0xc.
// Shape: the three vtable stores, the observer base (+4) handed to RemoveObserver, then `CCountedPointer<CAction> action(new
// CAction)` with every constructor inline (`__forceinline`: CAction, its two list heads built in a local node, the count
// block; the block reads the object back through the pointer), the type stored through the pointer, ExecuteAction by
// reference, the inline counted release (block re-read from its frame word), the vector's null-tested free; one ebx zero.
#include "engine/CCountedPointer.h"
#include "fable_compiler.h"
#include "engine/NUISystem_CComponent.h"
class C2DVector; template <class T> class CCountedPointer;
namespace NUISystem { class CComponent; class CUIState; enum EEvent; }
extern "C" void* __cdecl malloc(unsigned int size);   // 0x00BFEA0E
extern "C" void  __cdecl free(void* block);           // 0x00BFEA14
void* __cdecl operator new(unsigned int size);        // 0x00BFEA1A

namespace NUISystem {

template<class T> struct CActionList {               // head-only doubly linked list (landed ~CAction model)
    struct SNode {
        SNode* next;                                 // +0x00
        SNode* prev;                                 // +0x04
        T      value;                                // +0x08
    };
    SNode* head;
    FABLE_FORCEINLINE CActionList() : head(0)
    {
        SNode* node = (SNode*)malloc(sizeof(SNode));
        node->next = node;
        node->prev = node;
        head = node;
    }
};

class CActionParam;
class CAction { public:                                     // 0x10 bytes
    long                       ActionType;           // +0x00 EActionType
    CActionList<CActionParam*> UIActionParams;       // +0x04
    CActionList<long>          ThingActionParams;    // +0x08
    bool                       Valid;                // +0x0c
    FABLE_FORCEINLINE CAction() : ActionType(0), Valid(true) { }
    ~CAction();                                      // 0x0053FD00
};

// NF37: 0x00429F43 is CCountedPointer<NUISystem::CAction>::DeleteData (Ego_r.pdb 0x00438DF1 + FableWin.pdb), the per-T deleter.

struct SCountBlock {
    long m_references;                               // +0
    void (__fastcall* m_pfnDestroy)(void*);          // +4
    void* m_pObject;                                 // +8
    FABLE_FORCEINLINE SCountBlock(void* object) : m_references(1), m_pfnDestroy(CCountedPointer<NUISystem::CAction>::DeleteData), m_pObject(object) { }
};

template<class T> struct CCountedPointer {
    T*           m_pObject;                          // +0
    SCountBlock* m_pCount;                           // +4
    FABLE_FORCEINLINE CCountedPointer(T* object) : m_pObject(object)
    {
        if (object)
            m_pCount = new SCountBlock(m_pObject);
        else
            m_pCount = 0;
    }
    FABLE_FORCEINLINE ~CCountedPointer()
    {
        if (m_pCount) {
            --m_pCount->m_references;
            if (m_pCount->m_references == 0) {
                m_pCount->m_pfnDestroy(m_pCount->m_pObject);
                operator delete(m_pCount);
            }
        }
    }
    T* operator->() const { return m_pObject; }
};

class CChangingStateComponent : public NUISystem::CComponent {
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
    unsigned char _body[0x28];               // +0x1c .. +0x15c: the base's state
};

class CManager { public:
    static CManager* __fastcall GetInstance();   // 0x0041E5F2
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void RemoveObserver(CObserver* observer);                        // slot 5 (+0x14)
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13();
    virtual void ExecuteAction(const CCountedPointer<CAction>& action);      // slot 14 (+0x38)
};

class CComponent;
template<class T> struct CRetailVector {             // STLport vector over a POD element
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    ~CRetailVector() { if (_M_start) free(_M_start); }
};

class CSpellContainerList : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CSpellContainerList();
    virtual void Initialise();
    virtual void ProcessEvent(NUISystem::EEvent);
    virtual void AddSpellSelectionChild(CCountedPointer<NUISystem::CComponent> &);
    virtual void AddSpellIndicationChild(CCountedPointer<NUISystem::CComponent> &);
    virtual void AddChild(CCountedPointer<NUISystem::CComponent> &);
    virtual void ChangeState(unsigned long);
    virtual void SetSpellToAssign(long);
    virtual void ShowSpellSelectionChild();
    virtual void HideSpellSelectionChild();
    virtual void AddChildAndSetOffsets(CCountedPointer<NUISystem::CComponent> &);
    virtual void InitialiseOffsets(unsigned long);
    virtual void SetNextSpellContainerAlpha(float);
    virtual void SetNextSpellContainerPosition(C2DVector &);
protected:
    virtual void ScrollUp();
    virtual void ScrollDown();
 public:
    float         LastInputTime;                     // +0x15c
    unsigned long SpellIndex;                        // +0x160
    unsigned long SelectedChild;                     // +0x164
    CComponent*   SpellSelectionChild;               // +0x168
    CComponent*   SpellIndicationChild;              // +0x16c
    CRetailVector<CComponent*> SpellContainers;      // +0x170
};

CSpellContainerList::~CSpellContainerList()
{
    CManager::GetInstance()->RemoveObserver(this);
    CCountedPointer<CAction> action(new CAction());
    action->ActionType = 0xd3;
    CManager::GetInstance()->ExecuteAction(action);
}

}