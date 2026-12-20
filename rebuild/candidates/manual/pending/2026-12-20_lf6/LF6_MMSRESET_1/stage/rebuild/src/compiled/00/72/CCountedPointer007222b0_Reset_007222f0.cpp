// CCountedPointer<CTCAppearanceMorphBase::CMeshMorphSet>::Reset(CTCAppearanceMorphBase::CMeshMorphSet* data) -- drop the current share (destroying the pointee on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VCMeshMorphSet@CTCAppearanceMorphBase@@@@QAEXPAVCMeshMorphSet@CTCAppearanceMorphBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007222F0, oracle length 103 bytes, thiscall `ret 4`.
// Name (LF6 link-first, 2026-12-20): Ego_r.pdb 0x0056CA80 + FableWin.pdb 0x01E4D430
//   ?Reset@?$CCountedPointer@VCMeshMorphSet@CTCAppearanceMorphBase@@@@QAEXPAVCMeshMorphSet@CTCAppearanceMorphBase@@@Z. Was the local count-block
//   stand-in view CCountedPointer_007222b0::Reset(void*) (one of 121 bodies of the generated Reset shape), whose block stored the made-up,
//   unresolved deleter ?Destroy_007222b0@@YIXPAX@Z.
// Form: an explicit instantiation of the shared engine/CCountedPointer.h Reset (the default body), pick-any like every other instance of the
//   template, as the landed 0x00A6E9A0 / 0x00695A00. FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY leaves the stored deleter
//   DeleteData 0x007222B0 (Ego_r.pdb 0x0056CA60 + FableWin.pdb ?DeleteData@?$CCountedPointer@VCMeshMorphSet@CTCAppearanceMorphBase@@@@SIXPAX@Z,
//   the landed row) an external. T is the nested class of engine/CTCAppearanceMorphBase.h (FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET,
//   the define set of the DeleteData row 0x007222B0).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CArray.h"
#include "engine/CEngineTextureMorph.h"
#include "engine/CTCAppearanceMorphBase.h"
#include "engine/CCountedPointer.h"

template void CCountedPointer<CTCAppearanceMorphBase::CMeshMorphSet>::Reset(CTCAppearanceMorphBase::CMeshMorphSet* data);
