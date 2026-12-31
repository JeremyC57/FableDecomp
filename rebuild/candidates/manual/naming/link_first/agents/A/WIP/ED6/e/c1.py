import sys; sys.path.insert(0,'.')
from hd import new,hd; from ed import ed
import os
S='w/06'
new(S,'0045cc79','''// std::vector<CAppearanceModifierGraphics::CEntry>::operator=(const vector& __x) -- assign the array of graphic entries
// Leaf: ??4?$vector@UCEntry@CAppearanceModifierGraphics@@V?$allocator@UCEntry@CAppearanceModifierGraphics@@@std@@@std@@QAEAAV01@ABV01@@Z
// Flags: /O1 /Oy-
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045CC79.
// Name: STLport 4.6 _vector.c operator=. CAppearanceModifierDef::operator= 0x0045CC04 calls it for `MorphGraphics = other.MorphGraphics`; the
//   compiler-generated CAppearanceModifierGraphics::operator= around it is expanded there (as every other CArray member of a definition class).
// Callees: vector<CEntry>::_M_allocate_and_copy 0x0045CD9B, vector<CEntry>::_M_clear 0x0045CDE2.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_COPY_SIZE_FORCEINLINE
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#include "stlport/fable_containers.h"
#include "engine/CAppearanceModifierGraphics.h"
typedef CAppearanceModifierGraphics::CEntry CGraphicEntry;
namespace std {
template<> void vector<CGraphicEntry>::_M_clear();           // 0x0045CDE2, called out of line
template vector<CGraphicEntry>& vector<CGraphicEntry>::operator=(const vector<CGraphicEntry>&);
}
''')
# the switch FABLE_RETAIL_APPEARANCE_MODIFIER_ASSIGN (one reader, 0x0045CC04) no longer declares CAppearanceModifierGraphics::operator=: the compiler writes it
hd(S,'engine/CAppearanceModifierGraphics.h',('''#ifdef FABLE_RETAIL_APPEARANCE_MODIFIER_ASSIGN
    CAppearanceModifierGraphics& operator=(const CAppearanceModifierGraphics&);
#endif
''',''),base='head')
