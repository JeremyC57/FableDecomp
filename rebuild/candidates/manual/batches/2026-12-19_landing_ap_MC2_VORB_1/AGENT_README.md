# MC2_VORB_1: libvorbis floor1_inverse1 0x00CA3150

Gated KIT_MC2_VORB_1_GATES_PASS on origin/FullDecomp 0ece2bbda6 (logs/land_check.log): regrade 1/1, pk_all NEQ 0, 0 LNK2005, moves 1 expected 1.

- New row 0x00CA3150 floor1_inverse1: 707 B, RELOCATION_MATCH, test PASS. Leaf `@floor1_inverse1@8`, flags `/TC /Gr`.
- Identity: the Xiph libvorbis 1.0.1 lib/floor1.c floor1_inverse1 body, unchanged.
  - It decodes the floor-1 posts and is reached only through floor1_exportbundle's inverse1 slot (pointer at 0x013AC23C).
  - Its neighbours are the landed floor1_encode 0x00CA2BB0 and floor1_inverse2 0x00CA3420.
  - The text byte-matches on the first compile, using the floor1_encode style: engine/Vorbis.h, and the file statics ilog / render_point as `static __declspec(noinline)` local copies (retail calls 0x00CA1790 / 0x00CA1E00).
- No lib_verify vendor proof line: the lane has no libvorbis vendor tree ($FABLE_THIRDPARTY holds only LZO). The row says so in place of a proof line.
- Tracker: 00ca3150 - -> agree_unverified. The Xiph name is in no PDB name set.

## Landing
- Queue subject: `land: MC2_VORB_1, libvorbis floor1_inverse1 gets its body, 1 row (missing-code kit MC2_VORB_1)`
- Body: `Adds the unchanged libvorbis 1.0.1 floor1.c floor1_inverse1 at 0x00CA3150, RELOCATION_MATCH with a passing test, beside the landed floor1_encode / floor1_inverse2. Move: 00ca3150 - -> agree_unverified (Xiph name, not in the PDB sets).`
