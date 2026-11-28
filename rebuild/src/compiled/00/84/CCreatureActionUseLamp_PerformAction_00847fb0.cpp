// CCreatureAction_UseLamp::PerformAction() -- toggle the light of the object being used: if the target exists, is not flagged (bit 0 of +0x91) and has a CTCLight (interface type 0x27), switch the light to the opposite of its current state
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Grade: RELOCATION_MATCH (retry 10, RTM 3077) -- HasTC + the ternary GetTC model on a GetPItem() thing local: the light loads straight into ecx and the bool builds in dl
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00847FB0, length 106 bytes.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PObjectToUse at +0xa8, three times, the member address kept in esi),
// CVectorMap::LowerBound @ 0x0040F020 (the inlined GetInterface lookup for type 0x27 = bit 7 of the bitset dword at +0x24:
// VC reads the byte and tests its sign, `mov cl,[eax+24h] ; test cl,cl ; jns`), CTCLight::SetActive(bool) @ 0x006412B0.
// Shape: the three guards are early returns; `!light->Active` on a bool member gives `test dl,dl ; sete dl ; push edx`.
// Layout: PObjectToUse is the CIntelligentPointer<CThing> at +0xa8 (Ego_r.pdb +0xb4, retail CCreatureActionBase is 0xa8 bytes);
// CTCLight's active byte at +0x1c. Modelled locally (the generated headers flatten the bases).
#include "fable_compiler.h"
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];         // +0x20 std::bitset of interface types
    CInterfaceMap m_interfaces;             // +0x44
    unsigned char _pad54[0x3d];
    unsigned char m_flags91;                // +0x91 (bit 0 tested here)
    template<class T> FABLE_FORCEINLINE T* GetTC(long wanted)        // the landed 0x00584157 lookup: the entry pick as one ternary, the component read once
    {
        ETCInterfaceType type = (ETCInterfaceType)(wanted);
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound(type);
        return (T*)((it == map->end() || wanted < it->first) ? map->end() : it)->second;
    }
    unsigned long HasTC(long interfaceType) const { return m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31)); }
};
class CTCLight { public:
    unsigned char _pad[0x1c];
    bool Active;                            // +0x1c
    void SetActive(bool active);            // 0x006412B0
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

// NF483 class port (2026-11-28, route B / R482-1): the base is the shared CCreatureActionBase (its engine header under the landed define
// block below, copied from the landed includer 00/69/CCreatureActionBase_PreventSneaking_00692820.cpp), replacing this row's stand-in `CCreatureActionBase`; CCreatureAction_UseLamp stays the row's local
// retail-offset model, now derived from it, so its override is virtual (the Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCreatureActionBase.h"

class CCreatureAction_UseLamp : public CCreatureActionBase { public:
    CIntelligentPointer<CThing> PObjectToUse;   // +0xa8 CIntelligentPointer<CThing>
    void PerformAction();
};

void CCreatureAction_UseLamp::PerformAction()
{
    if (PObjectToUse.GetPItem() == 0)
        return;
    if (PObjectToUse.GetPItem()->m_flags91 & 1)
        return;
    CThing* object = PObjectToUse.GetPItem();
    if (object->HasTC(0x27)) {
        CTCLight* light = object->GetTC<CTCLight>(0x27);
        light->SetActive(!light->Active);
    }
}