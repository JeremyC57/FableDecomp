// CTCShop::GetMaxStock(long item) -- look the item up in the Stock map and return its MaxStock rounded up to a whole unit (0 when the shop has no such item)
// Retail-asm: 0x00772757..0x00772766 `fld [ebp-0Ch] ; fadd [ebp-8] ; fistp dword ptr [ebp+8] ; fild [ebp+8] ; fsub [ebp-4] ; fstp [ebp-10h]` -- the engine's inline-assembly ceiling helper expanded in place (the member copied into the by-value parameter word, 0.5f / 1.0f stored as frame constants, a bare dword fistp into a long homed in the dead `item` argument slot). VC7.1 emits no bare dword fistp from C++ (`(long)x` calls __ftol2, /QIfist gives `fistp qword`, /arch:SSE2 cvttss2si: rasm1 probe family (a)); the fix-up `mov eax,value ; cmp ; jne ; dec dword ptr [ebp+8]` is part of the same block (10 instructions, one jne: rasm1 family (b)), the result read back by C++.
// Helper (2026-11-03 asm twins): the retail inline-asm block is the shared engine/GFFloatToLongCeil.h (two-path: the byte-matching asm, and a FABLE_PORTABLE C++ twin); this row carries no asm of its own.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00772720, 101 bytes (`ret 4`, ebp frame from the inline asm). Twin of 0x007726B0
// (GetStockQuantity, node +0x14).
// Callees: map<long, CShopItem>::find(const long&) @ 0x00777170 (iterator through the hidden pointer, `ret 8`).
// Layout: retail CTCShop Stock (STLport map<long, CShopItem>; head pointer at +0) +0x34; node {key +0x10, CShopItem +0x14}.
// CTCShop::GetMaxStock uses the original const map lookup and rounds its stock cap.
// Leaf: ?GetMaxStock@CTCShop@@QBEJJ@Z
// Retail: 0x00772720, 101 bytes.
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSHOP
#define FABLE_RETAIL_CTCSHOP_STOCKQUERIES
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_TEMPLATE_NOINLINE
#define FABLE_RETAIL_QUADRIC_INDEX_LOOKUP_PASS32
#include "engine/CTCShop.h"
#include "engine/GFFloatToLongCeil.h"

long CTCShop::GetMaxStock(long item) const
{
    std::map<long, CShopItem>::const_iterator stock = Stock.find(item);
    if (stock != Stock.end())
        return GFFloatToLongCeil(stock->second.MaxStock);
    return 0;
}
