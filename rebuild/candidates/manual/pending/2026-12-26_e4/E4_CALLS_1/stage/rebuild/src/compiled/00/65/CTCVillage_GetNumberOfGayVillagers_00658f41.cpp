#pragma optimize("s", on)
// CTCVillage::GetNumberOfGayVillagers() -- count the live village people whose GetSex() (0x00661FF0) is SEX_MALE and whose flag byte at +0x1c9 has both bits 3 and 4 set
// Leaf: ?GetNumberOfGayVillagers@CTCVillage@@QBEJXZ
// Retail: Fable.exe @ 0x00658F41, 97 bytes; size TU (unaligned entry, as the landed CTCVillage rows): `optimize("s",on)`.
// Callees: IS_THING_ALIVE(const CIntelligentPointer<CThingAICreature>&) 0x004AB8F0 (__fastcall); CBaseIntelligentPointer::
//          GetPItem 0x00A01B50 (x3); CThingCreatureBase::GetSex 0x00661FF0.
// Layout: retail CTCVillage (lists are a bare 4-byte head pointer, see the landed CTCVillage rows): VillagePeople +0x2c
//         (PDB +0x34); list node {next, prev, CIntelligentPointer<CThingAICreature> +8}; the creature's flag byte +0x1c9.
// Shape: the count lives in ebp; the list end is re-read from the member each pass; the element address is kept in ebx.
enum ESex { SEX_NONE = 0, SEX_MALE = 1, SEX_FEMALE = 2 };
#define FABLE_RETAIL_CTHINGCREATUREBASE_GETSEX_DECL
#include "engine/CThingCreatureBase.h"
class CThingAICreature {
public:
    unsigned char _pad_0x00[0x1c9];
    unsigned char m_flags1c9;                   // +0x1c9 (bit 3, bit 4)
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
    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};
template<class T> bool __fastcall IS_THING_ALIVE(const T& thing);   // 0x004AB8F0

struct SVillagerNode {                          // STLport list node
    SVillagerNode* _M_next;
    SVillagerNode* _M_prev;
    CIntelligentPointer<CThingAICreature> _M_data;
};

class CTCVillage { public:
    unsigned char  _pad_0x00[0x2c];
    SVillagerNode* VillagePeople;               // +0x2c list head node
    long GetNumberOfGayVillagers() const;
};

long CTCVillage::GetNumberOfGayVillagers() const
{
    long count = 0;
    for (SVillagerNode* node = VillagePeople->_M_next; node != VillagePeople; node = node->_M_next) {
        CIntelligentPointer<CThingAICreature>& villager = node->_M_data;
        if (IS_THING_ALIVE(villager) && reinterpret_cast<const CThingCreatureBase*>(villager.GetPItem())->GetSex() == SEX_MALE &&
            (villager.GetPItem()->m_flags1c9 & 8) && (villager.GetPItem()->m_flags1c9 & 0x10))
            ++count;
    }
    return count;
}