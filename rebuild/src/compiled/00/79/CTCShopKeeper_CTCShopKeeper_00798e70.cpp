// CTCShopKeeper::CTCShopKeeper(CThing&) -- constructor: thing-component base, empty customer and shop pointers, three empty previous-customer slots, cleared customer index / shop-occupancy state / graphic / opinion flag, then the customer list emptied
// Leaf: ??0CTCShopKeeper@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the class itself is engine/CTCShopKeeper.h;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCShopKeeper@@QAE@AAVCThing@@@Z).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00798E70, 213 bytes (+ int3 padding), `ret 4`.
// Label correction: the catalog's "CEngineSubPrimitive2DClockSprite::Constructor" is propagated; the vtable stored is
//   0x0126C154 = CTCShopKeeper (rtti-vtables.tsv), and 0x00798E10 is CTCShopKeeper::EmptyCustomerList.
// Callees: CTCBase::CTCBase(CThing&) 0x00686800, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10 / GetPItem
//   0x00A01B50 / SetPItem 0x00A01B90 / ~CBaseIntelligentPointer 0x00A01C10, malloc 0x00BFEA0E, EmptyCustomerList 0x00798E10.
//   Vtables: CIntelligentPointer<CThingCreatureBase> 0x0123E7D8, CIntelligentPointer<CThing> 0x01238C6C.
// Layout (retail; Ego_r.pdb with the 12-byte retail vector): Customer +0xc, Shop +0x14, PreviousCustomers +0x1c,
//   CustomerIndex +0x28, OtherPeopleInShop +0x2c, FrameLastCalcedOtherPeopleInShop +0x30, Graphic +0x34 (CEngineGraphic,
//   14 bytes, 2-byte packed), RepressedOpinions +0x42 (0x44 bytes).
// Shape: PreviousCustomers is the STLport `explicit vector(3)`: _Vector_base zeroes with an _STLP_alloc_proxy end pointer
//   (the `push 18h` between them), the allocation, then uninitialized_fill_n of a T() temporary (built after the allocation)
//   through the intelligent pointer's copy ctor (base ctor, vtable, `SetPItem(other.GetPItem())`), the temporary destroyed
//   by the base dtor (no user dtor on CIntelligentPointer); the scalars are init-list members.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32   // 0x004D6915 as in Fable.exe
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CENGINEGRAPHIC_CTOR
#define FABLE_RETAIL_CTCSHOPKEEPER_CTOR_PASS23
#define FABLE_RETAIL_CTCSHOPKEEPER_ACQUIRE
#define FABLE_RETAIL_CTCSHOPKEEPER_REPRESSED_PASS33
#define FABLE_RETAIL_CTCSHOPKEEPER_VSLOTS
#define FABLE_RETAIL_CTCSHOPKEEPER_VSLOTS_REST
#include "fable_string.h"
#include "engine/CTCShopKeeper.h"

CTCShopKeeper::CTCShopKeeper(CThing& owner)
    : CTCBase(owner), PreviousCustomers(3), CustomerIndex(0), OtherPeopleInShop(false), FrameLastCalcedOtherPeopleInShop(0),
      RepressedOpinions(false)
{
    EmptyCustomerList();
}