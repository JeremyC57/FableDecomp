// CTCInventory::RemoveItemFromInventory(long defIndex, long count) -- remove through the base, then clear every quick-access and context-sensitive entry of that def that is no longer held (repeating the quick-access pass while it clears), and switch the owner's light off when the def has a light sub-def
// Leaf: ?RemoveItemFromInventory@CTCInventory@@UAEXJJ@Z
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad21[0x44 - 0x21] removed.
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00583CD4, 338 bytes, `ret 8`. Size TU with a frame pointer:
//   `#pragma optimize("s", on)` (no frame words: the flag and both def pointers live in the argument slots).
// Callees: CTCInventoryBase::RemoveItemFromInventory(long, long) @ 0x005BF3C6 (landed),
//   NInventory::CTCInventoryBase::GetNumberOfItemsOfTypeInInventory(long) const @ 0x005BDF08, CTCBase::GetDefinitionManager @ 0x006869D0,
//   CDefinitionManager::GetDef<CThingBaseDef> const @ 0x0042AF3C, CDefClassBase::GetSubDef<CLightDef> const @ 0x0059346A (landed),
//   std::bitset<>::test @ 0x00410DE0 and CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020 (inlined
//   GetInterface for CTCLight, type 0x27), CTCLight::SetActive(bool) @ 0x006412B0, the defs' virtual slot 1.
// Shape: same-TU `auto_inline(off)` stand-ins for GetDef / GetSubDef (as 0x00801A50) keep the thing def in ebx and let
//   VC7.1 home both def pointers and the lookup key in the dead argument slots.
// Layout: retail CTCInventory (engine/CTCInventory.h, STLport 4.6 12-byte vectors): QuickAccessItems +0x148,
//   ContextSensitiveItems +0x154, ContextSensitiveUpdate +0x1D4 (as the landed GetQuickAccessItem 0x00581E33 / OnItemAdded); retail CThing bitset +0x20, interface map +0x44.
#include "fable_compiler.h"
#pragma optimize("s", on)

class CTCBase;
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER   // 0x0040F020 is speed code in Fable.exe
#include "engine/ETCInterfaceType.h"
#include "engine/CVectorMap.h"
#ifdef _MSC_VER
#pragma optimize("s", on)   // below CVectorMap.h: its speed-built LowerBound block ends with optimize("", on)
#endif
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing {
public:
    unsigned char _pad00[0x20];
    std::bitset<274> present;                                  // +0x20 std::bitset of interface types
    CInterfaceMap m_interfaces;                             // +0x44
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (present.test(interfaceType)) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            *ppOut = (T*)((it == map->end() || interfaceType < it->first) ? map->end() : it)->second;
            return true;
        }
        return false;
    }
};
class CTCLight { public:
    void SetActive(bool active);                            // 0x006412B0
};

// Copy fix (PLAN3 S2_FC4, family (c)): HEAD's same-TU stand-in bodies defined ??$GetSubDef@VCLightDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCLightDef@@@@@Z
//   (home 0x0059346A) and ??$GetDef@VCThingBaseDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCThingBaseDef@@@@@Z (home 0x0042AF3C) with fake bytes
//   over made-up LookUpDef / LookUpSubDef callees, both referenced by the graded calls (home-first in catalog order: open copy defects). The def
//   side moves onto the shared engine/CLightDef.h (FABLE_RETAIL_CLIGHTDEF, the inline StatGetTypeName under ..._TYPENAME_INLINE, FableWin.pdb),
//   CThingBaseDef.h and CDefinitionManager.h: the visible noinline GETSUBDEF_BODY and GETDEF_GLOBAL_BODY (REREAD SetDynamicCast) are the real
//   bodies, and this TU's optimize("s", on) gives both instances the homes' size-mode forms.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CLIGHTDEF
#define FABLE_RETAIL_CLIGHTDEF_TYPENAME_INLINE
#include "fable_string.h"
#include "engine/CThingBaseDef.h"
#include "engine/CLightDef.h"
#include "engine/CDefinitionManager.h"
class CGameDefinitionManager : public CDefinitionManager
{
};

template <class T> struct CRetailVector {                   // STLport vector (12 bytes)
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    unsigned long size() const { return _M_finish - _M_start; }
    T& operator[](unsigned long n) const { return _M_start[n]; }
};

class CTCBase
{
public:
    virtual ~CTCBase();
    CThing*       ParentThing;                              // +0x04
protected:
    const CGameDefinitionManager& GetDefinitionManager() const;   // 0x006869D0
};

namespace NInventory {
class CTCInventoryBase : public CTCBase { public:
    long GetNumberOfItemsOfTypeInInventory(long defIndex) const;   // 0x005BDF08 (Ego_r.pdb QBE)
    virtual void RemoveItemFromInventory(long defIndex, long count);   // 0x005BF3C6 (Ego_r.pdb UAE; called qualified)
};
}

class CTCInventory : public NInventory::CTCInventoryBase { public:
    unsigned char _pad008[0x148 - 0x08];
    CRetailVector<long> QuickAccessItems;                          // +0x148
    CRetailVector<long> ContextSensitiveItems;                   // +0x154
    unsigned char _pad160[0x1d4 - 0x160];
    bool          ContextSensitiveUpdate;                             // +0x1D4

    virtual void RemoveItemFromInventory(long defIndex, long count);   // Ego_r.pdb ?RemoveItemFromInventory@CTCInventory@@UAEXJJ@Z
};

void CTCInventory::RemoveItemFromInventory(long defIndex, long count)
{
    NInventory::CTCInventoryBase::RemoveItemFromInventory(defIndex, count);
    bool removed;
    do {
        removed = false;
        for (unsigned long i = 0; i < QuickAccessItems.size(); ++i) {
            if (QuickAccessItems[i] == defIndex && GetNumberOfItemsOfTypeInInventory(defIndex) == 0) {
                QuickAccessItems[i] = 0;
                removed = true;
                ContextSensitiveUpdate = true;
            }
        }
    } while (removed);
    for (unsigned long i = 0; i < ContextSensitiveItems.size(); ++i) {
        if (ContextSensitiveItems[i] == defIndex && GetNumberOfItemsOfTypeInInventory(defIndex) == 0) {
            ContextSensitiveItems[i] = 0;
            ContextSensitiveUpdate = true;
        }
    }
    CDefPointer<const CThingBaseDef> thingDef;
    GetDefinitionManager().GetDef(defIndex, &thingDef);
    CDefPointer<const CLightDef> lightDef;
    if (thingDef->GetSubDef(&lightDef)) {
        CTCLight* light;
        if (ParentThing->GetInterface(&light, 0x27))
            light->SetActive(false);
    }
}
