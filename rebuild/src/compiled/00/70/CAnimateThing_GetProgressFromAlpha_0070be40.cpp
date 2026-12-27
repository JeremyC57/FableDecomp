// CAnimateThing::GetProgressFromAlpha(float alpha, float totalAlpha) const -- the fraction alpha / totalAlpha while the total lies in [epsilon, 1 + epsilon], else 1
// Leaf: ?GetProgressFromAlpha@CAnimateThing@@ABEMMM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0070BE40, 58 bytes, thiscall (`this` unused), `ret 8`, result on the FPU stack. Name: Ego_r.pdb and FableWin.pdb (private const), both in animate_thing.obj.
// Unit (account C, 2026-12-26): Option S thin row of 0x0070D940 CAnimateThing::CalcInterpolatedMeshAnim, its only caller (call site 0x0070DB07), which stands in the same source file in both PDBs
//   and has a second use of it expanded. That file defines the function; this row has no code of its own.
#include "../src/compiled/00/70/CAnimateThing_CalcInterpolatedMeshAnim_0070d940.cpp"
