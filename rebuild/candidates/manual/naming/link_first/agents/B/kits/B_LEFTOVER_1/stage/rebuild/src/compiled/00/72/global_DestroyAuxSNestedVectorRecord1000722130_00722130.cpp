// std::__destroy_aux<CTCAppearanceMorphBase::CMeshMorphSet::CMeshMorphSetParts*>(first, last, const __false_type&) -- STLport 4.6: destroy every 16-byte element of [first, last)
// Leaf: ??$__destroy_aux@PAVCMeshMorphSetParts@CMeshMorphSet@CTCAppearanceMorphBase@@@std@@YIXPAVCMeshMorphSetParts@CMeshMorphSet@CTCAppearanceMorphBase@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00722130, length 85 bytes; __fastcall (first in ecx, last in edx, the empty tag on the stack, `ret 4`).
// Callees: free 0x00BFEA14. Callers: ??_GCMeshMorphSet 0x00722270, its counted pointer's DeleteData 0x007222B0, vector<CMeshMorphSetParts>::_M_insert_overflow 0x00728D10.
// Element: a key followed by a vector<CEngineTextureMorph> at +4 (20-byte records, each with a vector of plain data at +8); its implicit destructor is
//   expanded: the inner storages are freed, then the vector's own.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_HERO_MODIFIER_DRAW_PASS29
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CArray.h"
#include "engine/CEngineTextureMorph.h"
#include "engine/CTCAppearanceMorphBase.h"

typedef CTCAppearanceMorphBase::CMeshMorphSet::CMeshMorphSetParts TMeshParts;
template void __fastcall std::__destroy_aux(TMeshParts*, TMeshParts*, const std::__false_type&);
