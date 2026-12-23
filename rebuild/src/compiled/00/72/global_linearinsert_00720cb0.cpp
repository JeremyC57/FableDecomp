// _global::__linear_insert(SKeyedRecord* first, SKeyedRecord* last, SKeyedRecord value, SKeyLess comp) -- SGI insertion-sort step: if `value` sorts before the first element, shift [first, last) up one slot and put it first, otherwise sink it from `last` with __unguarded_linear_insert
// Leaf: ??$__linear_insert@PAU?$pair@JVCTextureLayer@CTCHeroMorph@@@std@@U12@V?$CKeyPairCompareLess@JVCTextureLayer@CTCHeroMorph@@@@@std@@YIXPAU?$pair@JVCTextureLayer@CTCHeroMorph@@@0@0U10@V?$CKeyPairCompareLess@JVCTextureLayer@CTCHeroMorph@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00720CB0, length 121 bytes (`ret 1Ch`: the 24-byte value and the comparator on
// the stack; first/last in ecx/edx -- the SGI algorithm TUs are /Gr).
// Label correction: the manifest's "CDateAndTime::CDateAndTime" is propagated over byte-identical skeletons and wrong.
// Callees: __copy_backward(first, last, result, random_access_iterator_tag, Distance*) @ 0x0071EDD0 (manifest
// "_Move_backward<pair<unsigned __int64, CPersistInfo>*>" is propagated), __unguarded_linear_insert(last, value, comp)
// @ 0x0071F5E0 (`ret 1Ch`, 24-byte records keyed by their first long), the record's 16-byte tail copy constructor
// @ 0x005BA48A (manifest "CCompositeBlendDesc::CCompositeBlendDesc" is propagated across byte-identical bodies).
// Element: 24 bytes {long key; long value; a 16-byte tail with a user copy constructor}; the comparator is an empty
// functor comparing the signed keys (`cmp ebx,[esi] ; jge`).
// Shape: the copy_backward front end is inlined: its empty iterator tag is a const-ref temporary homed in the dead
// comparator slot (`lea eax,[esp+2Ch] ; push eax`) with a null Distance*; the record's implicit assignment copies the six
// words from the argument slots; on the other branch the by-value record is rebuilt in the argument area (key and value
// words, then the tail's out-of-line copy constructor) after the comparator is pushed.
// The tail's copy constructor gets a same-TU `auto_inline(off)` stand-in body that writes only *this. VC7.1 then knows
//   value.first survives it and reads the key once into ebx, as retail (an extern declaration re-reads the argument slot).
// B_SH_MORPHS (2026-12-22): the row-local models the notes above mention are replaced by the shared headers; renamed to its std:: instance; 0x005BA48A is the shared CCompositeBlendDesc copy constructor, equal to its home.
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
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_COPY_NOINLINE
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"
typedef std::pair<long, CTCHeroMorph::CTextureLayer> TLayer;
typedef CKeyPairCompareLess<long, CTCHeroMorph::CTextureLayer> TLess;
template void __fastcall std::__linear_insert<TLayer*, TLayer, TLess>(TLayer*, TLayer*, TLayer, TLess);
