// std::__destroy_aux(first, last, __false_type) for CTCAppearanceMorphBase::CMeshMorphSet::CMeshMorphSetParts -- STLport 4.6: destroy each part (its texture morphs, each with its blends)
// Leaf: ??$__destroy_aux@PAVCMeshMorphSetParts@CMeshMorphSet@CTCAppearanceMorphBase@@@std@@YIXPAVCMeshMorphSetParts@CMeshMorphSet@CTCAppearanceMorphBase@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00722130, 442 bytes.
// Callers: 0x00722190 and 0x007221A0 (the _Destroy front ends).
// Callee: free 0x00BFEA14.
#include "rebuild_abi.h"
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_HERO_MODIFIER_DRAW_PASS29   // the bodies of ~vector<CEngineTextureMorph> and its __destroy_aux are seen here
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CArray.h"
#include "engine/CEngineTextureMorph.h"
#include "engine/CTCAppearanceMorphBase.h"
typedef CTCAppearanceMorphBase::CMeshMorphSet::CMeshMorphSetParts TParts;
template void __fastcall std::__destroy_aux<TParts*>(TParts*, TParts*, const std::__false_type&);
