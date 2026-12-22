// std::vector::_M_insert_overflow(pair* position, const pair& x, const __false_type&, unsigned int fill_len, bool atend) -- STLport non-POD growth of the hero-morph texture-layer map's vector<pair<long, CTCHeroMorph::CTextureLayer> >: allocate old + max(old, n), copy the head, place the n copies, copy the tail, free the old block
// Leaf: ?_M_insert_overflow@?$vector@U?$pair@JVCTextureLayer@CTCHeroMorph@@@std@@V?$allocator@U?$pair@JVCTextureLayer@CTCHeroMorph@@@std@@@2@@std@@IAEXPAU?$pair@JVCTextureLayer@CTCHeroMorph@@@2@ABU32@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00721060, length 226 bytes (+ int3 padding), thiscall, `ret 14h`.
// Callers: 0x0071D76B / 0x0071DD05 (CTCHeroMorph::AddCompositeTexture 0x0071DBD0, landed), 0x00721782, and the landed
//   CVectorMap::Add 0x00721A50 (0x00721ABD) -- push_back's growth arm of CVectorMap<long, CTCHeroMorph::CTextureLayer>.
// Callees: malloc @ 0x00BFEA0E (inline allocate: `n != 0 ? malloc(n * 24) : 0`), __uninitialized_copy @ 0x00720270 (landed,
//   twice) and __uninitialized_fill_n @ 0x00720310 (landed; both __fastcall, first/n in ecx/edx), the blend descriptor's
//   copy constructor @ 0x005BA48A (the fill_len == 1 arm's inline pair copy), free @ 0x00BFEA14 (inline _M_clear).
// Label: catalog "std::vector_InsertRangeComplex" is descriptive.
// Element: pair<long, CTCHeroMorph::CTextureLayer {long TextureID; CCompositeBlendDesc Blend;}> (24 bytes, as the landed
//   0x00721A50 / 0x0071DBD0 model it); trivially destructible, so _Destroy is empty and _M_clear is only the free.
// Shape: STLport 4.6 verbatim (as the landed 0x00BEF830): the size by the 0x2AAAAAAB multiply, max by const reference into
//   the `push ecx` local, both __false_type temporaries homed in the atend slot (needs same-TU stand-in bodies of the
//   two helpers, below), _M_clear and _M_set inline.
// B_SH_TATTOO (2026-12-22): compiled from the shared STLport header as an explicit instantiation (name and bytes unchanged); the row-local models the notes above mention are gone.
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
template void std::vector<TTextureLayerEntry>::_M_insert_overflow(TTextureLayerEntry*, const TTextureLayerEntry&,
    const std::__false_type&, unsigned int, bool);
