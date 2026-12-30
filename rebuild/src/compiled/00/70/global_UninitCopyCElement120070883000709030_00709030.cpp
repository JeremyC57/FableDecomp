// std::__uninitialized_copy(const V* first, const V* last, V* result, const std::__false_type&), V = std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry> -- copy-construct [first, last) into raw storage, return the new end
// Leaf: ??$__uninitialized_copy@PBV?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@PAV12@@std@@YIPAV?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@0@PBV10@0PAV10@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00709030, 46 bytes.
// Callee: the copy constructor of V 0x00708830, declared `extern template`, so it stays a call. Placement new gives the null test on the destination.
// __fastcall: first in ecx, last in edx, result and the tag on the stack.
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_LIST
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_CMODIFIERENTRY_VISIBLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "fable_string.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"

typedef std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry> TModifierEntries;
extern template std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry>::vector(const TModifierEntries&);   // 0x00708830
template TModifierEntries* __fastcall std::__uninitialized_copy(const TModifierEntries*, const TModifierEntries*, TModifierEntries*, const std::__false_type&);
