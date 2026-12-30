// std::__copy(const V* first, const V* last, V* result, const std::random_access_iterator_tag&, int*), V = std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry> -- counted forward assignment, returns the new end
// Leaf: ??$__copy@PBV?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@PAV12@H@std@@YIPAV?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@0@PBV10@0PAV10@ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00709090, 66 bytes.
// Callee: operator= of V 0x00708CA0, declared `extern template`, so it stays a call. The count (last - first) / 12 is computed once.
// __fastcall: first in ecx, last in edx, result, the tag and the null distance pointer on the stack.
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_LIST
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_CMODIFIERENTRY_VISIBLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_C
#include "fable_string.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"

typedef std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry> TModifierEntries;
extern template TModifierEntries& std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry>::operator=(const TModifierEntries&);   // 0x00708CA0
template TModifierEntries* __fastcall std::__copy(const TModifierEntries*, const TModifierEntries*, TModifierEntries*, const std::random_access_iterator_tag&, int*);
