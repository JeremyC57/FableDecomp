// std::vector::_M_allocate_and_copy for CMinimapData::MinimapTheme -- STLport 4.6
// Leaf: ??$_M_allocate_and_copy@PBW4MinimapTheme@CMinimapData@@@?$vector@W4MinimapTheme@CMinimapData@@V?$allocator@W4MinimapTheme@CMinimapData@@@std@@@std@@IAEPAW4MinimapTheme@CMinimapData@@IPBW423@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0082c450, 72 bytes, thiscall, `ret 0Ch`.
// Identity (proven): bound (reloc_bindings) as the non-template ?_M_allocate_and_copy@?$vector@W4MinimapTheme@CMinimapData@@...@QAEPAW4MinimapTheme@CMinimapData@@IPBW434@0@Z; its caller is the landed vector operator= 0x0082C980, which passes const pointers (the member template's FwdIt = const MinimapTheme*).
// Callee: malloc 0x00BFEA0E.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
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
#include "stlport/fable_containers.h"
#include "engine/CTexture.h"
#include "engine/CSurface.h"
#include "engine/CMinimapData.h"
template CMinimapData::MinimapTheme* std::vector<CMinimapData::MinimapTheme>::_M_allocate_and_copy(unsigned int, const CMinimapData::MinimapTheme*, const CMinimapData::MinimapTheme*);
