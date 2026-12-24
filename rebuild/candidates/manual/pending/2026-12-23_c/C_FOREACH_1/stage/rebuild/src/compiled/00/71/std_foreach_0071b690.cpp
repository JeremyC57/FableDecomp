// std::for_each(std::list<CIntelligentPointer<CThing> >::iterator first, std::list<CIntelligentPointer<CThing> >::iterator last, CSetThingInLimbo f) -- passes the limbo flag to every live (not dead) thing of a thing owner's object list
// Leaf: ??$for_each@U?$_List_iterator@V?$CIntelligentPointer@VCThing@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@VCSetThingInLimbo@@@std@@YI?AVCSetThingInLimbo@@U?$_List_iterator@V?$CIntelligentPointer@VCThing@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThing@@@@@std@@@0@0V1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0071B690, 101 bytes, `ret 0Ch`. Caller: CTCThingOwner::OnSetInLimbo 0x0071B2BB (landed
// 0x0071B2A0/0x0071B2D0 name this callee). Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (three times),
// CThing::SetInLimbo(bool) @ 0x004C8CF0.
// STLport 4.6 `for_each` (stlport/fable_algorithm.h) over std::list; the iterator is `_List_iterator`, one node pointer with a user copy ctor, so `__fastcall` passes it on the stack and only the hidden functor pointer is in ecx.
// Shape: named `target` local so GetPItem runs before the flag push (retail order); dead bit = +0x91 bit 0.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_FOR_EACH_BODY
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
class CThing {
public:
    unsigned char _pad[0x91];
    unsigned char m_flags91;                      // +0x91 bit 0: dead
    bool IsDead() const { return (m_flags91 & 1) != 0; }
    void Kill(bool silent);                       // 0x004C9B80
    void SetInLimbo(bool inLimbo);                // 0x004C8CF0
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
class CSetThingInLimbo {
public:
    bool m_inLimbo;                               // +0x00
    CSetThingInLimbo(bool inLimbo) : m_inLimbo(inLimbo) {}
    void operator()(const CIntelligentPointer<CThing>& thing) const
    {
        if (thing.GetPItem() && !thing.GetPItem()->IsDead()) {
            CThing* target = thing.GetPItem();
            target->SetInLimbo(m_inLimbo);
        }
    }
};
typedef std::list<CIntelligentPointer<CThing> >::iterator CIterator;
template CSetThingInLimbo __fastcall std::for_each(CIterator, CIterator, CSetThingInLimbo);
