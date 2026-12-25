// CTCActionUseBuyHouse::`scalar_deleting_destructor'(unsigned int) -- leave the global update list, release both def pointers, ~CTCBase, free if asked
// Leaf: ??_GCTCActionUseBuyHouse@@UAEPAXI@Z
// Naming (NF457, r454b unit with 0x0072E690): the in-class CTCActionUseBuyHouse constructor takes `CThing&`, ??0CTCActionUseBuyHouse@@QAE@AAVCThing@@@Z as both PDB name sets spell it (the out-of-line row 0x0072E690; this TU emits it as a COMDAT for the vftable helper below); same bytes.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0072F040, length 91 bytes.
// Callees: CTCBase::RemoveFromGlobalTCs @ 0x00686DF0 (landed; `this` in ecx), the def objects' virtual
// slot 1 (`call [eax+4]` / `call [edx+4]`) when a release drops the count to zero, CTCBase::~CTCBase @
// 0x00686830, operator delete @ 0x00BFE9BC. Own vtable 0x01266A7C = CTCActionUseBuyHouse (rtti-vtables.tsv);
// the constructor is 0x0072E690.
//
// Layout = Ego_r.pdb CTCActionUseBuyHouse: CTCActionUseBase 0x14 {CTCBase 0xc, CDefPointer<CActionUseDef>
// PActionUseDef +0x0c, Usable +0x10}, CDefPointer<CBuyHouseDef> PDef +0x14, WaitingForConfirmation +0x18,
// HouseQuestion +0x1c.
// Shape: the deleting destructor with the whole destructor chain inlined: own vtable, the body's
// RemoveFromGlobalTCs, PDef's release, then the intermediate base's destructor (no vtable store, only
// PActionUseDef's release) and the out-of-line root destructor; `add esp,4` after operator delete.
// The `??_G` is pulled into the TU by a `new` factory (the vtable is emitted where the inline
// constructor stores it); the release and the destructors are `__forceinline` so the deleting
// destructor does not collapse to `call ??1`. Left implicit, the intermediate base's destructor is
// emitted out of line in this TU (it inlines in 0x007EBDD0's): it is written as an empty
// `__forceinline` destructor of a `__declspec(novtable)` model so it inlines without a vtable store.
#include "fable_compiler.h"
class CCharString; class CEnginePrimitivePrepareInfo; class CPersistContext; class CTCBase; class CTCParamsBase; class CThing; enum ETCInterfaceType; enum EWhenToActivate;
namespace NTCMessages { class CMessageBase; }
class CThing;

#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"

class CDefPointeeBase { public:                                    // counted definition object
    virtual void Destroy();                                 // slot 0
    virtual void Delete();                                  // slot 1
    long m_refCount;                                        // +4
};

template<class T>
class CDefPointer { public:
    T* m_pDef;
    CDefPointer() : m_pDef(0) { }
    FABLE_FORCEINLINE ~CDefPointer()
    {
        T* def = m_pDef;
        if (def != 0) {
            if (--def->m_refCount == 0)
                def->Delete();
            m_pDef = 0;
        }
    }
};

struct __declspec(novtable) CTCActionUseBase : CTCBase {   // 0x14 bytes
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual void OnCreate();
    virtual void OnInitialActivate();
    virtual void OnActionUse(CThing &);
    virtual EWhenToActivate GetWhenToActivate() const;
    virtual bool IsUsableWhileThingPerformingAction() const;
    virtual bool IsToActuallyUseActionUseAsIntendedGoddammitWeReallyHaveGotOurselvesInAMess() const;
    CDefPointer<CDefPointeeBase> PActionUseDef;             // +0x0c
    bool                         Usable;                    // +0x10
    CTCActionUseBase(CThing* owner);                        // 0x004DA939
    FABLE_FORCEINLINE ~CTCActionUseBase() { }
};

struct CTCActionUseBuyHouse : CTCActionUseBase {   // vtable 0x01266A7C
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    FABLE_FORCEINLINE virtual ~CTCActionUseBuyHouse() { RemoveFromGlobalTCs(); }
    virtual void OnCreate();
    virtual void OnActionUse(CThing &);
    virtual void GlobalUpdate(bool);
    CDefPointer<CDefPointeeBase> PDef;                      // +0x14
    bool                         WaitingForConfirmation;    // +0x18
    long                         HouseQuestion;             // +0x1c
    CTCActionUseBuyHouse(CThing& owner) : CTCActionUseBase(&owner), WaitingForConfirmation(false) { }
};

CTCActionUseBuyHouse* CreateActionUseBuyHouse(CThing* owner)
{
    return new CTCActionUseBuyHouse(*owner);
}