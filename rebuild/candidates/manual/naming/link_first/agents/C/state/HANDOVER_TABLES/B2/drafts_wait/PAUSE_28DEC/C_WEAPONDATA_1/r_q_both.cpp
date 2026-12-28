// NInventory::CTCInventoryBase::UpdateItemStatsForThing(const CThing& thing) -- refreshes the item stats of the inventory category the thing's inventory-item component belongs to
// Leaf: ?UpdateItemStatsForThing@CTCInventoryBase@NInventory@@IAEXABVCThing@@@Z
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad_0x21[0x23] removed; map pointer made const (the row grades the const LowerBound).
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Grade: RELOCATION_MATCH (retry 10, RTM 3077) -- HasTC + the ternary GetTC model into a zero-initialised local: both arms load the component straight into ecx
// Names (NF95, 2026-11-19, queue q11241): the 0x005D91F0 callee respelled from the made-up GetCategoryIdentifier to the PDB
//   ?GetInventoryCategory@CTCInventoryItem@@QBEJXZ (the landed self row's leaf). A header port (work/005bf414_headerport_differ103v110.cpp)
//   gets every relocation right but differs in register choice (this spilled to [ebp-4] in retail); the row keeps its local models.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BF414, length 110 bytes. Frame-pointer size TU: optimize("s", on).
// Ego_r.pdb: ?UpdateItemStatsForThing@CTCInventoryBase@NInventory@@IAEXABVCThing@@@Z (catalog label "CTCInventoryStats::
// BuildRenownString" is propagated; the body reads CTCInventoryBase's Categories at +0x20).
// Callees: std::bitset::test @ 0x00410DE0, CVectorMap::LowerBound @ 0x004365B0 (the inline CThing::GetInterface for interface
// 0x1A, the inventory-item component), CTCInventoryItem::GetCategoryIdentifier() @ 0x005D91F0 (manifest "CCategory::"),
// find(first, last, ident) over the categories @ 0x005C08D3 (LTCG __fastcall: ecx = first, edx = last, ident pushed),
// NInventory::CCategory::UpdateItemStatsForThing(const CThing&) @ 0x005BF16E.
// Shape: the component local is zeroed first (`and [ebp-8],0`) and its address taken by GetInterface, so the miss path reads
// it back from the frame; the GetInterface key sits in the dead `thing` slot; `this` is spilled to [ebp-4] around the lookup.
// Layout: retail CTCInventoryBase Categories {first,last,end} +0x20 (0x2C-byte CCategory); CThing bitset +0x20, map +0x44.
#include "fable_compiler.h"
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
#pragma optimize("s", on)

#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCATEGORY_ITEMQUERIES
#define FABLE_RETAIL_CCATEGORY_UPDATEITEMSTATSFORTHING
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_IF_CALLED_PASS23
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "engine/CVectorMap.h"
#include "fable_assert.h"
class CThing;
#include "engine/CCategory.h"                                // CCategory, CIsInventoryCategory
#include "stlport/fable_algorithm.h"                         // std::find_if 0x005C08D3, declared only
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing { public:
    unsigned char _pad_0x00[0x20];
    std::bitset<274> m_present;                         // +0x20
    CInterfaceMap m_interfaces;                      // +0x44
    template<class T> FABLE_FORCEINLINE T* GetTC(long wanted)        // the landed 0x00584157 lookup: the entry pick as one ternary, the component read once
    {
        ETCInterfaceType type = (ETCInterfaceType)(wanted);
        const CInterfaceMap* map = &m_interfaces;
        const CInterfaceMap::value_type* it = map->LowerBound(type);
        return (T*)((void*)((it == map->end() || wanted < it->first) ? map->end() : it)->second);
    }
    template<class T> FABLE_FORCEINLINE bool PeekTC(T** out){ if(HasTC(0x1A)){ *out=GetTC<T>(0x1A); return true;} return false; }
    unsigned long HasTC(long wanted) { return m_present.test(wanted); }
};
class CTCInventoryItem { public:                             // interface type 0x1A
    long GetInventoryCategory() const;               // 0x005D91F0 (Ego_r.pdb 0x0055A140 / FableWin.pdb 0x01E010E0)
};

namespace NInventory {
class CTCInventoryBase {
    unsigned char _pad_0x00[0x20];
    std::vector<CCategory> Categories;
protected:
    void UpdateItemStatsForThing(const CThing& thing);
};
}

void NInventory::CTCInventoryBase::UpdateItemStatsForThing(const CThing& thing)
{
CTCInventoryItem* item=0;
CThing& t=const_cast<CThing&>(thing);
if(!(t.PeekTC(&item))) { if(0) GFAssertFailed("a","",__FILE__,__LINE__); }std::vector<CCategory>::iterator it=std::find_if(Categories.begin(), Categories.end(), NInventory::CIsInventoryCategory(item->GetInventoryCategory()));if(!(it!=Categories.end())) { if(0) GFAssertFailed("a","",__FILE__,__LINE__); }it->UpdateItemStatsForThing(thing);}
