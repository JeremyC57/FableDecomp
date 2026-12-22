// std::__uninitialized_copy(const SColouredRecord18* first, const SColouredRecord18* last, SColouredRecord18* result, const __false_type&) -- 24-byte {four words, two CRGBColours} records: words by register, colours through CRGBColour::Set, return the end
// Leaf: ??$__uninitialized_copy@PAU?$pair@JVCTextureLayer@CTCHeroMorph@@@std@@PAU12@@std@@YIPAU?$pair@JVCTextureLayer@CTCHeroMorph@@@0@PAU10@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00720270, length 151 bytes, `ret 8`.
// Element: 24 bytes = four dwords (+0..+0xC) then two CRGBColours (+0x10, +0x14); the colours copy through the inline
// CRGBColour::Set(r, g, b, a) (all four bytes loaded before the stores, one spilled to the `push ecx` word), the
// same shape as CCompositeBlendDesc's copy 0x006CAC20. The record's class is not established (caller 0x00721060,
// a vector range insert; no 24-byte PDB record has colours at +0x10/+0x14): descriptive names.
// Shape: STLport 4.x `__uninitialized_copy(first, last, result, const __false_type&)` from a /Gr TU (`__fastcall`: first
// in ecx, last in edx, result and the empty tag reference on the stack, `ret 8`): `for (; first != last; ++first,
// ++cur) _Construct(&*cur, *first);` -- a bottom-tested loop behind the `first == last` test, the placement new
// null-tests the destination, the advanced result is returned in eax.
// Label correction: the catalog's `_Uninit_copy<_Vector_const_iterator<_Vector_val<unsigned int,allocator<unsigned int> > >,
// unsigned int*,allocator<unsigned int> >` is a Dinkumware name propagated over all 40 rows of this chunk; retail's STL
// is STLport 4.x and the `ret 8`, the element stride and the placement null test name this body.
// B_SH_TATTOO (2026-12-22): renamed to std::__uninitialized_copy<pair<long, CTCHeroMorph::CTextureLayer>*>; the body is the one of engine/CTCHeroMorph.h (FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYER_UNINIT_BODIES), kept by taking its address.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYER_UNINIT_BODIES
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
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CRGBCOLOUR_CURSOR_COPY_INLINE_PASS22
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_COPY_OWNER_PASS26
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_COPY_NOINLINE
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CTHING_HASBASEDEF
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCHeroMorph.h"
#include "engine/CDefinitionManager.h"

typedef std::pair<long, CTCHeroMorph::CTextureLayer> TTextureLayerEntry;
// Taking the address keeps this pick-any copy; the shared header holds the body.
namespace {
TTextureLayerEntry* (__fastcall* ReferenceUninitializedCopy())(TTextureLayerEntry*, TTextureLayerEntry*, TTextureLayerEntry*, const std::__false_type&)
{
    return &std::__uninitialized_copy<TTextureLayerEntry*, TTextureLayerEntry*>;
}
}
