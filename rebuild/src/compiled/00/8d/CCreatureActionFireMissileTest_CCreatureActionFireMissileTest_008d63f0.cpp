// Leaf: ??0CCreatureAction_FireMissileTest@@QAE@ABV0@@Z
// CCreatureAction_FireMissileTest::CCreatureAction_FireMissileTest(const CCreatureAction_FireMissileTest&) -- copy constructor: base CCreatureActionBase(other), own vtable (0x01285544), the CIntelligentPointer at +0xa8 copy-constructed (inlined family-44 copy: base @ 0x00A01B10, vtable 0x01237F1C, SetPItem(other.GetPItem())), the word at +0xb0 copied
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D63F0, length 79 bytes.
// Callees: CCreatureActionBase::CCreatureActionBase(const CCreatureActionBase&) @ 0x0062EBC0, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CBaseIntelligentPointer::SetPItem @ 0x00A01B90.
// Shape: `ret 4`; the trailing word is copied through eax after the pointer member. Class name from the vtable (rtti-vtables.tsv); the chunk label "CCreatureAction_PickUpJug" is propagated.
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCreatureActionBase.h"
class CCreatureActionBase;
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
class CThing;
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {   // vtable 0x01237F1C
public:
    CIntelligentPointer() : CBaseIntelligentPointer() { SetPItem(0); }
    CIntelligentPointer(const CIntelligentPointer& other) : CBaseIntelligentPointer() { SetPItem(other.GetPItem()); }

    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};


class CCreatureAction_FireMissileTest : public CCreatureActionBase {   // vtable 0x01285544; sizeof 0xb4
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void PerformAction();
    virtual CCreatureActionBase *Clone() const;
public:
    
    CIntelligentPointer<const CThing> m_target;           // +0xa8
    long m_amount;                          // +0xb0
    CCreatureAction_FireMissileTest(const CCreatureAction_FireMissileTest& other);
};

CCreatureAction_FireMissileTest::CCreatureAction_FireMissileTest(const CCreatureAction_FireMissileTest& other)
    : CCreatureActionBase(other)
    , m_target(other.m_target)
    , m_amount(other.m_amount)
{
}