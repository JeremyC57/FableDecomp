// Flags: 
// CTCInventoryBase::GetResurrectionItemInInventory() -- walk every inventory item; for each whose def has a resurrection sub-def, create its object and return it when it carries interface 0xE1, otherwise poke its interface-0x1A component and go on; null when none
// Leaf: ?GetResurrectionItemInInventory@CTCInventoryBase@NInventory@@QAEPAVCThing@@XZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad21[0x44 - 0x21] removed.
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BF77D, 334 bytes, plain `ret`. Size TU with a frame pointer:
//   `#pragma optimize("s", on)`.
// Callees: CTCInventoryBase::GetAllItems(vector<pair<long,long> >&) const @ 0x005BF482 (landed), CTCBase::GetDefinitions
//   @ 0x006869D0, CDefinitionManager::GetDef<CThingDef> @ 0x0042AF3C, CDefClassBase::GetSubDef<CResurrectionItemDef>
//   @ 0x005C0CFB (landed), CTCInventoryBase::CreateInventoryObject(long) @ 0x005BE8F3, std::bitset<>::test @ 0x00410DE0
//   and CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020 (inlined GetInterface, type 0x1A), the 0x1A
//   component's 0x005D8E50, the CRT free thunk @ 0x00BFEA14 (the item vector's storage), the defs' virtual slot 1.
// Layout: retail CThing bitset +0x20, interface map +0x44.
// TU: Option S owner: 0x005BF03C CItem::GetItemThings, 0x005BF2C6 CCategory::GetAllItemsInCategory, 0x005BF482 GetAllItems (thin rows) and this row, functions 177 to
//   180 of tc_inventory_base.obj (Ego_r.pdb). The caller only matches when VC7.1 sees that `items` does not escape, so every function that takes it is
//   visible and out of line, down to the vector's push_back and _M_insert_overflow (the PUSHBACK_NOINLINE / OVERFLOW_OUTOFLINE pair, as 0x00596CCE).
#include "fable_compiler.h"
#include "rebuild_abi.h"
#pragma optimize("s", on)

extern "C" void __cdecl free(void* block);                 // 0x00BFEA14

class CTCBase;
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_PAIR_LONG_FILL_N_SPEED_OWNER
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER   // 0x0040F020 is /O2 code
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#include "engine/CVectorMap.h"
#pragma optimize("s", on)                                    // the opt-in above ends in the command line's mode
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing {
public:
    unsigned char _pad00[0x20];
    std::bitset<274> present;                                  // +0x20 std::bitset of interface types
    CInterfaceMap m_interfaces;                             // +0x44
    bool HasTC(long type) { return present.test(type); }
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
struct CTCInterface1A {
};

// Copy fix (PLAN3 S2_FC3, family (c)): HEAD's same-TU stand-in bodies defined ??$GetSubDef@VCResurrectionItemDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCResurrectionItemDef@@@@@Z
//   (home 0x005C0CFB, referenced by the graded call;
//   the home precedes this object in catalog order, so the link keeps the home's copy) and
//   ??$GetDef@VCThingBaseDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCThingBaseDef@@@@@Z (home 0x0042AF3C) with fake bytes over made-up
//   LookUpDef / LookUpSubDef callees. The def side moves onto the shared engine/CResurrectionItemDef.h (VIRTUAL_MODEL; the inline StatGetTypeName under
//   FABLE_RETAIL_CRESURRECTIONITEMDEF_TYPENAME_INLINE, FableWin.pdb), CThingBaseDef.h and CDefinitionManager.h: the visible noinline GETSUBDEF_BODY
//   and GETDEF_GLOBAL_BODY (REREAD SetDynamicCast) are the real bodies, and this TU's optimize("s") gives both instances the homes' size-mode form.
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
#define FABLE_RETAIL_CRESURRECTIONITEMDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CRESURRECTIONITEMDEF_TYPENAME_INLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_CTCINVENTORYBASE_BUILDINGTHING
#define FABLE_RETAIL_CTCINVENTORYBASE_CREATEOBJECT
#define FABLE_RETAIL_CTCINVENTORYBASE_RESURRECTIONITEM
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#include "fable_string.h"
#include "engine/CThingBaseDef.h"
#include "engine/CResurrectionItemDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/NInventory_CTCInventoryBase.h"

#pragma auto_inline(off)
namespace NInventory {
void CItem::GetItemThings(std::vector<std::pair<long, long> >& items) const                      // 0x005BF03C
{
    if (NumberOfItems > 0)
        items.push_back(std::pair<long, long>(ItemType, NumberOfItems));
}

void CCategory::GetAllItemsInCategory(std::vector<std::pair<long, long> >& items) const          // 0x005BF2C6
{
    for (std::vector<CItem>::const_iterator it = ItemsInCategory.begin(); it < ItemsInCategory.end(); ++it) {
        if (!it->IsSlotEmpty())
            it->GetItemThings(items);
    }
}

void CTCInventoryBase::GetAllItems(std::vector<std::pair<long, long> >& items) const             // 0x005BF482
{
    for (std::vector<CCategory>::const_iterator it = Categories.begin(); it != Categories.end(); ++it)
        it->GetAllItemsInCategory(items);
}
}
#pragma auto_inline(on)

// 0x005D8E50 ?ReturnToInventory@CTCInventoryItem@@QAEXXZ through a bodiless declaration, as before.
class CTCInventoryItem { public: void ReturnToInventory(); };
CThing* NInventory::CTCInventoryBase::GetResurrectionItemInInventory()
{
    std::vector<std::pair<long, long> > items;
    GetAllItems(items);
    unsigned long count = items.size();
    for (unsigned long i = 0; i < count; ++i) {
        std::pair<long, long>& item = items[i];
        CDefPointer<const CThingBaseDef> thingDef;
        GetDefinitionManager().CDefinitionManager::GetDef(item.first, &thingDef);
        CDefPointer<const CResurrectionItemDef> resurrectionDef;
        if (thingDef->GetSubDef(&resurrectionDef)) {
            CThing* object = CreateInventoryObject(item.first);
            if (object->HasTC(0xe1))
                return object;
            CTCInterface1A* component = 0;
            object->GetInterface(&component, 0x1a);
            reinterpret_cast<CTCInventoryItem*>(component)->ReturnToInventory();
        }
    }
    return 0;
}
