// CCountedPointer<C3DSkeletalMorphTarget>::Reset(C3DSkeletalMorphTarget*) -- release the old target, make a new count block for the given one
// Leaf: ?Reset@?$CCountedPointer@VC3DSkeletalMorphTarget@@@@QAEXPAVC3DSkeletalMorphTarget@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006C3AC0, 132 bytes.
// Callers: CSkeletalMorphResourceManager::GetMorphTarget 0x006C3620, PreloadBoneConfigs 0x006C37D0, C3DSkeletalMorph::PeekCombinedMorph 0x00A45260.
// DeleteData 0x006C3A70 is stored in the count block.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
class C3DSkeletalMorphTarget;
template void CCountedPointer<C3DSkeletalMorphTarget>::Reset(C3DSkeletalMorphTarget*);
