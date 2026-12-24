// Leaf: ?AddItemToInventory@CTCInventoryBase@NInventory@@MAE_NAAVCThing@@_N1J1@Z
// NInventory::CTCInventoryBase::AddItemToInventory(CThing& item, bool silent, bool fromShop, long price, bool noTutorials) -- a hero-title item sets the owner's title instead; otherwise the item goes into the category matching its identifier and OnItemAdded is raised; true when added
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Retail 0x005BF654, 297 bytes, `ret 14h`. Frame-pointer size TU: optimize("s", on).
// Callees: CDefClassBase::GetSubDef<CHeroTitleDef>(CDefPointer<const CHeroTitleDef>*) const 0x005B1E5A (on the item's def),
// std::bitset::test 0x00410DE0 + CVectorMap::LowerBound 0x0040F020 (inline GetInterface: the owner's hero component 0x29)
// and the const LowerBound 0x004365B0 (the item's inventory-item component 0x1A), CTCHero::SetTitle(long) 0x006CA400,
// CTCInventoryItem::GetInventoryCategory() const 0x005D91F0, FindCategory(first, last, identifier) 0x005C08D3
// (__fastcall), NInventory::CCategory::AddItem(CThing*, bool, long) 0x005BF5A4, this's slot 84 (+0x150, OnItemAdded(long,
// bool, bool) 0x005BE028), the defs' slot 1 on release.
// Shape: the title sub-def out pointer is a zeroed frame word; the item's def pointer is copied (inline add-ref) for the
// GetSubDef call only, and the bool result is homed in the dead `item` slot's high byte; the title path returns false;
// the inventory-item component pointer starts at 0 (the hit path takes it in ecx, the miss path re-reads the zero);
// both exits release the title sub-def through the pointee's inline Release().
// Layout: ParentThing +0x04, Categories +0x20 (12-byte elements view: first/last); retail CThing PDef +0x70, def index
// word +0x8C.
// ED2 2026-12-23: CThing, the def classes, CTCHero and CTCInventoryItem are the shared headers now. The view of CTCInventoryBase and CCategory below
//   stays local, as before: on engine/NInventory_CTCInventoryBase.h the calls Categories.begin() / end() give `this` another register.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CHEROTITLEDEF
#define FABLE_RETAIL_CHEROTITLEDEF_TYPENAME
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33
#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CTCHERO_TITLE
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_INVENTORYCATEGORY_MEMBER
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CHeroTitleDef.h"
#include "engine/CTCHero.h"
#include "engine/CTCInventoryItem.h"
#include "engine/CDefClassBase_GetSubDef.h"
#pragma optimize("s", on)

namespace NInventory {
class CCategory { public:
    bool AddItem(CThing& thing, bool silent, long price);   // 0x005BF5A4
};
}
namespace NInventory {
class CIsInventoryCategory { public: long Index; CIsInventoryCategory(long i) : Index(i) { } };   // FableWin.pdb predicate class
}
namespace std {
template <class _InputIter, class _Predicate> _InputIter __fastcall find_if(_InputIter, _InputIter, _Predicate);   // 0x005C08D3
}

namespace NInventory {
class CTCInventoryBase { public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
protected:
    // agentNF16: slot 80 (CTCInventoryClothing vtable 0x0124356C slot 80 = 0x005BF654, rtti-vtables.tsv) is this function;
    // Ego_r.pdb ?AddItemToInventory@CTCInventoryBase@NInventory@@MAE_NAAVCThing@@_N1J1@Z (protected virtual, CThing&).
    virtual bool AddItemToInventory(CThing& item, bool silent, bool fromShop, long price, bool noTutorials);
public:
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void OnItemAdded(long itemDefIndex, bool fromShop, bool noTutorials);   // slot 84 (+0x150)
    CThing* ParentThing;                             // +0x04
    unsigned char _pad_0x008[0x20 - 0x08];
    CCategory* m_categoriesFirst;                    // +0x20 Categories
    CCategory* m_categoriesLast;                     // +0x24
};

bool CTCInventoryBase::AddItemToInventory(CThing& item, bool silent, bool fromShop, long price, bool noTutorials)
{
    CDefPointer<const CHeroTitleDef> titleDef;
    if (item.GetPBaseDef()->GetSubDef(&titleDef)) {
        CTCHero* hero;
        if (ParentThing->GetTC(&hero))
            hero->SetTitle(item.GetDefGlobalIndex());
    } else {
        const CTCInventoryItem* inventoryItem = 0;
        item.PeekTC(&inventoryItem);
        CCategory* category = std::find_if(m_categoriesFirst, m_categoriesLast, CIsInventoryCategory(inventoryItem->GetInventoryCategory()));
        if (category->AddItem(item, silent, price)) {
            OnItemAdded(item.GetDefGlobalIndex(), fromShop, noTutorials);
            return true;
        }
    }
    return false;
}
}
