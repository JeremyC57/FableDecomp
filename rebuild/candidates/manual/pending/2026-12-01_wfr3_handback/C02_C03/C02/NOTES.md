# C02 (wfr3 closure pool, porter W3C02): notes

## Result
- 33 units, each with a probed verdict: **7 ported**, 9 held, 17 header_lane, 0 not_naming (VERDICTS.tsv).
- **One land_scripted run dir**, `batches/C02/`: 7 rows, all pool binders.
  - Rows: 0048524c 0065fe69 0092a0c0 009d5200 00a2bc70 00a3ac40 00f283d0.
  - No co-row.
- **Tracker dry run.** A sandbox base and a batch run, both at the same HEAD, with the repo stable across both. The batch's own
  TABLE_CHANGES + HAND_TABLE_CHANGES went in through apply_tables, with the new selves and relabels.
  - **10 moves**, set-equal to EXPECTED_MOVES.tsv (written first: evidence/expected_written_before_run.txt).
  - **0 new splits.**
  - agree_pdb +8 (32863 -> 32871), agree_std +2, split_fixable -7, split_unknown -2, rtti_identified -1.
  - Two CHANGED lines without a status move:
    - 0x00A3AA40: the rewitness.
    - 0x0065FE69: its self moves to the std clear, and it stays split_unknown through 0x00660611's @Helper_660611@4.
  - multi-target stays 21 in apply_table --dry: replace 2, add 1, delete 4, rewitness 1, misses 0.
- **u27 does not close its pool target 0x00A3AA40.** The census found 0x00A3ADD0, outside the pool, still emitting the old pair (HAND
  rewitness, FOLLOWUPS). The binder still lands: it moves its own self 0x00A3AC40 from rtti_identified to agree_pdb.

## Pulled after the first gate pass (re-take for the final 7-row set)
- **0x005CC091 (u31) -> held, NF532-4.**
  - The member port grades RELOCATION_MATCH.
  - But its object gains a 5-byte ??1?$CCountedPointer@VCCreatureActionBase@@@@QAE@XZ pick-any, which pk reads NEQ at 0x0048C5C0.
    That address is a table address (two reloc_bindings lines); this is T3 nf423 line 3166.
  - The self port onto engine/CCreatureAction_UnsheatheItemFromInventory.h was probed twice:
    - SRC_FAIL: the probe lacked the header's opt-ins.
    - DIFFER 39v33: the 6-byte vptr store, which retail's body lacks.
  - Both drafts and the evidence are in drafts/pulled/.
- **0x0069E460 (u32) -> header_lane.**
  - engine/CGameCameraManager.h types the layout, but it declares neither the row's self nor its sibling's, so the row keeps four
    row-local classes that have headers.
  - Its CCountedPointer part grades, but would close nothing: four more landed rows emit ?Destroy_0056c0f0@@YIXPAX@Z.
- **Re-taken for the 7 rows:** pk, link, layout, tracker base + dry, apply_table, callee_abs, T3 scan, and the per-row files.
  - head/payload.json was regenerated with recheck.py; entries are equal to the earlier payload.

## Predecessor's work, re-checked at the current HEAD
- C01 landed after the predecessor's grade (22:43): oracles, catalog and 25 row sources changed.
- No file under rebuild/include is newer, and all orig/ sources and tests are byte-equal to the repo (evidence/orig_cmp.txt). The
  predecessor's vland pair therefore still holds (evidence/vland/, NOTE.txt):
  - the 7 rows are RELOCATION_MATCH / PASS on both sides;
  - strict: 009d5200 improves from HEADER_POLICY to RELOCATION_MATCH, and 0092a0c0 is HEADER_POLICY on both sides.

## Gates (batches/C02/evidence)
- **objcmp** (objcmp/, SUMMARY.txt): every leaf is RAW_EQUAL with relocation offsets equal. The moved relocation is stated per row in
  callee/*_diff.txt. `.drectve` is equal on all 7.
- **Rename-only by object map** (R521-1): 0092a0c0 and 009d5200. Only undefined symbols differ (syms/*_diff.txt). Both took the full
  gates anyway.
- **name_gate**: no row is worse. 4 rows go from FAIL to PASS (0048524c, 009d5200, 00a2bc70, 00f283d0); the other 3 drop from
  5-8 failures to 1-6.
- **purity**: genuine on all 7. No __asm, naked, _emit or volatile.
- **pk_all --leaf**, re-run on each new object at the current HEAD (pk2/, full columns), with the `# leaf` lines checked:
  - no NEQ;
  - every gained copy is EQ (0x00405C10) or NOADDR, with leafref n and reach n.
- **Definer link**: the expected counts were written first (link_C02_expected.txt).
  - Run: HEAD 0 and new 0 duplicates.
  - Planted copy of 009d5200: HEAD 1 and new 1, as expected.
- **Callee absolute check** against the dry-run records: 12 SELF and 3 TABLE. The 4 NOT_BOUND are only the ??_C string literals of
  0x0092A0C0.
- **Old-spelling census** (oldspelling_census.tsv; non-comment source lines over all of rebuild/src/compiled):
  - every TABLE delete or replace token is emitted only by its batch row;
  - ?InternalCompress@CCompressorZlib_Retail@@QAEKPBXKPAXK@Z is still emitted by 0x00A3ADD0, so its line gets a HAND rewitness. A
    census compile (witness501s pre + one, RELOCATION_MATCH) reads the pair at leaf offset 113.
- **R527-1 slot census, sampled (DEBT)**:
  - 0x00996990 is a landed emitter of `??_7CCompressorZlib@@6B@`. It was census-compiled; its slot read holds slot 0 only.
  - The other constructing rows were not compiled.
- **Layout** (laymove r3, layout/): 11 lines, all numeric, 9 SAME_OFFSET.
  - The 2 sizeof DIFF lines are 0x009D5200's stub models moving onto the full retail CBankFile (0x110) and CBankFileAsync (0x164).
  - The retail size is proven by RTTI: CResourceBank sits @356 behind CBankFileAsync in three retail classes.
  - The touched member, DisableAsync, is SAME_OFFSET 0x149. The proof is in layout/NOTE.txt.
- **T3** (T3_SCAN_full.txt): every column, with and without 0x, over the rows, the HEAD and new relocation targets, and the HAND
  witness. T3_PULL.tsv has one line per hit: 17 lines, 6 close and 11 pull_and_restore.
  - Row lines in columns 2 / 3: 2802 (009d5200), 3165 (0065fe69) and 3168 (0048524c).
- **Screens**:
  - land_check screen and results are OK.
  - Holds stops at the coordinator's wfr3 claim. No open claim names a row. The only live locks were mine and are released.
- **Hash lists**: no HEAD row_sha1 appears in any hash-keyed list.

## For the coordinator
- **Apply:**
  - the 7 rows, plus the edited test of 0048524c (batches/C02/tests/);
  - TABLE_CHANGES.tsv (7 lines);
  - HAND_TABLE_CHANGES.tsv (1 rewitness to 00a3add0; the witness column is bare);
  - relabel.tsv (4 catalog relabels: 0048524c, 0065fe69, 00a2bc70 and 00f283d0 leave their stand-in names).
- No header change, so the pre stage grades HEAD as is.
- NAME_FIXES_QUEUE lines 6995 / 6996 / 8169 / 8212 (0x004850F9 / 0x0048524C) are applied by this batch.
- Rulings: u7-u9 and u20 (RULINGS_NEEDED.tsv), carried from the predecessor's held units.
- Operations:
  - No git, rm, sleep or kill was run.
  - One `rmdir` of an empty folder of mine was typed in a compound command. The permission layer refused it, and nothing ran.
  - Every grade ran under timeout 900, one compile job at a time.
