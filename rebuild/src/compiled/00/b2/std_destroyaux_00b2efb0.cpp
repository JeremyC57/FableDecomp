// std::__destroy_aux<CGraphicFrame*>(first, last, const __false_type&) -- STLport stl/_construct.h: ~CGraphicFrame for each frame of the range, expanded: a shared reference goes, the last one deletes the data
// Leaf: ??$__destroy_aux@PAVCGraphicFrame@@@std@@YIXPAVCGraphicFrame@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B2EFB0, 104 bytes, __fastcall: first in ecx, last in edx, the tag on the stack, `ret 4`. Callers: 0x00B2D98B in CEngineSurfaceCompositionManager::UpdateDiskCacheTexture
//   0x00B2D330 and five more.
// Callees: CGraphicFrameData::Uninitialise 0x009FCBA0, the destroy function of the texture's count block, operator delete 0x00BFE9BC.
// Name: the function of the STLport source for the element CGraphicFrame (the debug build used another library, so no PDB has it). _Destroy of one frame, expanded here, is 0x00B2EEC0.
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#define FABLE_RETAIL_CGRAPHICFRAME_DTOR_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include "engine/CGraphicFrame.h"
#include "stlport/fable_containers.h"
template void __fastcall std::__destroy_aux(CGraphicFrame*, CGraphicFrame*, const std::__false_type&);
