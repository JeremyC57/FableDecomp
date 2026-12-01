# WH4B-WATERSDM (wfh4, 2026-12-01): F-WB1-WATER and F-WB1-SDM

- **Ready:** `UNITS/WATER1/` (0x00BFD420, one row; README there has every gate). One move, agree_unverified -> agree_pdb, 0 new splits.
  - The wfb1 draft alone was not landable: its object gained a `??_GCEngineWaterBackgroundSubPatch` copy that read NEQ at 0x00BFDC90.
    A second add-only opt-in (the inline body of the declared class delete) makes the copy EQ 38 / 38. Two probes used.
- **Needs a ruling:** `UNITS/SDM1/` (0x00CD3F40, one row). Every gate passes, but the table add moves datum 0x0143E920 from standin to
  split_fixable (1 -> 2 spellings), which the tracker compare prints as a new split. RULINGS_NEEDED.tsv RN-WH4B-1 (my reading: land
  under R495-2). RESULTS reads HELD; on a yes it is set to ACCEPT and the unit lands unchanged.
- Headers: `HEADERS/` + `HEADERS.diff` (two headers, add-only: 18 + 6 lines; each unit also carries its own copy and diff).
- Follow-ups: HEADER_QUEUE_ADD.tsv (F-WH4B-1 the 0x00BFD480 move onto the new opt-in; F-WH4B-2 PRIORITY the 0x0122AEB0 / 0x01224CD0
  static-init port that closes the split; F-WH4B-3 Get 0x00CD3EF0).
- Not done: `land_check.py pre` (its stale stage runs `git show`); its screen is re-implemented in tools/screen_wh4b.py (0 hits).
- Not done: a per-unit own tracker base. The dry runs compare against `lwb1/post_trk/trk/after.json`; each differs from it at exactly
  the unit's one address, and the repo inputs were stable during both runs.
- Process notes: the first definer links ran before EXPECT.txt was on disk (kept as run1_*.txt; the run of record repeats them).
  One console grep printed part of an auto-re-candidates line; nothing from it is in any file here.
- `tools/` = the CONVAR porter's kit repointed, plus job1 / job2w / job3 / job4 / job_link2, t3scan_wh4b.py and screen_wh4b.py.
  `work/` holds only scratch (objects, logs) and is not part of the hand-back.
- The top-level `rows` symlink is a leftover of tools/g569.sh (it points at UNITS/SDM1/rows); it is not a deliverable.
- RN-WH4B-2 (non-blocking): the INLINE_DELETE opt-in goes beyond the queue item's stated change; reason in the line.
- Locks 00bfd420 and 00cd3f40 released (LOCKS.txt).
