// Leaf: ??$__insertion_sort@PAU?$pair@JVCTextureLayer@CTCHeroMorph@@@std@@V?$CKeyPairCompareLess@JVCTextureLayer@CTCHeroMorph@@@@@std@@YIXPAU?$pair@JVCTextureLayer@CTCHeroMorph@@@0@0V?$CKeyPairCompareLess@JVCTextureLayer@CTCHeroMorph@@@@@Z
// _global::InsertionSort_00721360(SPair* first, SPair* last, SCompare comp) -- insertion-sort [first, last) of 0x18-byte {key, 3 words, 2 colours} elements by linear insertion of each element
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00721360, length 158 bytes (`ret 4`).
// Identity: the catalog `_Move<...>` label is propagated; the landed callers (SGI `sort` / `__final_insertion_sort`) name this
//   body `__insertion_sort`. Callee: `__linear_insert(first, last, value, comp)` @ 0x00720CB0 (`__fastcall`; its manifest
//   label is propagated too). The element type stays descriptive (key word first, as the CKeyPairCompareLess callers sort).
// Callers: the landed __final_insertion_sort 0x007218E0 (two calls).
// Shape: SGI/STLport `__insertion_sort(first, last, comp)`, `__fastcall` (first in ecx, last in edx, the 4-byte functor on
//   the stack, `ret 4`): an empty range returns at once; for every i in [first + 1, last) the out-of-line
//   `__linear_insert(first, i, *i, comp)` is called with the element passed BY VALUE (STLport supplies `*__i` as `__val`):
//   the functor is pushed, `sub esp,N ; mov eax,esp` reserves the value slot and the copy constructor fills it in place.
//   The two CRGBColour members copy through the landed `Set(other.R, other.G, other.B, other.A)` copy constructor: the
//   argument loads come before the stores, which needs three byte registers (bl/cl/dl) plus a spill byte in the frame
//   (`sub esp,8`), so `first` is spilled too and re-read for the call. Byte-wise member copies give load/store pairs
//   with no spill (tried).
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_OUTOFLINE_CONVERSION
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPH_CTORS
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET_ADDTEXTUREMORPH_PASS26
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSUBDEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CRGBCOLOUR_CURSOR_COPY_INLINE_PASS22
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_COPY_OWNER_PASS26
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"

template void __fastcall std::__insertion_sort(std::pair<long, CTCHeroMorph::CTextureLayer>*, std::pair<long, CTCHeroMorph::CTextureLayer>*, CKeyPairCompareLess<long, CTCHeroMorph::CTextureLayer>);
