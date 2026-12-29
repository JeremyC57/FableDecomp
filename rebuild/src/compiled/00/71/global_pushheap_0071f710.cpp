// std::__push_heap(first, hole, top, value, comparator) on std::pair<long, CTCHeroMorph::CTextureLayer> with CKeyPairCompareLess<long, CTCHeroMorph::CTextureLayer> -- parents that compare less move down, the value goes into the hole
// Leaf: ??$__push_heap@PAU?$pair@JVCTextureLayer@CTCHeroMorph@@@std@@HU12@V?$CKeyPairCompareLess@JVCTextureLayer@CTCHeroMorph@@@@@std@@YIXPAU?$pair@JVCTextureLayer@CTCHeroMorph@@@0@HHU10@V?$CKeyPairCompareLess@JVCTextureLayer@CTCHeroMorph@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0071F710, 145 bytes, `ret 0x20`.  No callees.
// Called by the landed __adjust_heap @ 0x0071FF00 (same instantiation).
// Element (retail, 24 bytes): pair { long first; CTCHeroMorph::CTextureLayer second }.  The key is signed
// (`cmp [parent],ebx ; jge`, value.first loaded once into ebx); every move is the implicit 6-dword
// assignment through ebp, and the final drop stores the six value words.
// Link-time __fastcall (/Gr algorithm TU): first in ecx, hole in edx, then top, the 24-byte pair by
// value and the empty comparator (4 + 0x18 + 4 = 0x20).  Byte twin of 0x00819B10.
// Shape: SGI `__push_heap` (`parent = (hole - 1) / 2; while (hole > top && comp(*(first + parent), value))`).
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ASTAR_PUSHHEAP_PASS23
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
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
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_COPY_OWNER_PASS26
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#define FABLE_RETAIL_CTEXTUREMORPHS_ADD
#define FABLE_RETAIL_CPARTICLEMORPHS_ADD
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CTCHeroMorph.h"
template void __fastcall std::__push_heap(std::pair<long, CTCHeroMorph::CTextureLayer>*, int, int, std::pair<long, CTCHeroMorph::CTextureLayer>, CKeyPairCompareLess<long, CTCHeroMorph::CTextureLayer>);
