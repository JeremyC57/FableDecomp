// std::__copy of pair<C3DBoundingBox, CWaterPatchMesh*> (CEngineWaterRenderer::IceForegroundRenderList; caller 0x00B71FB0).
// Leaf: ??$__copy@PAU?$pair@VC3DBoundingBox@@PAVCWaterPatchMesh@@@std@@PAU12@H@std@@YIPAU?$pair@VC3DBoundingBox@@PAVCWaterPatchMesh@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Naming (R1, 2026-12-24): the self was ?Copy_SElement28_00b7ac20@@YIPAUSElement28@@PAU1@00USRandomAccessIteratorTag@@PAJ@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B7AC20, oracle length 72 bytes.
#include "engine/C3DVector.h"
#include "engine/C3DBoundingBox.h"
class CWaterPatchMesh;
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "stlport/fable_containers.h"
typedef std::pair<C3DBoundingBox, CWaterPatchMesh*> SIcePatchEntry;   // CEngineWaterRenderer::IceForegroundRenderList, 28 bytes
template SIcePatchEntry* __fastcall std::__copy(SIcePatchEntry*, SIcePatchEntry*, SIcePatchEntry*, const std::random_access_iterator_tag&, int*);
