// std::__adjust_heap of CEngineSubPrimitiveRenderer::CSortElement
// Leaf: ??$__adjust_heap@PAVCSortElement@CEngineSubPrimitiveRenderer@@HV12@U?$less@VCSortElement@CEngineSubPrimitiveRenderer@@@std@@@std@@YIXPAVCSortElement@CEngineSubPrimitiveRenderer@@HHV12@U?$less@VCSortElement@CEngineSubPrimitiveRenderer@@@0@@Z
// Flags: /Gr
// Leaf: ??$__adjust_heap@PAVCSortElement@CEngineSubPrimitiveRenderer@@HV12@U?$less@VCSortElement@CEngineSubPrimitiveRenderer@@@std@@@std@@YIXPAVCSortElement@CEngineSubPrimitiveRenderer@@HHV12@U?$less@VCSortElement@CEngineSubPrimitiveRenderer@@@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00b852f0, 98 bytes.
// Body: the shared template (stlport/fable_containers.h); element type of the callers in the same instantiation
#define FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_ADD
#define FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_ADDTYPED
#define FABLE_RETAIL_STLP_DECAL_HEAP
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/CEngineSubPrimitiveRenderer.h"
// FableWin.pdb ??MCSortElement@CEngineSubPrimitiveRenderer@@QBE_NABV01@@Z, inline
inline bool operator<(const CEngineSubPrimitiveRenderer::CSortElement& a, const CEngineSubPrimitiveRenderer::CSortElement& b) { return a.Key < b.Key; }
typedef CEngineSubPrimitiveRenderer::CSortElement SElement;
typedef std::less<CEngineSubPrimitiveRenderer::CSortElement> SCompare;
template void __fastcall std::__adjust_heap(SElement*, int, int, SElement, SCompare);
