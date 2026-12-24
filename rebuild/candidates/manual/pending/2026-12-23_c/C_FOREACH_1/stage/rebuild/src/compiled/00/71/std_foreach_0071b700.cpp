// std::for_each(std::list<CIntelligentPointer<CThing> >::iterator first, std::list<CIntelligentPointer<CThing> >::iterator last, CSetThingAsDrawable f) -- passes the drawable flag (virtual CThing slot 28) to every live (not dead) thing of a thing owner's object list
// Leaf: ??$for_each@U?$_List_iterator@V?$CIntelligentPointer@VCThing@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@VCSetThingAsDrawable@@@std@@YI?AVCSetThingAsDrawable@@U?$_List_iterator@V?$CIntelligentPointer@VCThing@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThing@@@@@std@@@0@0V1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0071B700, 101 bytes, `ret 0Ch`. Caller: CTCThingOwner 0x0071B2EB. Callees:
// CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (three times), CThing virtual slot 28 (+0x70).
// STLport 4.6 `for_each` (stlport/fable_algorithm.h) over std::list; the iterator is `_List_iterator`, one node pointer with a user copy ctor, so `__fastcall` passes it on the stack and only the hidden functor pointer is in ecx.
// Shape: a virtual call loads the object (and its vtable) before the push, so the direct form already matches.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_FOR_EACH_BODY
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
class CThing {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void SetAsDrawable(bool drawable);    // slot 28 (+0x70)
    unsigned char _pad[0x8d];
    unsigned char m_flags91;                      // +0x91 bit 0: dead
    bool IsDead() const { return (m_flags91 & 1) != 0; }
    void Kill(bool silent);                       // 0x004C9B80
    void SetInLimbo(bool drawable);                // 0x004C8CF0
};
class CBaseObject;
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
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {

public:
    T* GetPItem() const { return reinterpret_cast<T*>(CBaseIntelligentPointer::GetPItem()); }
public:
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem(reinterpret_cast<CBaseObject*>(item)); }
};
class CSetThingAsDrawable {
public:
    bool m_drawable;                               // +0x00
    CSetThingAsDrawable(bool drawable) : m_drawable(drawable) {}
    void operator()(const CIntelligentPointer<CThing>& thing) const
    {
        if (thing.GetPItem() && !thing.GetPItem()->IsDead())
            thing.GetPItem()->SetAsDrawable(m_drawable);
    }
};
typedef std::list<CIntelligentPointer<CThing> >::iterator CIterator;
template CSetThingAsDrawable __fastcall std::for_each(CIterator, CIterator, CSetThingAsDrawable);
