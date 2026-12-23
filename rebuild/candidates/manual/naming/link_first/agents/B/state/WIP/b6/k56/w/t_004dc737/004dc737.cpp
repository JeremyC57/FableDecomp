// CTCStockItem::CTCStockItem(CThing* parent) -- thing-component base, for sale and stealable, not initialised, zero price, empty price-tag primitive handle
// Leaf: ??0CTCStockItem@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCStockItem@@QAE@AAVCThing@@@Z).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DC737, length 62 bytes (size-optimised module: pass-through argument
// push, `and dword ptr [..],0` zero stores).
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800, CBaseClass::CBaseClass @ 0x0099A2D0 (the handle's base).
// Vtables: 0x01240C1C = CTCStockItem, 0x0122F598 = CEnginePrimitiveHandle (rtti-vtables.tsv).
// Layout: Ego_r.pdb CTCStockItem (engine/CTCStockItem.h, 0x1c bytes): ForSale +0x0c, Stealable +0x0d, Initialised +0x0e,
// Price +0x10, PrimHandle +0x14. The header is a flattened POD (`void* __vftable`), unusable as a polymorphic class, so [superseded 2026-11-16: the header's FABLE_RETAIL_CTCBASE branch is polymorphic; see the Ported note]
// the constructor is modelled locally with the header's names and offsets.
// Shape: init list in declaration order; the handle is a member object with an inline constructor whose data pointer is
// itself a CIVCountedPointer member object (its zero follows the handle vtable, as 0x00BFBBC0); under optimize("s")
// both constructors must be `__forceinline` or the handle's is called out of line.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
#include "fable_compiler.h"
// The shared handle in place of a local model without a destructor body: that model left a copy of ~CEnginePrimitiveHandle 0x0041C4A0 here that released nothing.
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
#include "engine/CEnginePrimitiveHandle.h"
#pragma optimize("s", on)
class CThing;

#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy

class CTCStockItem : public CTCBase { public:
    bool                   ForSale;                         // +0x0c
    bool                   Stealable;                       // +0x0d
    bool                   Initialised;                     // +0x0e
    long                   Price;                           // +0x10
    CEnginePrimitiveHandle PrimHandle;                      // +0x14
    CTCStockItem(CThing& parent);
};

CTCStockItem::CTCStockItem(CThing& parent)
    : CTCBase(parent)
    , ForSale(true)
    , Stealable(true)
    , Initialised(false)
    , Price(0)
{
}