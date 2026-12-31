// std::__linear_insert(CDecalEntry* first, CDecalEntry* last, CDecalEntry val, CDecalEntryLess comp) -- insertion step: a new minimum shifts [first, last) up one slot and lands at first, anything else takes the unguarded linear insert
// Leaf: ??$__linear_insert@PAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@U12@V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@std@@YIXPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@0@0U10@V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BEF2B0, 156 bytes, `ret 20h` (the 28-byte value + the empty comparator).
// Callees: __copy_backward @ 0x00BEE4E0 (landed), vector<CCompositeBlendDesc>::operator= @ 0x006CADE0 and copy
// constructor @ 0x005BB346 (out of line here), __unguarded_linear_insert @ 0x00BEE320 (this chunk), free @ 0x00BFEA14.
// Label: the manifest's "Std_Vector_InsertWithCompare" is descriptive; caller: __insertion_sort @ 0x00BEF640 (this chunk).
// Element: see 0x00BEE320. Shape: STLport 4.6 __linear_insert verbatim (`if (comp(val, *first)) { copy_backward(first,
// last, last + 1); *first = val; } else __unguarded_linear_insert(last, val, comp);`, the implicit pair assignment and
// copy inline); copy_backward's random_access_iterator_tag is homed in the dead comparator slot. Retail keeps the value's
// key words in ebx/ebp from entry: that needs the visible bodies of the blend vector's copy constructor 0x005BB346 and
// operator= 0x006CADE0 (the value's address only reaches them through &val.second.OverlaidBlends); declared only, the
// value is address-exposed and its key is re-read from the argument slot (164 bytes).
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_BLEND_VECTOR_COPY_OWNERS_PASS26
#define FABLE_RETAIL_STLP_BLEND_VECTOR_COPY_CALLED
#include "engine/CEngineTextureDecal_STLHelpers.h"
#include "engine/CVectorMap.h"

typedef std::pair<long, long> CDecalKey;
typedef std::pair<CDecalKey, CEngineTextureDecal> CDecalEntry;   // 0x1c bytes
typedef CKeyPairCompareLess<CDecalKey, CEngineTextureDecal> CDecalEntryLess;

template void std::__linear_insert(CDecalEntry*, CDecalEntry*, CDecalEntry, CDecalEntryLess);
