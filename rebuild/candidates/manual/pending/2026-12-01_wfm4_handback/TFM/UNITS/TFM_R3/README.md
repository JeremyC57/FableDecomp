# UNITS/TFM_R3: land_scripted run dir (WM4TFM round 3, 2026-12-02), a follow-up to the landed TFM unit

UNITS/TFM and NEW 0x0098E7D0 landed at 06:17-06:20 UTC (lwm4f), before round 3 could change them. This run dir carries the round-3
verify_2 items that touch the repo. Everything is graded at the post-landing HEAD.

**Landed 2026-12-02 06:41:50 (492bb4d94b).** Round 4 changed only this README (Lander note, R-WM4TFM-2 wording) and added
`evidence/name_gate_new_post_landing_r4.txt` (FAIL (4) at 492bb4d94b, the same lines as the HAND evidence).

## Rows
| unit | row | change |
|---|---|---|
| 0098e7d0 | 0098e7d0 (landed 2026-12-02) | Comment-only. Lines 3-4 (`// Inline-budget:`) now name the device in the EXTRA_RULES `<device> -- <sites; evidence>` form: header opt-in FABLE_RETAIL_CTHREADEDFILE_ULONG_OVERFLOW_PASS30, which in fable_containers.h is a `#pragma optimize("s",on)` region plus FABLE_FORCEINLINE fill_n / __copy_trivial. The original sentence is kept after `--`, and the line count is unchanged. The test is unchanged (HEAD's). |

## Table
- **TABLE_CHANGES.tsv:** empty (header only). The row's bindings do not change.
- **HAND_TABLE_CHANGES.tsv** (verify_2 problem 1) has two lines at 0x009901D0, `_Rb_tree<CPendingObjectSortKey,...>::_M_lower_bound`:
  - add the public QBE spelling, witness 0x00991350. That landed object (row-local model, const `_M_lower_bound`; source unchanged
    since 2026-11-12, includes only stddef.h) binds it, but it was untabled.
  - rewitness the private ABE line from 0x00991350 (which does not emit it) to 0x00990CD0 (landed, unchanged, emits ABE).
  - `apply_table --dry`: {add 1, rewitness 1}, 0 misses, multi-target 21 -> 21. Re-run after the C17 landing: the same.
- **EXPECTED_MOVES.tsv:** `009901d0 agree_std -> split_unknown`, in the lander's format (no count; the count is 2). It is the only move.
  - It is not a new split in the objects. Before UNITS/TFM the QBE spelling was bound by 0x00991350 and 0x009906B0, after it by 0x00991350
    alone. The table just never recorded it.
  - R-WM4TFM-2 (COORDINATOR_RULING.md, 06:33) answered yes: R-WFM4-4 (a) is counted on the corrected base (2 spellings before, 2 after).
- **relabel.tsv, DESCRIPTIVE.tsv:** empty.
- **T3_PULL.tsv:** nf340 (0x00464ACE, a relocation target of the row), pull_and_restore, not answered.
  - Not listed: nf374 (0x00991350). It names the HAND witness, which is neither a row nor a relocation target here.

## Gates (evidence/gates_r3.txt)
- **Pins.** Table, tracker and co-row name_gate ran 06:21:37-06:24:39, with stable pins. The wfr3 C17 landing came after them and touched
  only 0x00A043A0. The final row text was graded 06:31:02-06:31:11, after C17 finished; no LANDING_IN_PROGRESS fell inside either window.
- **vland (row as edited):** non-strict and strict RELOCATION_MATCH PASS, test PASS, no WARN.
  - Object v HEAD's object: 170 / 170 sections, and only `.debug$S` differs (by the work-dir path). The symbol tables are equal.
  - So leaf, `.drectve`, pk_all and the definer link are unchanged from the landing.
- **Purity:** genuine (row and test).
- **name_gate 0x0098E7D0:**
  - FAIL (3) with the HEAD table.
  - FAIL (4) with the HAND lines. The fourth is 0x009901D0 split_unknown; the row's ABE spelling equals the landed self, and every other
    line is OK.
  - Each split has its own line in `../../DEBT.tsv` (R-WM4TFM-1).
- **name_gate co-row 0x009906B0** (unchanged source; it binds 0x009901D0): FAIL (10) with the HEAD table, FAIL (11) with HAND (the same split).
- **Tracker** (work/r3/trk_r3.sh, shadow repo, naming_status base v HAND):
  - 1 move, 0x009901D0 agree_std -> split_unknown 2.
  - agree_std 5365 -> 5364, split_unknown 6147 -> 6148.
  - Unchanged: 0x0042A34E 10, 0x00464ACE 4, 0x009902D0 2, 0x0098EFF0 split_fixable 3.
- **Lock:** 0098e7d0 was taken by WM4TFM for the grading and released at hand-back.
- **Lander note (corrected in round 4):** no open claim names 0x0098E7D0. COORDINATION_CLAIMS line 914 (2026-12-01 A, wfm2 landing prep,
  `claimed`) is superseded by line 924 (same account and item, `done`), and land_check `newest_claims` keeps only the newest line per
  (account, item), so the holds stage finds no open claim for the row. The earlier note here, that 914 / 924 were both `claimed` and that
  `pre` refuses the row, was wrong (verify_3 fix item). Nothing to settle.
