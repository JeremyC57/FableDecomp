// std::__linear_insert(CDecalEntry* first, CDecalEntry* last, CDecalEntry val, CDecalEntryLess comp) -- insertion step: a new minimum shifts [first, last) up one slot and lands at first, anything else takes the unguarded linear insert
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BEF2B0, 156 bytes, `ret 20h` (the 28-byte value + the empty comparator).
// Callees: __copy_backward @ 0x00BEE4E0 (landed), vector<CCompositeBlendDesc>::operator= @ 0x006CADE0 and copy
// constructor @ 0x005BB346 (out of line here), __unguarded_linear_insert @ 0x00BEE320 (this chunk), free @ 0x00BFEA14.
// Label: the manifest's "Std_Vector_InsertWithCompare" is descriptive; caller: __insertion_sort @ 0x00BEF640 (this chunk).
// Element: see 0x00BEE320. Shape: STLport 4.6 __linear_insert verbatim (`if (comp(val, *first)) { copy_backward(first,
// last, last + 1); *first = val; } else __unguarded_linear_insert(last, val, comp);`, the implicit pair assignment and
// copy inline); copy_backward's random_access_iterator_tag is homed in the dead comparator slot. Retail keeps the value's
// key words in ebx/ebp from entry: that needs same-TU noinline bodies of the blend vector's copy constructor 0x005BB346 and
// operator= 0x006CADE0 (the value's address only reaches them through &val.second.OverlaidBlends); declared only, the
// value is address-exposed and its key is re-read from the argument slot (164 bytes).
// Leaf: ??$__linear_insert@PAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@U12@V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@std@@YIXPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@0@0U10@V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@Z
// Flags: /Gr
// Form: explicit instantiation of the shared template on the real element type; operator= and the copy constructor of the blend vector are the
//   header bodies of their homes 0x006CADE0 and 0x005BB346, visible as before.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COPY_FORCEINLINE_PASS26
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_COPY_OWNER_PASS26
#define FABLE_RETAIL_STLP_BLEND_VECTOR_COPY_OWNERS_PASS26   // the bodies of 0x005BB346 and 0x005BAA6B
#define FABLE_RETAIL_STLP_BLEND_VECTOR_COPY_NOINLINE
#define FABLE_RETAIL_CENGINETEXTUREDECAL_INLINE_GENERATED_COPY_PASS26
#define FABLE_RETAIL_STLP_DECAL_HEAP                        // pair operator<
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/CEngineTextureDecal.h"
#include "engine/CEngineTextureDecal_STLHelpers.h"
typedef std::pair<std::pair<long, long>, CEngineTextureDecal> TextureDecalEntry;
template void __fastcall std::__linear_insert(TextureDecalEntry*, TextureDecalEntry*, TextureDecalEntry, CKeyPairCompareLess<std::pair<long, long>, CEngineTextureDecal>);
