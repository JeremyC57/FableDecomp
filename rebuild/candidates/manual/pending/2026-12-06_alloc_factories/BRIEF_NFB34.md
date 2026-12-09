# Agent NFB34 (2026-12-09): the GameCODA output classes and the OpenAL leftovers (resume after NFB33)

Read `BRIEF_NFB33.md` in this folder first (and the briefs it names): environment, rules, gates and hand-back form apply to you unchanged, with
these differences.

- Your dirs: `A=$S/w23/agentNFB34`; `W=$S/w23/wt_BEH69` (read-only, NO git at all, not even read-only commands; at the main HEAD named in
  your start message; it has `batches/2026-12-09_landing_nfb33_buf` landed).
- Resume point: `pending/2026-12-08_nfb2_salsw_wave/nfb33/` (AGENT_NOTES.md, stage/README.md, stage/evidence/, AGENT_HELD / FLAGS / DEBT) and
  the wave README section NFB33. The work dir `$S/w23/agentNFB33` (tools, shim, runs, the re-extracted SDK objects) is read-only for you;
  copy its tools and repoint them.
- Run the witness stage before finalising TABLE_CHANGES (it derives extra `add` lines for in-TU COMDAT spellings).
- The create / release / vftable unit is still NOT yours to build (waits on B: RN-NFB31-2, RN-NFB32-4 / -5).
- Disk is tight (about 1.5 GB free): delete every sandbox when its gate pass ends; keep your dir under 300 MB.

## Scope, in order (hand each closed run back at once by message)
1. Small sets first: the binders of the stand-in `?GetProcAddress@CAudioContext` spelling outside the create unit (0x00C57B60, 0x00C57C90,
   0x00C71820, 0x00C72620), sized by caller; 0x00C56D70 (ends D-NFB31-1).
2. The DS output cut (leads in nfb33/stage/evidence/DS_OUTPUT_CLASS_LEADS.tsv: 0x012B8DF8 CSalOutputDs, 0x012B8D98 CSalOutputDsReverb,
   0x012B8ED4 a retail-only CSalOutput subclass; about 17 rows, T3 pulls nf372 / nf404). RN-NFB33-4 is asked of B: build the cut with a NEW
   header engine/CSalOutputDs.h that includes B's engine/CSalOutputKS.h unchanged; give 0x012B8ED4 a descriptive class name in the SDK's style
   with a DESCRIPTIVE_NAMES line. Before building, check that no row of the cut is in UNMATCHED_ROWS.tsv, B's pool or a row B landed; if one
   is, stop the cut and report. Hand it back in closed runs of at most 8 rows where the caller graph allows; say in each hand-back that the
   landing waits on the coordinator's reading of B's answer.
3. The 0x00C4E1B0 class port (F-NFB28-4), then scope 3 of BRIEF_NFB26.
Not yours: B's unmatched 0x00C72D00 / 0x00C733D0 / 0x00C6AD10, 0x00C5CA00 and 0x00C330F0 (no landed row), 0x00C55850 (no manifest row),
the mixer-kernel cut behind 0x0143BC2C.
