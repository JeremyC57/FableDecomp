// std::vector<std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry>>::_M_allocate_and_copy(unsigned int n, const std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry>* first, const std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry>* last) -- allocate n elements and copy-construct [first, last) into them
// Leaf: ??$_M_allocate_and_copy@PBV?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@@?$vector@V?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@V?$allocator@V?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@@2@@std@@IAEPAV?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@1@IPBV21@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007092B0, 78 bytes, thiscall `ret 0Ch`, returns the new block.
// Identity: called by operator= 0x00709660 of the vector of vectors, with const_pointer sources (STLport 4.6 _vector.c).
// Callees: malloc 0x00BFEA0E (`n ? malloc(n * 0xC) : 0`), the element copy constructor (behind the placement-new null test).
// Shape (family K129, representative 0x00515020): STLport 4.6 `_M_allocate_and_copy` with allocate and __uninitialized_copy
//   expanded; speed TU.
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_LIST
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_CMODIFIERENTRY_VISIBLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#include "fable_string.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"

typedef std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry> TModifierEntries;
extern template std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry>::vector(const TModifierEntries&);   // 0x00708830
template TModifierEntries* std::vector<TModifierEntries>::_M_allocate_and_copy(std::vector<TModifierEntries>::size_type, const TModifierEntries*, const TModifierEntries*);
