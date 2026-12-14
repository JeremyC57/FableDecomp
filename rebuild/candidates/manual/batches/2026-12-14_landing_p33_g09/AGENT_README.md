# Pass 33 rows, kit g09: 0x00ADE080 C3DBoundingBox::InitialiseFromOBB through the ASM_RULES asm path (2026-12-14)

Staged and gated; nothing landed. Base: HEAD 7481e9b575 (g05, g06 landed; first gated on ea8141831b with the same result). Gated by `land_check.sh` on a clean worktree at that HEAD (log
`logs/land_check.log`). No script from the Codex package was run; its files were read as evidence only.

Owner ruling (2026-12-14): "Look for evidence and allow the asm header." This kit assembles that evidence and lands the row as
`docs/pipeline/ASM_RULES.md` rule 3.2 asks: a macro-wrapped `__asm` block in the shared header `engine/C3DBoundingBoxOBBSSE.h`, a
`FABLE_PORTABLE` plain-C++ twin, a dual-path test, and the row graded `retail_asm` by `crawl/purity.py`. The row and its tests contain no
`__asm`, `naked` or `_emit`.

## Rows
| Row | Catalog name | Leaf | Source | Extent | Grade (strict) | Purity |
|---|---|---|---|---|---|---|
| 0x00ADE080 | `C3DBoundingBox::InitialiseFromOBB` | `?InitialiseFromOBB@C3DBoundingBox@@QAEXABV1@ABVCMatrix3x4@@@Z` (Ego_r, FableWin, Ego_d) | Codex `rows/00ade080/00ade080.cpp`, re-commented | 2735 B, `ret 8` ends 0x00ADEB2F | RELOCATION_MATCH, test PASS | `retail_asm` |

The manifest already has the row, and its following code (0x00ADEB30, 142 B) is already in `manifest-gaps.tsv`, so there is no BOUNDS or
GAPS line. The catalog length 2880 in UNMATCHED_ROWS / RESERVED was an estimate. The oracle takes the true extent, 2735 B.

## The evidence that the original used inline asm (ASM_RULES rule 2)
The block is the 40 instructions 0x00ADE334..0x00ADE3B5. Each claim below was measured or read here, and the README says where a claim
is someone else's.
1. **The homed operand (retail bytes).** 0x00ADE329 `lea eax,[esp+0B0h]` ; 0x00ADE330 `mov [esp+24h],eax` ; 0x00ADE334
   `mov eax,[esp+24h]`. The diagonal pointer is stored to a frame word and read straight back into the register that still holds it,
   with nothing between. No later instruction reads `[esp+24h]`. VC7.1 spills a C variable and reloads it like this only because an
   `__asm` statement names it (`mov eax, diags`). This is the inline-asm operand shape that the round-2 audit lists as proof
   (`naming/2026-11-05_asm_helpers_r2/README.md`: "C variables stored to the frame and reloaded with no call between: the operands
   of an inline-asm block").
2. **No intrinsic spelling produces it (measured).** `ATTEMPTS.tsv`. The two closest `<xmmintrin.h>` spellings of the whole row (row
   agent `obb/i1.cpp`, `i4.cpp`) were recompiled here with VC7.1 RTM 3077 at the row's flags. Both keep the array address in a register
   and never home it (DIFFER 2745v2735 and 2739v2735). The asm path reproduces the store and reload and matches the row.
3. **The compiler's own record (Ego_r.pdb, read here).** The PDB was repacked to 4 KB blocks (`anniv/repack4k.py`) and read with
   `llvm-pdbutil dump -symbols -modi=1072`. The S_FRAMEPROC of `C3DBoundingBox::InitialiseFromOBB` says `flags = has inline asm | has
   async eh`. The other five functions of `lib_3d_bounding_box.obj` (InitialiseFromSphere, CalculateMatrix, IntersectsSolid,
   BuildFromPoints x2) say only `has async eh`. In `lib_matrix_4x4.obj` (mod 1223) the flag is on exactly the asm routines:
   AlignedSetInterpolate (the landed precedent), AlignedTransformTransposed and AlignedTransformTransposedAssumeW. It is not on
   Transpose, SetInverse or SetInverseOfUniformScaleRotationTranslation.
4. **An independent build (FableWin.exe, read here).** The VC10 debug build (`/Od`: an ebp frame, inline members called out of line)
   holds the same 40 instructions at 0x03313973..0x033139F0, including the homed pointer (0x0331396D `mov [ebp-0D0h],ecx` ; 0x03313973
   `mov eax,[ebp-0D0h]`). Instruction by instruction the block is identical to retail once the frame operands are normalised (39 of 39
   SIMD lines; registers identical). An optimiser does not give one register schedule at `/Od` and `/O2` under two compiler versions.
   Verbatim inline asm does. (Codex reported this too; it was reproduced here from `$S/pdb/debug tlc/FableWin.exe`.)
5. **Plain C++ cannot emit it at all.** VC7.1 has no vectoriser: 210 plain-C++ spellings emit no packed SIMD instruction
   (`naming/2026-11-05_asm_helpers_r2/ATTEMPTS_UNIVERSAL.tsv`).
6. **Attempt budget (rule 4).** Codex recorded 36 plain-C++ spellings (OBB_SHAPES `cpp-*` 27 + OBB_EXTRA `cpp-post-*` 9), 24 intrinsic
   spellings and 24 matrix-order variants. The row agent added 4 intrinsic spellings. All DIFFER; the best is 2739v2735. The failed
   `SHAPES.tsv` rows are not counted. Codex's sizes were not re-measured here, except i1 / i4.

**Residue, not proof.** Register choice (centre in xmm2, minimum in xmm0, maximum in xmm1) and scheduling (both centre copies before
both operations) are listed as the residue of the intrinsic attempts. Rule 2 says such residue never qualifies, so the proof rests on
items 1-5.

**Precedent: same construction as the landed helpers.**
- `engine/CMatrix4x4InterpolateSSE.h` (row 0x00A5CEE0 CMatrix4x4::AlignedSetInterpolate, landed `retail_asm` in the 2026-11-05 asm
  cleanup, "kept, proven" in round 2) is the closest precedent. It has the same realigned frame (`push ebp ; mov ebp,esp ; and
  esp,-16`, 0x00A5CEE0 v 0x00ADE080) and the same `GEnableSIMD` (0x013D2880) guard. Its evidence is a pointer homed to a frame word and
  re-read by the asm (0x00A5CF04 / 0x00A5CF16) on fixed xmm registers. Its intrinsic spelling also missed on registers, and the
  Ego_r flag is the same.
- `engine/C3DBoundingBoxSSE.h` (GF_SSE_BOX_DISTANCE_SQUARED, 7 rows landed `retail_asm` in the same cleanup: 0x00B49810, 0x00B9C500,
  0x00B46280, 0x00B4CED0, 0x00B9C2E0, 0x00B99BB0, 0x00BF7DF0; later also 0x00BF4220 and 0x00BF7BC0) is the sibling AABB block of the
  same class. It uses the same register discipline: `mov reg, <C pointer operand>`, then SIMD on `[reg+disp]`, then a store of the
  result by name (`movss result, xmm2` there, `movaps lower, xmm0` / `movaps upper, xmm1` here). Its homed `this` (0x00B4981A /
  0x00B4981F) is the shape of item 1.
- Difference: the AABB proof also leans on "no `and esp,-16` in a function that reads stack arguments". That part does not carry over,
  because 0x00ADE080 does realign at 0x00ADE083 (its 16-byte-aligned locals need it). This is why 0x00A5CEE0, which realigns too, is
  the precedent cited first.

## What the kit adds
| File | Kind | Notes |
|---|---|---|
| `rebuild/include/engine/C3DBoundingBoxOBBSSE.h` | helper header | `GF_SSE_BOX_INITIALISE_FROM_OBB(center, diags, lower, upper)`: the retail block verbatim as `__asm` statements (helper macros `GF_SSE_OBB_CORNER_PAIR` / `GF_SSE_OBB_ACCUMULATE_PAIR`), `// Retail-asm-helper:` + `// Retail-asm:` evidence citing every block address, Operands / Clobbers / Semantics / Use / Proven lines; `GF_SSE_OBB_ALIGN16` (`__declspec(align(16))` / `__attribute__((aligned(16)))`); the twin `fable_portable::BoxExtentsFromOBBSSE` under `FABLE_PORTABLE` / `FABLE_DUAL_PATH_TEST` |
| `rebuild/tests/portable/test_C3DBoundingBoxOBBSSE.cpp` | dual-path test | 36,864 vectors in three families: Codex's 4096 special vectors (signed zeros, 0.5, -1.5, 1+ulp, 2^23, smallest denormal, plus ±inf added here, one NaN payload), 16,384 random finite bit patterns, 16,384 near-unit vectors whose sums all round. Bit-exact against the eight-corner reference, and in the dual build against the twin |
| `rebuild/src/compiled/00/ad/C3DBoundingBox_InitialiseFromOBB_00ade080.cpp` | row | Codex's text with a new comment block (`// Retail-asm-helper:`, `// Retail-asm:` 0x00ADE330 / 0x00ADE334 + `movaps` / `addps` / `subps` / `minps` / `maxps`), and the row-local alignment macro replaced by the header's `GF_SSE_OBB_ALIGN16`. Code unchanged |
| `rebuild/tests/00/ad/C3DBoundingBox_InitialiseFromOBB_00ade080_test.cpp` | row test | Codex's test (96 box constructions, SSE and x87 arms, in place and not, against an eight-corner reference). The non-MSVC include now names the row's real path |

Twin semantics, as stated in the header: IEEE single per lane under the game's MXCSR (round to nearest even, no FTZ / DAZ). minps(a, b)
= a < b ? a : b and maxps(a, b) = a > b ? a : b, so the second operand wins on equality (signed-zero ties) and on NaN. The one stated
gap: when both operands of a sum are NaN, SSE keeps the first one's payload and the twin leaves that to the compiler. No bounding box
holds two NaN payloads, and the test uses one payload. Mutation check: the test fails with `a <= b` in the twin's minps (33 errors) and
with swapped minps operands (658 errors).

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 1 / 1 RELOCATION_MATCH, test PASS (`logs/vland_strict.log`) |
| Includers of a changed header | none: the header is new and no landed file includes it |
| Purity (`crawl/purity.py`, in-tree includes) | 0x00ADE080 `retail_asm` == PURITY.tsv; no test spells asm |
| Dual-path test (`tools/twin_one.py` = every `portable_twins_check.py` step for this header and test) | 8 steps, 0 failed: vc71-hdr-asm OK, vc71-hdr-portable OK, vc71-asm PASS, vc71-dual PASS, vc71-portable PASS (each 36,864 vectors, 0 errors), gxx-hdr OK, gxx-portable PASS, gxx-m32-compile SKIPPED (no 32-bit glibc headers on this host, as in the whole-tree tool) |
| Byte purity of the files | only the helper header spells `__asm`, and it carries its evidence lines |
| pk_all `--leaf` | EQ 2, NOADDR 19, **NEQ 0** |
| vtgate2 | no vftable in the object |
| Real VC7.1 link | 1 row object + 2 definers (0x00987670 `??0C4DVector@@QAE@XZ`, 0x004038C0 `??_H` iterator) v the definers alone: 0 v 0 lines, **0 new LNK2005 symbols** |
| Tracker | 0 moves == `EXPECTED_MOVES.tsv` (empty); no address gains a spelling |
| Table | no change: the row's relocation pairs (`GEnableSIMD` -> 0x013D2880, 0x00A5CB90, the self via witness 0x00B9DB80) are already in reloc_bindings |
| Booking | UNMATCHED_ROWS -1, UNMATCHED_NOW -1, RESERVED marked 1 |

Last line of a passing run: `P33_G09_GATES_PASS`.

## Notes
- The tracker already has 0x00ADE080 agree_pdb, and `?GEnableSIMD@@3_NA` shares 0x013D2880 with the old `?g_SSEAvailable@@3_NA`
  binding (a split HEAD already has; the row adds no line).
- The row test defines `bool GEnableSIMD` itself and links the subject object, as the landed 0x00BF7BC0 test does.
- `tools/twin_one.py` and `tools/purity_check.py` are kit helpers. The first imports `portable_twins_check.py`'s own runners, because
  that tool has no per-test filter. The coordinator's usual whole-tree `portable_twins_check.py` run picks the new test up unchanged.
