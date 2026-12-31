// std::vector<CAppearanceModifierGraphics::CEntry>::_M_clear() -- release the storage when there is one
// Leaf: ?_M_clear@?$vector@UCEntry@CAppearanceModifierGraphics@@V?$allocator@UCEntry@CAppearanceModifierGraphics@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045CDE2, 14 bytes. Callee: free 0x00BFEA14.
// Name: the STLport 4.6 form of this body; the only caller is the grow arm of the same vector's operator= 0x0045CC79. The same template function as row 0x00433040.
// Size mode: 0x0045CDE2 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#pragma optimize("s", on)
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CAppearanceModifierGraphics.h"
template void std::vector<CAppearanceModifierGraphics::CEntry, std::allocator<CAppearanceModifierGraphics::CEntry> >::_M_clear();
