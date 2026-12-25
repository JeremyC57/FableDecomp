// CTCActionUseBuyOrSteal::CTCActionUseBuyOrSteal(CThing& owner) -- the inlined CTCActionUseBase constructor (CTCBase(owner), no action-use def, Usable), this class's vtable, an empty PPerformer intelligent pointer, not waiting for confirmation, then the component registers itself in the global update list
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0072A630, length 74 bytes.
// Leaf: ??0CTCActionUseBuyOrSteal
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10,
// CBaseIntelligentPointer::SetPItem @ 0x00A01B90, CTCBase::AddToGlobalTCs @ 0x00686ED0 (Ego_r.pdb name; the manifest's
// "std::list::push_back" is the list insert it performs). Vtables (rtti-vtables.tsv): 0x0126679C CTCActionUseBuyOrSteal,
// 0x01238C6C CIntelligentPointer. Layout from Ego_r.pdb: CTCActionUseBase = CTCBase (0xc) + CDefPointer<CActionUseDef const>
// PActionUseDef +0x0c + bool Usable +0x10 (sizeof 0x14); CTCActionUseBuyOrSteal adds CIntelligentPointer<CThing> PPerformer
// +0x14 and bool WaitingForConfirmation +0x1c (sizeof 0x20, matching the landed Create factory @ 0x004D2C12).
// Shape: CTCActionUseBase's own out-of-line constructor (0x004DA939) stores its vtable first; inlined here, that store is
// dead under the derived one and only its two member stores remain, ahead of the derived vtable store. The intelligent
// pointer is built by its inline converting constructor (base ctor, its vtable, SetPItem(0)); the bool follows in member
// order and AddToGlobalTCs is the constructor body. engine/CTCBase.h is a flattened POD (no virtuals), so the polymorphic
// CTCBase is modelled locally as the landed CTCBase-derived constructors do.
// TU: the destructor 0x0072A680 is in the same file. Only then the deleting destructor 0x0072A730 beside the class table takes it in line, as Fable.exe has it.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_VT_CTCACTIONUSEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCWIFE_MARRY
#define FABLE_RETAIL_CTCBASE_ADDTOGLOBALTCS
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
#include "engine/CTCActionUseBase.h"
#include "engine/CTCActionUseBuyOrSteal.h"
class CCharString; class CThing; enum ETCInterfaceType; enum EWhenToActivate;
class CThing;
class CBaseObject;


struct CDefPointee {                           // counted def: count at +4, slot 1 destroys
    virtual void v00();
    virtual void Destroy();                    // slot 1 (+4)
    long m_refCount;                           // +0x04
};

struct CDefPointer {                           // CDefPointer<T const>
    CDefPointee* m_pDef;
    CDefPointer() : m_pDef(0) { }
};

class CBaseObjectPointer;
class CBaseIntelligentPointer {                       // vtable 0x0129C95C (Ego_r: vptr + PData, 8 bytes)
public:
    CBaseIntelligentPointer();                           // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject* item);                    // 0x00A01B90
private:
    CBaseObjectPointer* PData;                           // +0x04
};

template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {   // CIntelligentPointer<CThing>, vtable 0x01238C6C
public:
    CIntelligentPointer(CBaseObject* item) : CBaseIntelligentPointer() { SetPItem(item); }

    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
};



CTCActionUseBuyOrSteal::CTCActionUseBuyOrSteal(CThing& owner)
    : CTCActionUseBase(owner), PPerformer(0), WaitingForConfirmation(false)
{
    AddToGlobalTCs();
}

#include "fable_compiler.h"
class CCharString; class CThing;
class CThing;
class CBaseObject;

struct CDefPointee {                           // counted def: count at +4, slot 1 destroys
    virtual void v00();
    virtual void Destroy();                    // slot 1 (+4)
    long m_refCount;                           // +0x04
};

class CBaseObjectPointer;
#include "engine/CIntelligentPointer.h"

CTCActionUseBuyOrSteal::~CTCActionUseBuyOrSteal()
{
    RemoveFromGlobalTCs();
}
