// std::vector::operator=(const vector<vector<CModifierEntry> >& x) -- assign the hero's appearance-modifier vector of vectors
// Leaf: ??4?$vector@V?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@V?$allocator@V?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@@2@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00709660, 278 bytes, thiscall `ret 4`, returns this.
// Label correction: catalog "CFeatDef_VectorReassign" -> STLport 4.x
//   vector<vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry> >::operator= (the landed
//   CTCHeroAttachableAppearanceModifiers::Copy 0x00706EC0 assigns AppearanceModifiers through it).
// Callees: _M_allocate_and_copy 0x007092B0, _M_clear 0x00709510, __copy 0x00709090 (each inner vector assigned through
//   its out-of-line operator= 0x00708CA0), _Destroy(first, last) 0x007094D0, __uninitialized_copy 0x00709030.
// Shape: STLport 4.6 `operator=` verbatim: `if (&x != this)`, xlen = x.size(); grow (allocate-and-copy, _M_clear,
//   new start / end of storage), shrink (__copy_ptrs -> __copy with a random_access_iterator_tag and a null distance
//   pointer, then _Destroy of the surplus) or extend (__copy over size() elements, __uninitialized_copy of the rest);
//   `_M_finish = _M_start + xlen` is tail-duplicated into each arm. x._M_finish is cached in x's dead argument slot
//   and the empty tags are homed on that same slot: the tag-taking callees are the visible, out-of-line shared templates of
//   stlport/fable_containers.h (0x00709090, 0x007094D0, 0x00709030), which never touch the tag.
// Inline-budget: noinline (shared-header switches FABLE_STLP_OUTOFLINE_UNINIT_COPY, _STLP_DESTROY_RANGE_NOINLINE) -- 0x00709030 and
//   0x007094D0, each called by this function in Fable.exe; without them it is 283 and 281 bytes long.
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_LIST
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_CMODIFIERENTRY_VISIBLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_DESTROY_RANGE_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#include "fable_string.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"

typedef std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry> TModifierEntries;
extern template std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry>::vector(const TModifierEntries&);   // 0x00708830
extern template TModifierEntries& std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry>::operator=(const TModifierEntries&);   // 0x00708CA0
template std::vector<TModifierEntries>& std::vector<TModifierEntries>::operator=(const std::vector<TModifierEntries>&);
