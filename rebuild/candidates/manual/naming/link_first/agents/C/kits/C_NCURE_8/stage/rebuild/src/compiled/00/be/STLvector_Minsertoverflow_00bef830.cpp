// std::vector::_M_insert_overflow(CDecalEntry* position, const CDecalEntry& x, const __false_type&, unsigned int fill_len, bool atend) -- STLport non-POD growth of the CVectorMap<pair<long, long>, CEngineTextureDecal> entry vector: allocate old + max(old, n), copy the head, place the n copies, copy the tail, destroy and free the old block
// Leaf: ?_M_insert_overflow@?$vector@U?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@V?$allocator@U?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@@2@@std@@IAEXPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@2@ABU32@ABU__false_type@2@I_N@Z
// Flags: /Gr /d2inlT41
// Inline-budget: /d2inlT41 -- the flag of the same unit's landed 0x00BECDE0: the fill_len == 1 placement calls the blend vector copy 0x005BB346, while
// 0x00BEE660 / 0x00BEE710 expand it. Without the flag the row calls the copy constructor of CEngineTextureDecal there (217 bytes instead of 229), and
// the copies of 0x00BEE660 (60 bytes) and 0x00BEE710 (56 bytes) call it too. No control in the source gives both: with noinline on 0x005BB346
// (FABLE_RETAIL_STLP_BLEND_VECTOR_COPY_CALLED) the row is equal, but the copies of 0x00BEE660 and 0x00BEE710 call it as well; with the plain
// STLport text the row and these two copies are equal, but the used copy of 0x005BB346 is speed code (87 bytes); inline_depth does not reach the call.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BEF830, 229 bytes, `__fastcall`, `ret 14h`.
// Callees: malloc @ 0x00BFEA0E (inline allocate), __uninitialized_copy @ 0x00BEE660 (this chunk, twice) and
// __uninitialized_fill_n @ 0x00BEE710 (landed; both the shared STLport bodies), the blend vector's copy constructor @ 0x005BB346
// (the fill_len == 1 arm's inline _Construct), _M_clear @ 0x00BEF580 (out of line).
// Label: the manifest's "CRandomAppearanceMorph_Reallocate" is propagated; callers: the decal map's push_back paths.
// Element: see 0x00BEE320. Shape: STLport 4.x verbatim (as 0x00BEEF90): size by the 0x92492493 multiply, max by const
// reference, the tag temporaries homed in the atend slot, _M_clear out of line, _M_set inline.
// Inline-budget: FABLE_FORCEINLINE on the pair copy, the pair range destroy and its dispatch (_DECAL_PAIR_INLINE, _DECAL_CLEAR_EXPANSION, _DESTROY_DISPATCH_FORCEINLINE) -- as 0x00BECDE0; without them _M_clear 0x00BEF580 is expanded or a wrong copy.
#define FABLE_RETAIL_STLP_BLEND_VECTOR_COPY_OWNERS_PASS26   // vector<CCompositeBlendDesc> copy 0x005BB346, 0x005BAA6B, 0x005BAF28 are size code
#define FABLE_RETAIL_STLP_DECAL_PAIR_INLINE_PASS26
#define FABLE_RETAIL_STLP_DECAL_CLEAR_EXPANSION_PASS26
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#include <new>
#include <stddef.h>
#include "engine/CEngineTextureDecal_STLHelpers.h"
#include "engine/CVectorMap.h"

typedef std::pair<long, long> CDecalKey;
typedef std::pair<CDecalKey, CEngineTextureDecal> CDecalEntry;   // 0x1c bytes

typedef CKeyPairCompareLess<CDecalKey, CEngineTextureDecal> CDecalEntryLess;

template void std::vector<CDecalEntry, std::allocator<CDecalEntry> >::_M_insert_overflow(CDecalEntry*, const CDecalEntry&,
    const std::__false_type&, unsigned int, bool);