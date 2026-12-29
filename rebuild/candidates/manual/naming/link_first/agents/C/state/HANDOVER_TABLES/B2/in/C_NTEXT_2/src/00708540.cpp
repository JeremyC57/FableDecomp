// std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry>::_M_allocate_and_copy(size_type n, const_iterator first, const_iterator last) -- STLport 4.6: new storage with a copy of the range
// Leaf: ??$_M_allocate_and_copy@PBVCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@IAEPAVCModifierEntry@CTCHeroAttachableAppearanceModifiers@@IPBV23@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00708540.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_CMODIFIERENTRY_VISIBLE
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"
typedef CTCHeroAttachableAppearanceModifiers::CModifierEntry Entry;
template Entry* std::vector<Entry>::_M_allocate_and_copy(unsigned int, const Entry*, const Entry*);
