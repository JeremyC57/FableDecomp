# B-row takeover: the eight open next-50 hand-back rows (2026-12-04, account A)

Account B cannot work, so A took over the eight hand-back rows still reserved for B after the next-50 landing
(owner, 2026-12-04). Codex's delivery for them is in the next-50 Drive bundle (`handoff/proofs/all-selected-primaries`,
`handoff/proposals/*`, `verification/astra-20261203/rank18-complete`). Every row was graded here with this tree's checker,
not Codex's. Per-row grades: `RESULTS.tsv`.

## Landed (5 next-50 rows, plus the rank-18 family)

| rank | address | name | grade (strict) | notes |
| --- | --- | --- | --- | --- |
| 3 | 0x00848020 | CCreatureAction_UseWallMount::PerformAction | RELOCATION_MATCH | commit 82421bfb9a; 0x005D9030 respelt CTCInventoryItem::GetInventoryType (still MATCH) |
| 18 | 0x00903F30 | CScriptGameResourceObjectScriptedThing::FollowPreCalculatedRoute | RELOCATION_MATCH | with its 84-row family, below |
| 7 | 0x00F3E120 | CTriangleStripifier2::FindBestStartVertex | RELOCATION_MATCH | whole original stripifier compiland as the row source |
| 46 | 0x00F3D200 | CTriangleStripifier2::CheckForReshadedVerts | RELOCATION_MATCH | coordinator-reduced source and new fixture |
| 16 | 0x00C590E0 | CSalMixer::GetFrame | MATCH | GameCODA SDK name, second parameter inferred (descriptive line) |

**Rank 18 (scripted-thing action family).** Codex's `rank18.patch` re-registers 84 rows (2 new: 0x00903F30 and
0x009036F0 `GFConvertScriptMoveTypeToAIMoveType`; 82 existing, 42 files renamed to PDB spellings). Preimages matched HEAD
except six shared tables. The ps1 hunks were applied in LF and converted back to CRLF. The three end-of-file table appends
that conflicted were merged by hand with no new duplicate or conflicting line. The `fold_list.tsv` hunk was dropped:
its two 0x0099A300 lines were added this morning. Every header change is behind a new opt-in macro that no landed row
defines. The three unconditional edits are token-equivalent under VC7.1:
- `EScriptAIPriority.h`: same enum under the same condition plus the new macro.
- `EScriptEntityMoveType.h`: `: int` only when `_MSC_VER >= 1700` or C++11.
- `fable_ai_action_enums.h`: includes the existing identical `EMovementType.h`.

So only the 84 rows were re-graded, not the 22,763-row include closure. At HEAD, 82 of them passed non-strict and 4
passed strict. After the patch, all 84 pass both: 9 MATCH and 75 RELOCATION_MATCH. The 58 removed binding lines all
belonged to family callers, and no outside self-symbol line changed. 32 outside callers still bind older stand-in
spellings of family addresses (for example `@BaseOnDie@4` for 0x0099A300). That is a naming follow-up. Measured: the 42
outside callers of relabelled addresses were graded strict at the new HEAD and at a worktree of the commit before it, and
no status changed (23 HEADER_POLICY, 14 LEAF_MISMATCH PASS, 4 RELOCATION_MATCH, 1 RELOC_IDENTITY, both times).

Follow-up fix: five of Codex's fixtures (0x004D0EE0, 0x004D26F0, 0x00718530, 0x00719F00, 0x00719E20) called the row
through a `*volatile` function pointer. ASM_RULES keeps `volatile` out of behaviour tests, so it was removed; all five
still pass strict (4 RELOCATION_MATCH, 1 MATCH). Of the 17 modified fixtures that the screen flagged with fewer check
lines, 14 fold their checks into one condition before the PASS line. The other three (0x00903BC0, 0x00903E20, 0x00904CD0)
include the shared 0x00903F30 fixture, which calls all four movement members over 3,024 cases. Every row that defines one of
the new header macros, or includes a source that does, is one of the 84 re-graded rows. `_MAX_SECTION_SCORE` (0x01301CF4,
the stripifier's file-static score sentinel) is in no PDB name set, so it has a `style` line in `descriptive_names.tsv`. The `__asm__("_Z...")` declarations in the 0x00903F30 fixture are
GCC symbol names under `#ifndef _MSC_VER`, not inline asm.

**Ranks 7 and 46.** Codex's fixture defined a stub `GenerateTriangleListAndStrip` that the compiland also defines
(LNK2005). Removing the stub makes the 18-case fixture pass. The 0x00F3E120 row keeps the whole 843-line compiland,
because its fixture needs the real BuildRings, BuildCacheOptimizedVertexList and CalcSectionScore bodies. That compiland
also re-defines nine stripifier members that are already landed under their own sources. Owner follow-up (same day): seven of
those became include-only rows of this compiland, plus 0x00F3F820 and 0x00F3F890; BuildRings 0x00F3D980 landed the
same way. See `pending/2026-12-04_stripifier_tu/README.md`. 0x00F3D200 has a reduced source (the
compiland prologue plus CheckForReshadedVerts) and a new 320-strip fixture, because Codex's fixture printed only the
0x00F3E120 pattern. `/Gr /d2inlT70` matches the 525 landed `/d2inlT` rows. Both functions end with `ret` followed by
`int3` padding. Codex's one-link-order note, the 282-byte vs 287-byte bool fill helper at 0x004676EF, concerns the
final image, not these rows.

**Rank 16.** Only Codex's `CSalMixer.h` hunk was taken, guarded by the new `FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME`, with one
trailing space removed. The rest of the 46-row mixer proposal stays out.

## Held (3)

| rank | address | blocker |
| --- | --- | --- |
| 44 | 0x009C8C00 | The source needs Codex's 13-stage header stack (274 paths). Measured: with the guarded `NGameText_CDataBank.h` hunk alone it still fails on the 7-argument CDateAndTime constructor, the undefined CBankFileDataTypeCount, CResourceList::SetMaximumMemory and IsReadOnly. The parent waits on the 0x009CB730 weak-external decision, which needs the held final-image checker (`proposals/rank44/FINAL_GATES.md`). |
| 19 | 0x00C72D00 | `CSalOpenALSourceI.inl`, `CSalOpenALVoice.h` and `CCodaSource.h` are not enough: the source also needs CSalOpenAL::GetSourceI and SourceStop, and a conflicting SourceI body, from the 745-file OpenAL integration (C2039 on GetSourceI and SourceStop). The next hunk needed is a broad `CSalOpenAL.h` rewrite that respells an include for every includer. The slice was reverted. |
| 10 | 0x00C52C40 | The primary is the GameCODA CPU-identification core (four SDK C exports and a file-local initializer), inside the held GameCODA lane. |
