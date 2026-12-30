// CTCScriptedControl::Update() -- drive the front action: start it if not yet activated (slot 2), update it while not terminated (slot 1), and once terminated end it (slot 5) and erase it from PActionList
// Leaf: ?Update@CTCScriptedControl@@QAEXXZ
// Retail: Fable.exe 0x00713910, 109 bytes (plain `ret`).
// Callees: CActionBase virtual slots 2 (+0x08), 1 (+0x04) and 5 (+0x14); the action list's erase(iterator) @ 0x00719210
// (manifest "list<CCountedPointer<NCreatureMode::CModeHoverBase::CHoverAnim>>::erase" is a byte-twin propagation),
// iterator passed by value (built in its argument slot) and returned through the hidden pointer (the `push ecx` word).
// Layout: retail CTCScriptedControl: PActionList (STLport list, 4-byte sentinel pointer) +0x14; CActionBase:
// Activated +0x08, Terminated +0x09.
// Shape: each test re-reads the list head through the list pointer (esi); the end arm uses the inline
// GetCurrentAction() (empty ? 0 : front().Data), whose Data load is CSE'd with the Terminated test.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_ERASE_DECL
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
class CCharString;
class CTCScriptedControl { public:
    class CActionBase { public:                     // vtable 0x01265504
        virtual ~CActionBase();
        virtual void Update();                      // slot 1 (+0x04)
        virtual void OnActivate();                  // slot 2 (+0x08)
        virtual void OnAdd();
        virtual CCharString GetActionName() const;
        virtual void OnCleanup();                   // slot 5 (+0x14)
        CTCScriptedControl* PTCScript;              // +0x04
        bool  Activated;                            // +0x08
        bool  Terminated;                           // +0x09
    };
    virtual void v00();
    void*         ParentThing;                      // +0x04 (CTCBase)
    bool          ToBeRemoved;                      // +0x08
    bool          IsInGlobalUpdateTCs;              // +0x09
    unsigned char PScriptHandleImp[8];              // +0x0c
    std::list<CCountedPointer<CActionBase> > PActionList;                 // +0x14
    bool          Locked;                           // +0x18
    CActionBase* GetCurrentAction() { if (PActionList.empty()) return 0; return PActionList.begin()->Get(); }
    void Update();
};

void CTCScriptedControl::Update()
{
    if (!PActionList.empty() && !(*PActionList.begin())->Activated)
        (*PActionList.begin())->OnActivate();
    if (!PActionList.empty() && !(*PActionList.begin())->Terminated)
        (*PActionList.begin())->Update();
    if (!PActionList.empty() && (*PActionList.begin())->Terminated) {
        CActionBase* action = GetCurrentAction();
        if (action) {
            action->OnCleanup();
            PActionList.erase(PActionList.begin());
        }
    }
}