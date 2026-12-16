// CMinimapData::CMinimapData(const CMinimapData&) -- the compiler-generated copy constructor: MinimapExtents (two words), MinimapThemeList
// (vector<CMinimapData::MinimapTheme> copy @ 0x0082C620), MinimapSurface (CSurface copy @ 0x009F2D60), MinimapTexture (CTexture copy
// @ 0x009F9D00), MaxMinimapThemeColours, ColourMinimapTheme (vector<CRGBColour> copy @ 0x0082C8A0); returns this.
// Leaf: ??0CMinimapData@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0082CAC0, length 79 bytes.
// Identity (PLAN3 kit N1_K6P; K04-K06 group O): Ego_r.pdb and FableWin.pdb both list CMinimapData(const CMinimapData&) as "public
//   compiler-generated" (FableWin debug mini_map_display.obj proc 171, 165 B). The field offsets decide it against the old name
//   CEditPrimitiveStats (Ego_r 88 B: six words, three CArray<CCharString>, a map; its copy ctor is Ego_r 0x00887F10, 97 B): retail copies
//   two words, then calls the vector<CMinimapData::MinimapTheme> copy at +0x08, CSurface at +0x14, CTexture at +0x24, copies +0x2C and
//   calls the vector<CRGBColour> copy at +0x30 -- exactly CMinimapData with 12-byte STLport vectors (Ego_r's 16-byte Dinkumware vectors
//   put CSurface at +0x18). The callees' own selves name the two vector instances.
// Shape: the implicit copy constructor of engine/CMinimapData.h, emitted out of line as a pick-any COMDAT (retail's home is pick-any:
//   no user-written body). Scaffolding: the explicit std::_Construct<CMinimapData> instantiation makes the TU emit it. The member copy
//   constructors stay out of line: FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY (vector) and FABLE_RETAIL_CSURFACE_TEXTUREMIPMAP (the CSurface
//   copy ctor declaration, 0x009F2D60); CTexture.h declares its copy ctor under FABLE_RETAIL_CTEXTURE.
#define FABLE_RETAIL_MINIMAP_THEME_GRID_PASS31
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_TEXTUREMIPMAP
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CTexture.h"
#include "engine/CSurface.h"
#include "engine/CMinimapData.h"
// Fidelity: scaffolding, not retail: this explicit instantiation only makes the TU emit the implicit CMinimapData copy constructor
//   (retail emits it from the unit that uses it; exit: 0x0082CAC0 becomes a thin row of that unit once 0x0082CEA0 or 0x0082CD80 is ported).
template void std::_Construct<CMinimapData, CMinimapData>(CMinimapData*, const CMinimapData&);
