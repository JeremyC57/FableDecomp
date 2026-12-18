// NUISystem::CUILocaleGraphicsDef::operator=(const CUILocaleGraphicsDef& other) -- the locale-graphics def's copy assignment: the parent def part, then the region-name map, the help-screen graphics and the help-ring picture
// Leaf: ??4CUILocaleGraphicsDef@NUISystem@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00462FB1, 51 bytes, thiscall, `ret 4`; size-mode TU (unaligned start, as the landed Copy 0x00462FAC
//   whose whole body is `jmp 0x00462FB1`).
// Identity: Ego_r.pdb + FableWin.pdb ??4CUILocaleGraphicsDef@NUISystem@@QAEAAV01@ABV01@@Z, declared by engine/NUISystem_CUILocaleGraphicsDef.h;
//   the landed Copy row 0x00462FAC (vtable 0x01235344 slot 19) jumps here and references this spelling (missing109: unresolved at the full link).
// Callees: CParentDefClassBase::operator= 0x00431ED0, the STLport _Rb_tree<EWorldMapNameGraphic,..>::operator= 0x00462FE4 (map +0x3C),
//   vector<unsigned long>::operator= 0x0045BC09 (+0x48); HelpRingPic (+0x54) is copied in place.
// Shape: the members in declaration order after the base, as the compiler-generated assignment would; the landed LAddress::operator=
//   0x00841F60 is the precedent for writing the declared assignment out.
#include "fable_compiler.h"
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_MAP
#include "engine/NUISystem_CUILocaleGraphicsDef.h"

NUISystem::CUILocaleGraphicsDef& NUISystem::CUILocaleGraphicsDef::operator=(const CUILocaleGraphicsDef& other)
{
    CParentDefClassBase::operator=(other);
    WorldMapRegionName = other.WorldMapRegionName;
    HelpScreenGraphics = other.HelpScreenGraphics;
    HelpRingPic = other.HelpRingPic;
    return *this;
}
