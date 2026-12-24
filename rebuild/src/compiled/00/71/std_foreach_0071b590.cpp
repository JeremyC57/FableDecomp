// std::for_each(std::list<CIntelligentPointer<CThing> >::iterator first, std::list<CIntelligentPointer<CThing> >::iterator last, CKillThing f) -- kills every live thing of a thing owner's object list
// Leaf: ??$for_each@U?$_List_iterator@V?$CIntelligentPointer@VCThing@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@VCKillThing@@@std@@YI?AVCKillThing@@U?$_List_iterator@V?$CIntelligentPointer@VCThing@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThing@@@@@std@@@0@0V1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0071B590, 85 bytes, `ret 0Ch`. Caller: CTCThingOwner::OnKill 0x0071B227. Callees:
// CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (twice), CThing::Kill(bool) @ 0x004C9B80.
// STLport 4.6 `for_each` (stlport/fable_algorithm.h) over std::list; the iterator is `_List_iterator`, one node pointer with a user copy ctor, so `__fastcall` passes it on the stack and only the hidden functor pointer is in ecx.
// Shape: the 1-byte functor (user ctor) comes back through the hidden pointer (`mov [ebp],bl`); a named `target` local
// (`CThing* target = thing.GetPItem(); target->Kill(flag)`) evaluates the object before pushing the flag -- the direct
// `thing.GetPItem()->Kill(flag)` pushes first and also changes the register allocation.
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
class CKillThing {
public:
    bool m_silent;                                // +0x00
    CKillThing(bool silent) : m_silent(silent) {}
    void operator()(const CIntelligentPointer<CThing>& thing) const
    {
        if (thing.GetPItem()) {
            CThing* target = thing.GetPItem();
            target->Kill(m_silent);
        }
    }
};
typedef std::list<CIntelligentPointer<CThing> >::iterator CIterator;
template CKillThing __fastcall std::for_each(CIterator, CIterator, CKillThing);
