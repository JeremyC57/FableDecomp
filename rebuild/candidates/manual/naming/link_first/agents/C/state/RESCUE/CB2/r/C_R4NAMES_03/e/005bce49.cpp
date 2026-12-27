// public: void __thiscall NInventory::CTCInventoryBase::DrawInventoryText(C2DVector, CFontBank const &, CWideString const &, NInventory::ETextLayout, CRGBColour const &, bool)
// Leaf: ?DrawInventoryText@CTCInventoryBase@NInventory@@QAEXVC2DVector@@ABVCFontBank@@ABVCWideString@@W4ETextLayout@2@ABVCRGBColour@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BCE49.
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: this row's object is byte-identical without it (size mode keeps the
//   leaf's frame; T3 nf416 audit).
// Name: as in the PDB name sets; the class is the one of the shared header.
#pragma optimize("s", on)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BCE49, length 91 bytes.
// Callees: GFACoordToVCoord(C2DVector* in, C2DVector* out) @ 0x009E21D0 (`__fastcall`, both the by-value position),
//          CFontBank::GetVStringWidth(const CWideString&) @ 0x0043E4D0 (float),
//          Draw2DText(C2DVector*, CWideString*, CFontBank*, CRGBColour*, float, bool) @ 0x005BCAFE (`__fastcall`).
//          The 0.5f multiplier is the .rdata float @ 0x0122F59C.
// Pragmas: frame-pointer size TU (`optimize("s", on)`).
// Shape: `this` is unused (`ret 1Ch` for the seven argument dwords); the by-value position is converted in place
//        (`lea edx,[ebp+8] ; mov ecx,edx`); the two alignment arms tail-merge their `pos.X -= width` store
//        (`fsubr [ebp+8] ; fstp [ebp+8]`), the centred arm scaling the width by 0.5f first; the 1.0f scale is
//        materialised with `fld1` into a `push ecx` slot.

#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CFONTBANK
#define FABLE_RETAIL_CFONTBANK_VSTRINGWIDTH
#include "engine/C2DVector.h"
#include "engine/CFontBank.h"
#include "engine/NInventory_CTCInventoryBase.h"

void __fastcall GFACoordToVCoord(C2DVector const&, C2DVector&);
void NInventory::CTCInventoryBase::DrawInventoryText(C2DVector position, const CFontBank& font, const CWideString& text,
                                                ETextLayout layout, const CRGBColour& colour, bool shadow)
{
    GFACoordToVCoord(position, position);
    if (layout == NInventory::INVENTORY_TEXT_LAYOUT_CENTRE)
        position.X -= font.GetVStringWidth(text) * 0.5f;
    else if (layout == NInventory::INVENTORY_TEXT_LAYOUT_RIGHT)
        position.X -= font.GetVStringWidth(text);
    NInventory::CTCInventoryBase::Draw2DText(position, text, font, colour, 1.0f, shadow);
}
