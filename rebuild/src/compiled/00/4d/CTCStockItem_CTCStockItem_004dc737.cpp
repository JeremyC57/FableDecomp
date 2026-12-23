// CTCStockItem::CTCStockItem(CThing* parent) -- thing-component base, for sale and stealable, not initialised, zero price, empty price-tag primitive handle
// Leaf: ??0CTCStockItem@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCStockItem@@QAE@AAVCThing@@@Z).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DC737, length 62 bytes (size-optimised module: pass-through argument
// push, `and dword ptr [..],0` zero stores).
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800, CBaseClass::CBaseClass @ 0x0099A2D0 (the handle's base).
// Vtables: 0x01240C1C = CTCStockItem, 0x0122F598 = CEnginePrimitiveHandle (rtti-vtables.tsv).
// Layout: the shared engine/CTCStockItem.h (Ego_r.pdb members, 0x1c bytes; every override of the vftable, which this unit emits): ForSale +0x0c, Stealable +0x0d,
//   Initialised +0x0e, Price +0x10, PrimHandle +0x14.
// Shape: init list in declaration order; the handle is a member object with an inline constructor whose data pointer is
// itself a CIVCountedPointer member object (its zero follows the handle vtable, as 0x00BFBBC0); under optimize("s")
// both constructors must be `__forceinline` or the handle's is called out of line.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSTOCKITEM
#define FABLE_RETAIL_CTCSTOCKITEM_HP31_DECLS
#define FABLE_RETAIL_CTCSTOCKITEM_DRAWPREPARE
#define FABLE_RETAIL_CTCSTOCKITEM_OVERRIDES
#define FABLE_RETAIL_CTCSTOCKITEM_PRIMHANDLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_PROJECTILE_COUNTED_DTOR_PASS30
#define FABLE_RETAIL_PROJECTILE_COUNTED_RELEASE_PASS30
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE
#define FABLE_RETAIL_MORPHING_SPRITE_DRAW_PASS29
#define FABLE_RETAIL_PROJECTILE_HANDLE_SPEED_PASS30
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_FORCEINLINE
#include "engine/CEnginePrimitiveHandle.h"          // before the size pragma: its copies keep the home bytes
#pragma optimize("s", on)
#include "engine/CTCStockItem.h"

CTCStockItem::CTCStockItem(CThing& parent)
    : CTCBase(parent)
    , ForSale(true)
    , Stealable(true)
    , Initialised(false)
    , Price(0)
{
}
