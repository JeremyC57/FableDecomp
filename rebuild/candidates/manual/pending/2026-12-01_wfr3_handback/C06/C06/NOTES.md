# C06 (wfr3 naming porter, lock owner W3C06): notes

Pool: 28 units (`pools/C06.tsv`). Verdicts in `VERDICTS.tsv`: 16 ported, 5 header_lane, 7 held, 0 not_naming.
Run dir: `batches/C06/` has 18 binder rows: the 16 ported units, plus the second binder of u8 (0x0042A33F) and of u28 (0x0085CA40).

## Ready rows (18)
004294d1 0042a33f 0077d3d0 007a6740 007c78c0 007dfee0 007e1570 007e2450 007e36a0 007fde70 008100a0 00850670 0085ca40 0088ea20
008f0570 00954130 0099b720 00a69550

Shared units (`UNITS.tsv`). Each pair closes one target only if both rows land:
- 004294d1 + 0042a33f close 0x0052E5D0.
- 00850670 + 0085ca40 close 0x00850530.

## Gates (batch run 2, every row)
- **vland:** HEAD 18/18 and new 18/18 RELOCATION_MATCH / PASS (`work/vland_C06{h,n}.log`).
- **Strict r449d:** not worse on every row (`evidence/strict_r449d.tsv`).
  - 007e36a0 and 00a69550 go from HEADER_POLICY to PASS.
  - The 8 rows that stay HEADER_POLICY on both sides all have fewer warnings in new.
- **Leaves:** every leaf RAW_EQUAL with equal relocation offsets (`evidence/SUMMARY.txt`, `objcmp/`).
- **name_gate:** better on every row. 0088ea20, 0099b720 and 00a69550 now PASS.
- **.drectve:**
  - 9 rows equal.
  - 9 rows gain one compiler `/alternatename` line each: the 8 GetSubDef rows and 007e36a0 (Transfer<CDefString>).
  - All 9 meet NF531-1: the left side is the PDB member template declared only in the shared header; table and src hits on the right side are 0; no 'drectve unit' T3 line names the row or the target (`evidence/drectve_nf531.txt`).
- **pk_all:** neq_new = 0 on every row. Every gained copy is EQ or NOADDR n/n (`evidence/pk_gained.tsv`, run 2: 5 EQ, 24 NOADDR pick-any, plus 00a69550's TU-unique strong harness ?ReferenceUnswizzle@?A0x...@@). For example:
  - CDefPointer<const CTurncoatDef> copies EQ at 0x007C7F80 / 0x007C7F50;
  - CDefPointer<const CTeleporterDef> copies EQ at 0x007E0490 / 0x007E0460;
  - ??0CDefString EQ at 0x0042D9D0.
  - u13 first emitted a leaf-referenced NEQ `_M_insert_overflow` at 0x008F0450. FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY fixes it, as in the landed 0x0075F980.
- **Layout (laymove r3):** 38 lines, 36 SAME_OFFSET, 2 DIFF. Both DIFF lines are u8's stand-in owner sizeofs (4 / 1 -> 36). Proof is in `evidence/layout/DIFF_PROOF.txt`.
- **Purity:** genuine on all 37 sources (HEAD, new, test).
- **Hash-keyed lists:** 0 hits for every HEAD sha1.
- **Old-spelling census** (`evidence/oldspelling_census.tsv`):
  - Source: every old token appears in code only in its own batch row or in self-contained tests.
  - Objects: the two generic ones were compiled across every landed source that names them. `?UnassignString@CWideString@@AAEXXZ` (17 sources) is emitted only by 0099b720, and `?SetCutscenePauseBehaviour@CThing_Retail@@QAEXJ@Z` (37 sources) only by 0088ea20.
  - The census found 0x0085CA40, which also emitted `?DiscardAsyncData_00850530@@...` (untabled). It was ported with u28.
- **Table:** TABLE_CHANGES has 8 deletes (NF517 duplicates) and 10 replaces (the new pair untabled before).
  - `apply_table --dry`: 0 misses; multi-target 21 -> 21.
  - HAND_TABLE_CHANGES is header only.
  - Re-derive: `evidence/rederive.tsv`.
- **Definer link** (`evidence/link_C06_expected.txt` states the counts before each run):
  - Run 1 (`evidence/link_run1/`): C06 0/0, plant 1/1, but C06ctl new = 1. That was LNK2005 between the landed 0x00A68910's pick-any `?Unswizzle@CVolumeTexture@@` copy and u9's regular definition.
  - u9 was reworked: inline definition plus the landed 0x0075F980 member-address harness. The chain was then re-run on all 18 rows.
  - Run 2: C06 0/0; C06plant (on 0088ea20) 1/1 as stated; C06ctl 0/0.
  - Run 3, C06ctl2: each set plus the 5 landed definers of gained pick-any names (0x007C7F50, 0x007C7F80, 0x007E0460, 0x007E0490, 0x007E24D0).
    - The gained names give no duplicate on either side.
    - It also exposed a pre-existing clash, HEAD 1 / new 1 on ??0CTCFishingRod@@QAE@AAVCThing@@@Z: the landed 0x007E24D0 defines 0x007E2450's constructor as its emission harness.
    - The stated 0 / 0 did not foresee it. The batch neither creates nor changes it (0 new duplicates). DEBT C06-D8, RULINGS_NEEDED C06-R5, FOLLOWUP C06-F8.
- **vland grade lines:** `evidence/vland/`.
- **Tracker:** one dry run, base then new in one session, both REPO_STABLE with the same stamp (`evidence/trk_counts.txt`, `trkdiff_C06.txt`).
  - 16 SPLIT_CLOSED, all to agree_pdb as predicted.
  - 1 SPLIT_NARROWED: 0x008F0450, 3 -> 2 spellings, as predicted.
  - 3 CHANGED: 008f0570 and 00a69550 standin -> agree_pdb as predicted, plus 009fcd40 standin -> agree_unverified, NOT predicted (see below).
  - 0 new splits.
  - The run used u9's first form. The u9 rework leaves the Leaf and every callee pair unchanged: spec_C06.json still equals the regenerated callee files for all 18 units, and the re-derive is identical. So the run was not repeated.

## The unpredicted move (0x009FCD40)
At HEAD, 0x00A69550 and 0x009FCD40 both defined the made-up `?ForwardToVolumeLevel@CVolumeTexture@@QAEXKPAX@Z`, so naming_status flagged it as a shared name (standin). u9 respells 0x00A69550, which leaves the name unique, and 0x009FCD40 moves to agree_unverified.

That move was appended to `EXPECTED_MOVES.tsv` after the run. `evidence/expected_written_before_run.txt` keeps the list as it was written before the run, with a dated note.

0x009FCD40 is really `?Swizzle@CVolumeTexture@@QAEXJAAVCVolumeLockedBox@@@Z` (FableWin; pk EQ from 0x00A68910's object). FOLLOWUP C06-F7 covers it, and RULINGS_NEEDED C06-R2 asks whether to accept the move.

## Process notes
- **One missed marker check:** locks were once taken while LANDING_IN_PROGRESS existed. They were released at once and re-taken after it cleared. orig/ was first copied during a landing, then recopied and compared (ORIG_UNCHANGED).
- **orig/ check:** before hand-back, orig/ equals the repo for all 18 rows (`evidence/orig_cmp.txt`).
- **Tracker dumps:** at most one at a time (base0 cleaned before the run, and base/new cleaned by the driver).
- **No git, no rm.** Cleanup used naming_batch/clean.py.
