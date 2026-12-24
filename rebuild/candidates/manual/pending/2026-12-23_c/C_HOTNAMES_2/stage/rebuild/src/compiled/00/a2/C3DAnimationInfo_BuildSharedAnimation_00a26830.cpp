// C3DAnimationInfo::BuildSharedAnimation() const -- make sure the animation data is loading, take it off the unload list and build its shared animation
// Leaf: ?BuildSharedAnimation@C3DAnimationInfo@@ABEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A26830.
// Identity: Ego_r.pdb ?BuildSharedAnimation@C3DAnimationInfo@@ABEXXZ (private const).
// Callees: CResource::IsLoading / BeginLoading, CResource::RemoveFromResourceList 0x009FC440, C3DAnimationData::BuildSharedAnimation.
// Shape: `if (!IsLoading()) BeginLoading(true); Data->RemoveFromResourceList(); Data->BuildSharedAnimation();`.
// B_HOTNAMES_2 (2026-12-23): the body is in the file of 0x00A26AD0, which expands it; the row is that file. Bytes unchanged.
#include "../src/compiled/00/a2/C3DAnimationInfo_BuildAnimationInstance_00a26ad0.cpp"
