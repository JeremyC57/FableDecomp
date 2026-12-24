// std::vector::_M_insert_overflow(CMinimapData* position, const CMinimapData& x, const __false_type&, unsigned int fill_len, bool atend) -- STLport vector growth for the mini-map display's minimap records: allocate old_size + max(old_size, fill_len), copy the head, construct the fill_len copies of x, copy the tail unless inserting at the end, destroy and free the old block, adopt the new one
// Leaf: ?_M_insert_overflow@?$vector@VCMinimapData@@V?$allocator@VCMinimapData@@@std@@@std@@IAEXPAVCMinimapData@@ABV3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0082CD80, 256 bytes, thiscall `ret 14h`.
// Identity: callers CMiniMapDisplay::InitialiseOnRegionLoad 0x0082BA00 (its inline push_back on MinimapList, retail
//   +0x44, Ego_r.pdb vector<CMinimapData>) and the out-of-line push_back 0x0082CEA0. The head/tail copy 0x0082CB70 and
//   the fill 0x0082CC40 are the landed CMinimapData __uninitialized_copy / __uninitialized_fill_n. The catalog's
//   "CEditPrimitiveStats_CreateDynamicTexture" is a propagated label.
// Callees: malloc 0x00BFEA0E, __uninitialized_copy 0x0082CB70 (__fastcall, `ret 8`, head and tail),
//   __uninitialized_fill_n 0x0082CC40, CMinimapData copy ctor 0x0082CAC0, ~CMinimapData 0x00642A60 (catalogued under a
//   propagated CEngineScreenEffectOutlineGlow name), free 0x00BFEA14.
// Layout: CMinimapData is 0x3c bytes in retail (the element stride, 0x88888889 reciprocal with `sar 5`).
// Shape: STLport 4.6 `_M_insert_overflow` verbatim (same source as the CScriptedMapBrushUpdateArea instantiation
//   0x00826450): `(max)` by reference, allocate inline, the copies and the fill out of line (same-TU noinline bodies
//   that never touch the tag), the single _Construct inline (an out-of-line copy-ctor call after the null test),
//   the _Destroy loop calling the out-of-line destructor (VC7.1 parks the old finish on the dead `atend` slot),
//   `if (p) free(p)`, then _M_set.
#define FABLE_RETAIL_C2DEXTENTSI_ORIGINAL_CTOR_BODIES_PASS22
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CMINIMAPDATA_DTOR_DECL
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
template void std::vector<CMinimapData>::_M_insert_overflow(CMinimapData*, const CMinimapData&, const std::__false_type&, unsigned int, bool);
