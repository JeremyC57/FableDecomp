// void std::__linear_insert<std::pair<EHeroMorphType, CParticleMorphs::CEntry> *, std::pair<EHeroMorphType, CParticleMorphs::CEntry>, CKeyPairCompareLess<EHeroMorphType, CParticleMorphs::CEntry>>(std::pair<EHeroMorphType, CParticleMorphs::CEntry> *, std::pair<EHeroMorphType, CParticleMorphs::CEntry> *
// Leaf: ??$__linear_insert@PAU?$pair@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@std@@U12@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@@@std@@YIXPAU?$pair@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@0@0U10@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0081BE30, 77 bytes.
// 0x28-byte value and the empty comparator on the stack).
// Callees: 0x0081BA10 std::copy_backward(first, last, result) (__fastcall, out of line, `ret 4`; catalogued as the
// propagated `_Copy_backward<pair<unsigned long,C3DDummyObject>*>`), 0x008199F0 std::__unguarded_linear_insert(last,
// val, comp) (__fastcall; catalogued as the propagated `_Copy_impl<CDegradableInfo*>`). Both are referenced only here.
// Identity: the manifest's `CPersistContext_TransferableVector<CReverbEnvironmentEntry>::Resize` is propagated; no code
// references this body (an out-of-line COMDAT of an insertion-sort helper; the 0x28-element sibling of 0x00758E00 / 0x00A33800).
// The record type is not recoverable beyond its size and the signed long key at +0 (`cmp ; jge`), so it is modelled
// as { long key; 36 bytes }.
// Shape: copy_backward stays a call here (it is out of line in this module); `*first = val` is a 10-dword
// `rep movsd` (implicit operator=); the by-value argument copy in the else arm is memberwise -- the key already
// loaded for the compare (`mov [eax],ecx`) then 9 dwords -- so the record has a user copy constructor.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_OUTOFLINE_CONVERSION
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPH_CTORS
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET_ADDTEXTUREMORPH_PASS26
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CRGBCOLOUR_CURSOR_COPY_INLINE_PASS22
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_SORT_COPY_BACKWARD_NOINLINE
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"
typedef std::pair<EHeroMorphType, CParticleMorphs::CEntry> TElement;
namespace std { template <> TElement* __fastcall copy_backward(TElement* first, TElement* last, TElement* result); }
template void __fastcall std::__linear_insert(TElement*, TElement*, TElement, CKeyPairCompareLess<EHeroMorphType, CParticleMorphs::CEntry>);
