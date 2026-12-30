// Leaf: ??$__copy_backward@PAU?$pair@JVCTextureLayer@CTCHeroMorph@@@std@@PAU12@H@std@@YIPAU?$pair@JVCTextureLayer@CTCHeroMorph@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// _global::CopyBackward_SElement24_0071edd0(SElement24*, SElement24*, SElement24*, SRandomAccessIteratorTag, long*) -- SGI __copy_backward over 24-byte POD elements, returns the moved-back result
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0071EDD0, length 95 bytes. No callees.
// SGI-STL `__copy_backward(first, last, result, random_access_iterator_tag, Distance*)`, /Gr TU (__fastcall:
// first in ecx, last in edx, result + the two tag arguments on the stack, `ret 0Ch`). The signed element count
// (last - first) / 24 is computed once with the reciprocal multiply, both pointers step back one element per
// iteration and the 24-byte trivially copyable element is moved as an inline dword block (ebx as the shuttle
// register, edx/edi as the per-element source/destination). The manifest label
// (`_Move_backward<pair<unsigned __int64, CPersistInfo>*>`) is propagated across byte-identical bodies of
// different element sizes, so the element is modelled as an opaque 24-byte record (same shape as the landed
// 0x00ADAB20).
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_SORT_FASTCALL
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
#define FABLE_RETAIL_CSUBDEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CRGBCOLOUR_CURSOR_COPY_INLINE_PASS22
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_COPY_OWNER_PASS26
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"

template std::pair<long, CTCHeroMorph::CTextureLayer>* __fastcall std::__copy_backward(std::pair<long, CTCHeroMorph::CTextureLayer>*, std::pair<long, CTCHeroMorph::CTextureLayer>*, std::pair<long, CTCHeroMorph::CTextureLayer>*, const std::random_access_iterator_tag&, int*);
