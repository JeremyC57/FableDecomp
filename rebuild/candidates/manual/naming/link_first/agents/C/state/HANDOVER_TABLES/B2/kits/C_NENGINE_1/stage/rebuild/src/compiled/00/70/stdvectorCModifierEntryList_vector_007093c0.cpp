// std::vector<std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry> >::vector(size_type n) -- STLport 4.6 sized constructor: allocate n lists and copy-construct each from an empty one
// Leaf: ??0?$vector@V?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@V?$allocator@V?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@@2@@std@@QAE@I@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007093C0, 117 bytes, `ret 4`, returns this.
// Callees: malloc 0x00BFEA0E, vector<CModifierEntry>::vector(const vector&) 0x00708830.
// Identity: the element copy is 0x00708830; it is the out-of-line instance of what the constructor 0x00706D10 expands with n == 3.
// Shape: the empty temporary is not released: the copy constructor's body is in sight and leaves it alone, so VC7.1 folds the release away.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_VECTOR_COPY_OUTOFLINE   // 0x00708830, called, its body in sight
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_LIST
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_CMODIFIERENTRY_VISIBLE
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#include "fable_string.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"
template std::vector<std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry> >::vector(size_type);
