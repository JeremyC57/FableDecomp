// Leaf: ?SelectItemOfType@CCategory@NInventory@@QAEXJ@Z
// public: void __thiscall NInventory::CCategory::SelectItemOfType(long)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BDEC1.
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CCATEGORY_ITEMQUERIES
#define FABLE_RETAIL_CCATEGORY_SELECTITEMOFTYPE
#define FABLE_RETAIL_CCATEGORY_SETSELECTEDITEMINDEX
#define FABLE_RETAIL_NINVENTORY_CITEM_ISSAMEITEMTYPEASDEFINDEX
#include "engine/NInventory_CTCInventoryBase.h"
#include "stlport/member_binders.h"
namespace std {
template <class _InputIter, class _Predicate>
_InputIter __fastcall find_if(_InputIter first, _InputIter last, _Predicate pred);   // 0x005C13E3
}
struct SSelectTag { SSelectTag() { } };          // empty tag passed by const reference

struct CTCInventoryBase_Calls {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void OnItemOfTypeSelected(long itemType, const SSelectTag& tag);   // slot 33 (+0x84)
};
void NInventory::CCategory::SelectItemOfType(long itemType)
{
    CItem* found = std::find_if(ItemsInCategory.begin(), ItemsInCategory.end(), std::bind2nd(std::mem_fun_ref(&CItem::IsSameItemTypeAsDefIndex), itemType));
    if (found != ItemsInCategory.end()) {
        SetSelectedItemIndex((long)(found - ItemsInCategory.begin()));
        reinterpret_cast<CTCInventoryBase_Calls*>(PInventory)->OnItemOfTypeSelected(itemType, SSelectTag());
    }
}
