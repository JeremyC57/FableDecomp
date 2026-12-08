# Tier 1 finished; the two-lane run stops (2026-12-08, Account A)

Owner, 2026-12-08: "as the next two agents finish save progress and dont launch any more, make sure any tools you created are pushed
along with current progress and where you left off". The two-lane run (BEH: the tier-1 Alloc factories; DEF: naming) that started on
2026-12-06 with "Start with two agents opus 5.5 high" stops here. No agent is running.

- **Tier 1: finished.** All 530 referenced-queue Alloc factories are landed (POOL_BEH 311, POOL_DEF 219), and so are the 75
  POOL_T1_OTHER rows. Tier 1b has 71 of 183 rows unlanded (mostly quest scripts, plus 6 CWorld rows). The last row, 0x00EE9450
  `CGlobal_DebugCycleThroughSpeechScript::Alloc`, landed with BEH66 once R57-2 was settled: FableWin marks 0x00CDD2F0's
  `CLevelScriptNoMasterBase` ctor `marked inline`, so the row emits it from an in-class header ctor.
- **Totals since 2026-12-06:** 721 new tier-1 / 1b rows; 1,136 respells and ports. agree_pdb is 34,130.
- **Last landings:**
  - BEH66: 6 rows, 3 tracker moves (`batches/2026-12-08_landing_beh66_uLS`).
  - DEF56: 21 rows, 2 moves (`batches/2026-12-08_landing_def56_ta`). tb is held on T3 nf334 (Q56-1).
- **Tools saved** in `tools/decomp_pipeline/linux_lane/lane_tools/coordinator/session_kit/`:
  - `run_template.sh`: land_check runner; it now stops when the lander holds a row.
  - `batch_template.sh`: the R56-2 new-row recipe.
  - `mk_recheck_addrs.py`: object-gate payloads.
  - `slotscreen.py`, `ppid.py`, `vtmi.py` / `vtnortti.py`.
  - `t3_restore.py`, `desc_add.py` / `desc_remove.py`.
  - Usage: README section "Added 2026-12-08".
- **New gotcha:** land_check does not set the catalog's PassPattern from a run's new `// Pass:` line. The lander then holds the row on a
  recheck FAIL; DEF56's first pass held 4 rows this way (`docs/pipeline/GOTCHAS.md`).
- **Where to resume:** `docs/HANDOFF.md` (the STOPPED bullet), then the `PRIORITY beh67` / `def57` lines in
  `rebuild/candidates/manual/naming/NAME_FIXES_QUEUE.tsv`. Built-but-held runs are in
  `pending/2026-12-06_alloc_factories/held_beh66_uPS/` and `held_def56_tb/`.
