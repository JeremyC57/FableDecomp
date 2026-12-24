// std::__uninitialized_copy for CMinimapData -- STLport 4.6
// Leaf: ??$__uninitialized_copy@PAVCMinimapData@@PAV1@@std@@YIPAVCMinimapData@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0082CB70, 203 bytes (+5 int3), link-time __fastcall `ret 8` (first in ecx, last in
// Callees: vector<MinimapTheme>(const vector&) @ 0x0082C620, CSurface(const CSurface&) @ 0x009F2D60, CTexture(const
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_C2DEXTENTSI_ORIGINAL_CTOR_BODIES_PASS22
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_MINIMAP_THEME_GRID_PASS31
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_TEXTUREMIPMAP
#include "stlport/fable_containers.h"
#include "engine/CTexture.h"
#include "engine/CSurface.h"
#include "engine/CMinimapData.h"
extern template std::vector<CMinimapData::MinimapTheme>::vector(const std::vector<CMinimapData::MinimapTheme>&);   // 0x0082C620
template CMinimapData* __fastcall std::__uninitialized_copy(CMinimapData*, CMinimapData*, CMinimapData*, const std::__false_type&);
