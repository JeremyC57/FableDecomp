// CAnimSet::GetMeshAnim(float) const -- the animation state of one set: the single state, or a transition between its first two animations
// Leaf: ?GetMeshAnim@CAnimSet@@QBE?AV?$CIVCountedPointer@VC3DAnimationStateBase@@@@M@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0070C900, 455 bytes, thiscall. Name: Ego_r.pdb and FableWin.pdb, both in animate_thing.obj.
// Unit (account C, 2026-12-26): Option S thin row of 0x0070D940 CAnimateThing::CalcInterpolatedMeshAnim, its only caller, which stands in the same source file in both PDBs
//   and needs the body. That file defines the function; this row has no code of its own.
#include "../src/compiled/00/70/CAnimateThing_CalcInterpolatedMeshAnim_0070d940.cpp"
