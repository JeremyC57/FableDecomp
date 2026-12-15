// CAnimateThing::CalcCachedAnims() const -- rebuild the cached current / delayed mesh animations from the animation states, transitions
//   and LOD, and the skeletal morph of the cached blend state.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0070E2A0, 618 bytes (the manifest interval is 640: six int3 and the 5-byte `jmp 0x0070E2A0` at
//   0x0070E510 follow), /O2.
// Text: the Codex pass 33 unit (pending/2026-12-14_codex_pass33_return/rows/005b9641/compatibility/skeletal63/preview/0070e2a0.cpp), read
//   as text (advisor kit r21, 2026-12-15). Codex's 2026-12-15 answer added FABLE_RETAIL_SKELETAL_INLINE_RELEASE_Q2, a FABLE_FORCEINLINE on
//   the two skeletal ReleaseData specialisations, so that this TU's ~CCountedPointer<(const) C3DSkeletalMorph> copies become 44 bytes,
//   matching the table's 2026-12-14 spelling of 0x005BA0CC / 0x005BA0F8 as destructors. Kit r20 shows that spelling was wrong:
//   0x005BA0CC / 0x005BA0F8 are ReleaseData and the destructors are the 5-byte jumps 0x005BA4E5 / 0x005BA4F1. Against the corrected
//   identities this text's copies are already retail's (ReleaseData 44 bytes, destructors 5 bytes; pk_all EQ), so the switch is not
//   used and CCountedPointer.h is not changed. The leaf calls none of the four (retail 0x0070E2A0 expands the release).
//   The FABLE_RETAIL_*SKELETAL_POINTER_*_PASS33 blocks are the header's existing size-mode scaffolding for those copies (this TU is /O2;
//   retail kept the clothing TU's /Os bodies), as the header marks them.
// Option S thin row (advisor kit r21, 2026-12-15; GOTCHAS 2026-11-24 Option S units): the body is in the owner unit
//   CAnimateThing_CalcInterpolatedMeshAnim_0070d940.cpp (0x0070D940, the same retail object: Ego_r.pdb release\animate_thing.obj
//   entries 52 / 53), included below. The pass 33 text instead repeated the owner's body as a row-local `inline`; a real VC7.1 link of
//   that pick-any copy against the owner's strong definition gave a new LNK2005 (kit r21 logs/FIRST_LINK_lnk2005.log). No code of its
//   own; edits go to the owner.
// Leaf: ?CalcCachedAnims@CAnimateThing@@ABEXXZ
// Flags: /O2 /Oy /W3
#include "../src/compiled/00/70/CAnimateThing_CalcInterpolatedMeshAnim_0070d940.cpp"
