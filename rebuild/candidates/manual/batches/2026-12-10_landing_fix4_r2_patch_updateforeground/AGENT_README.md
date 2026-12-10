# r2_patch_updateforeground (agent FIX4)

One row: 0x00BF4220 CEngineLandscapePatch::UpdateForeground.
- Leaf: `?UpdateForeground@CEngineLandscapePatch@@QAE?AW4LS_LOADING_STATUS@@V?$CCountedPointer@VCBankFileAsyncEntry@@@@@Z`.
- The same symbol is in Ego_r 0x00A38CF0 and FableWin 0x02DF98A0, and it is HEAD's symbol.

## Grades
- HEAD: DIFFER(615v634) non-strict and strict, test PASS. The source was a field-offset model on `candidates/landscape_patch_update_foreground_compiled.h`, with the camera and globals as raw `DAT_` words.
- New: RELOCATION_MATCH non-strict and strict, first real grade (2 compiles; the first one failed on a missing forward declaration). The test passes under tl.sh and in vland (`LANDSCAPE_PATCH_UPDATE_FOREGROUND_TEST PASS`, the catalogued pattern). It runs 9 cases, each twice: once with GEnableSIMD set (the shared SSE kernel) and once with it clear (x87).
- Purity: genuine -> **retail_asm**. This is a tracker move: the row expands the shared `engine/C3DBoundingBoxSSE.h` helper.
  - The row carries `// Retail-asm:` (0x00BF425E..0x00BF4298, the instructions cited) and `// Retail-asm-helper: GF_SSE_BOX_DISTANCE_SQUARED`, as ASM_RULES rule 3 asks.
  - The row has no asm of its own.

## Asm site
| site | retail | form | attempts |
|---|---|---|---|
| C3DBoundingBox::CalcShortestDistanceToPointSquared, GEnableSIMD branch | 0x00BF425E..0x00BF4298 `movss/movhps .. maxps/minps/subps/mulps/shufps/addps/addss` | shared helper GF_SSE_BOX_DISTANCE_SQUARED (FABLE_PORTABLE twin, dual-path test rebuild/tests/portable/test_C3DBoundingBoxSSE.cpp) | the helper's own attempt tables: rebuild/candidates/manual/naming/2026-11-05_asm_helpers_r2/ATTEMPTS_SIMD_HELPERS.tsv and ATTEMPTS_UNIVERSAL.tsv (10 intrinsic + 90 plain C++), batch ATTEMPTS.tsv family SSE_BOX; same kernel and member definition as landed 0x00BF7DF0 / 0x00B46280. No new attempts here. |

## Source
- The member is defined in the row as landed 0x00B46280 does: C3DBoundingBox::CalcShortestDistanceToPointSquared, FABLE_FORCEINLINE, SSE helper else the x87 clamp.
- CEngineLandscapePatch has no header outside `_quarantine/`, so it uses a local Ego_r model under RN-FIX1-1 option (a), like r1 and FIX3 r5.
- CEngineLandscapeMap is also quarantined. The row declares only its member `IsBackgroundAtFullDetailInArea(long,long,long,long) const`.
- LS_LOADING_STATUS is the Ego_r.pdb / FableWin.pdb LF_ENUM: SUCCESS 1, LOADING 2, FAILED 3.
- The body follows FableWin statement order:
  - not needed -> SUCCESS;
  - camera_pos and was_in_foreground_range;
  - squared distance compared with GFSqr(GetSettings().ForegroundFadeEnd);
  - in range: LoadForegroundPatch (FAILED -> DeleteLayerMeshes + water ReleaseBuffers; LOADING returned), then LoadTextures, then IsBackgroundAtFullDetailInArea(MapX, MapY, 16, 16) -> ForegroundCanDraw. When the patch can already draw and has HasForegroundVB, only LoadTextures runs;
  - leaving range: DeleteLayerMeshes if there is file data, water ReleaseBuffers, ClearLoadingPatch (inline DiscardAsyncData), then clear the three bits.
- Verified from retail bytes: TLC calls neither BuildForegroundVertexBuffers (Ego_r / FableWin call it when FileDataSize <= 0) nor DeleteForegroundVertexBuffers. The jle at 0x00BF4398 goes straight to the texture block, and 0x00BF444D skips straight to the water release.
- Inferred: that the vertex-buffer functions are gone from Fable.exe (no manifest label; propagated-label grep only).
- No header change: the grade is the same against the worktree headers alone.

## Tables
- TABLE_CHANGES has 5 adds, all PDB spellings with witness 00bf4220. None of the symbols is in reloc_bindings or in any pending FIX1/2/3 TABLE_CHANGES.
  - LoadForegroundPatch AAE -> 00bf3b60.
  - DeleteLayerMeshes -> 00bf3790.
  - CWaterPatchMesh::ReleaseBuffers -> 00beaa00.
  - LoadTextures AAE -> 00bf4130 (FIX4 r1's symbol).
  - CEngineLandscapeMap::IsBackgroundAtFullDetailInArea -> 00bdc150.
- The grade ran with them applied to a table copy.
- NAME_FIXES has one line: HEAD 0x00BF3B60's leaf is a stand-in. It clears when 3B60 is re-authored.

## Debt
- `candidates/landscape_patch_update_foreground_compiled.h` loses its only includers, the HEAD 00bf4220 row and test, so delete it.

## Landing order
After r1_patch_loadtextures. HEAD 0x00BF4130 still emits the public QAE LoadTextures; the AAE binding added here wants r1's definer. No header dependency.
