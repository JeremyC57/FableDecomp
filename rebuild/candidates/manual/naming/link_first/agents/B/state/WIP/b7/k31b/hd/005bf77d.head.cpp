// CTCInventoryBase::GetResurrectionItemInInventory() -- walk every inventory item; for each whose def has a resurrection sub-def, create its object and return it when it carries interface 0xE1, otherwise poke its interface-0x1A component and go on; null when none
// Leaf: ?GetResurrectionItemInInventory@CTCInventoryBase@NInventory@@QAEPAVCThing@@XZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad21[0x44 - 0x21] removed.
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BF77D, 334 bytes, plain `ret`. Size TU with a frame pointer:
//   `#pragma optimize("s", on)`.
// Callees: CTCInventoryBase::GetAllItems(vector<NInventory::CItem>&) @ 0x005BF482 (landed), CTCBase::GetDefinitions
//   @ 0x006869D0, CDefinitionManager::GetDef<CThingDef> @ 0x0042AF3C, CDefClassBase::GetSubDef<CResurrectionItemDef>
//   @ 0x005C0CFB (landed), CTCInventoryBase::CreateInventoryObject(long) @ 0x005BE8F3, std::bitset<>::test @ 0x00410DE0
//   and CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020 (inlined GetInterface, type 0x1A), the 0x1A
//   component's 0x005D8E50, the CRT free thunk @ 0x00BFEA14 (the item vector's storage), the defs' virtual slot 1.
// Shape: same-TU `auto_inline(off)` stand-ins for GetDef / GetSubDef (as 0x00801A50) keep the thing def in edi, and one
//   for GetAllItems (retail 0x005BF482 is a TU-mate, landed) tells VC7.1 the item vector does not escape, so the element
//   address is formed once per pass and homed; the count is read once before the loop; the def-pointer releases are
//   `__forceinline`; the item vector's destructor frees its storage with free().
// Layout: NInventory::CItem is 8 bytes (def index first); retail CThing bitset +0x20, interface map +0x44.
#include "fable_compiler.h"
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
#pragma optimize("s", on)

extern "C" void __cdecl free(void* block);                 // 0x00BFEA14

class CTCBase;
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#include "engine/CVectorMap.h"
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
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
#include "fable_string.h"
#include "engine/CThingBaseDef.h"
#include "engine/CResurrectionItemDef.h"
#include "engine/CDefinitionManager.h"
class CGameDefinitionManager : public CDefinitionManager
{
};


namespace NInventory {
class CItem { public:
    long DefIndex;                                          // +0x00
    long Count;                                             // +0x04
};
}
struct CItemVector {                                        // STLport vector<NInventory::CItem> (12 bytes)
    NInventory::CItem* _M_start;
    NInventory::CItem* _M_finish;
    NInventory::CItem* _M_end_of_storage;
    CItemVector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) { }
    ~CItemVector()
    {
        if (_M_start)
            free(_M_start);
    }
    unsigned long size() const { return _M_finish - _M_start; }
    NInventory::CItem& operator[](unsigned long n) { return _M_start[n]; }
};

class CTCBase
{
protected:
    const CGameDefinitionManager& GetDefinitionManager() const;   // 0x006869D0
};

namespace NInventory {
class CTCInventoryBase : public CTCBase { public:
    void*         __vftable;                                // +0x00
    CThing*       ParentThing;                              // +0x04 CTCBase

    void GetAllItems(CItemVector& items);                   // 0x005BF482
    CThing* GetResurrectionItemInInventory();
protected:
    CThing* CreateInventoryObject(long defIndex);           // 0x005BE8F3 (Ego_r.pdb IAE)               // Ego_r.pdb ?GetResurrectionItemInInventory@CTCInventoryBase@NInventory@@QAEPAVCThing@@XZ
};
}
using NInventory::CTCInventoryBase;

NInventory::CItem* LookUpItems(const CTCInventoryBase* inventory, unsigned long* count);
#pragma auto_inline(off)
void CTCInventoryBase::GetAllItems(CItemVector& items)
{
    unsigned long count;
    items._M_start = LookUpItems(this, &count);
    items._M_finish = items._M_start + count;
}
#pragma auto_inline(on)

// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x005D8E50 ?ReturnToInventory@CTCInventoryItem@@QAEXXZ (was ?Notify@CTCInterface1A@@QAEXXZ)
class CTCInventoryItem { public: void ReturnToInventory(); };
CThing* CTCInventoryBase::GetResurrectionItemInInventory()
{
    CItemVector items;
    GetAllItems(items);
    unsigned long count = items.size();
    for (unsigned long i = 0; i < count; ++i) {
        NInventory::CItem& item = items[i];
        CDefPointer<const CThingBaseDef> thingDef;
        GetDefinitionManager().GetDef(item.DefIndex, &thingDef);
        CDefPointer<const CResurrectionItemDef> resurrectionDef;
        if (thingDef->GetSubDef(&resurrectionDef)) {
            CThing* object = CreateInventoryObject(item.DefIndex);
            if (object->HasTC(0xe1))
                return object;
            CTCInterface1A* component = 0;
            object->GetInterface(&component, 0x1a);
            reinterpret_cast<CTCInventoryItem*>(component)->ReturnToInventory();
        }
    }
    return 0;
}