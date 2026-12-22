// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
#pragma optimize("s", on)
// CCategory::SelectItemOfType(long) -- finds the stack of the given type, makes its slot the selected one and tells the inventory (virtual slot 33)
// Leaf: ?SelectItemOfType@CCategory@NInventory@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BDEC1, length 71 bytes; size-optimised TU (`push 14h ; pop ecx` divisor, pass-through pushes).
// Callees: find_if instantiation @ 0x005C13E3 (__fastcall, bound-member predicate), CCategory::SetSelectedItemIndex @ 0x005BC479 (landed), CTCInventoryBase virtual slot 33 (+0x84) with (itemType, const tag&).
// Name: Ego_r.pdb and FableWin.pdb, public; 0x005BDFB1 already bound it (was the row-local CCategory_Retail).
// `this` is the shared NInventory::CCategory (engine/CCategory.h, 12-byte vector, INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22).
// Frame-pointer body in the size TU (`optimize("s", on)`): the slot-33 call takes a const reference to an
// empty tag object, which VC homes in the high byte of the argument slot (`lea edx,[ebp+0Bh]`) because
// the tag's user constructor writes nothing.
#include "engine/CItem.h"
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

struct CItem_Methods : CItem {
};
// std::find_if over the item range with std::bind2nd(std::mem_fun_ref(&CItem::IsSameItemTypeAsDefIndex), type),
// the VC6-era Dinkumware front end inlined: mem_fun1_ref_t holds the member pointer, binder2nd copies the
// operation and the bound value (8-byte object with user constructors but no copy constructor, so it is
// pushed dword by dword to the __fastcall algorithm instantiation).
struct SItemMemFun {
    bool (CItem_Methods::*m_pfn)(long);
    explicit SItemMemFun(bool (CItem_Methods::*pfn)(long)) : m_pfn(pfn) { }
};
inline SItemMemFun ItemMemFunRef(bool (CItem_Methods::*pfn)(long)) { return SItemMemFun(pfn); }

struct SItemTypeBinder {
    SItemMemFun m_op;                            // +0x00 &CItem::IsSameItemTypeAsDefIndex (0x005BC450)
    long        m_value;                         // +0x04
    SItemTypeBinder(const SItemMemFun& op, const long& value) : m_op(op), m_value(value) { }
};
inline SItemTypeBinder BindItemType(const SItemMemFun& op, const long& value) { return SItemTypeBinder(op, value); }
CItem_Methods* __fastcall FindItemOfType(CItem_Methods* first, CItem_Methods* last, SItemTypeBinder pred);   // 0x005C13E3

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
    CItem_Methods* found = FindItemOfType(reinterpret_cast<CItem_Methods*>(ItemsInCategory.begin()), reinterpret_cast<CItem_Methods*>(ItemsInCategory.end()),
                                          BindItemType(ItemMemFunRef(reinterpret_cast<bool (CItem_Methods::*)(long)>(&NInventory::CItem::IsSameItemTypeAsDefIndex)), itemType));
    if (found != reinterpret_cast<CItem_Methods*>(ItemsInCategory.end())) {
        SetSelectedItemIndex((long)(found - reinterpret_cast<CItem_Methods*>(ItemsInCategory.begin())));
        reinterpret_cast<CTCInventoryBase_Calls*>(PInventory)->OnItemOfTypeSelected(itemType, SSelectTag());
    }
}
