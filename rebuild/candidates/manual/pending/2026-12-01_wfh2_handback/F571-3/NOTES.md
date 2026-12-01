# WH2D F571-3 (wfh2): stlport/fable_deque.h FABLE_RETAIL_STLP_QUEUE_POP_DECL_ONLY

- **Verdict: ready.** One unit, `UNITS/wh2d_f571_3/`, with row 0x0040BB30 and target 0x00410ED0. Gates and evidence are in its
  README.md.
- **Header:** NF571's ov/bb30 hunk re-applied onto the current repo copy (HEAD cce341f68e). It is add-only (9 lines) and guarded by a
  new macro that is unused elsewhere.
- **Correction to the source hand-back:** FOLLOWUPS F571-3 and the overlay comment called the queue::pop name Ego_r. It is in
  FableWin.pdb only (fablewin_pdb_names.tsv 0x0188CA00; absent from the egor / egod name sets), and the tracker records
  `pdb_sets fablewin`. It is a one-PDB name used as proven (owner 2026-11-30), so it needs no descriptive line. The row and header
  comments now say FableWin.pdb.
- **Not this item, follow-up only:** 0x0040BB30 still binds the datum 0x01375740 as `?g_tutorialsEnabled@@3_NA`, while 0x0040B790
  binds `?GEnableTutorials@NGlobalConsole@@3_NA`. That is a split_fixable datum and the name_gate fail that remains (also in HEAD). A
  later naming pass can respell it.
- **Tools:** tools/ is WH1B's kit retargeted to this folder. The edits are job_d.sh (rewritten for this header, sample and link set),
  job_gsrc.sh (owner WH2D), job_trk.sh (unit path) and noflag_why.py (uses the populated equiv stub dir). Before that fix, noflag_why
  read 17 INCLUDED because of missing stubs; after it, 50, equal to the token flags.
- **Lock:** 0040bb30 is released.
