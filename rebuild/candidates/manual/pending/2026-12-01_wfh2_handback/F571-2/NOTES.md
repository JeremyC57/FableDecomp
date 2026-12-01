# WH2A notes (wfh2, item F571-2; 2026-12-01)

HEAD at start cce341f68e. No landing marker was seen during the run. orig/ and the header base were cmp-checked against the repo at hand-back
(evidence/stale_check.txt).

| unit | item | rows | status | headers |
|---|---|---|---|---|
| wh2a_f571_2 | F571-2 | 0x00407040 (binder) + 0x009E4B70 (target, self respelled) | ready to land | CDriveManager.h new opt-in FABLE_RETAIL_CDRIVEMANAGER_DELETEDIRECTORY (add-only, nested in FABLE_RETAIL_CDRIVEMANAGER) |

- 0x009E4B70 is an edited row, not only a target. Its landed self was the QAEJ stand-in, and 0x00407040 was its only other binder, so
  respelling the binder alone would have made a new split. NF571 VERDICTS noted it too.
- The first probe was raw-equal at once on both rows: 382 / 382 and 70 / 70.
- Old-spelling census: 0x004A2D70 still emits the QAEJ DeleteFile stand-in (untabled at HEAD). The 00407040 line is therefore rewitnessed
  (HAND), not deleted, and 0x009E4BC0 stays split_fixable (FOLLOWUPS F-WH2A-1).
- tools/: F568-10's (HP38's) tools copied with their paths moved here. job_final.sh, job_p* and job_trk31* were not copied, because they read .git.
  - New: job_pairs.sh, job_gsrc_gs.sh + witness501s_gs.py (grade_src honours W501_EXTRA catalog flags; the repo grade_src does not, so
    /GS rows read DIFFER), job_u1.sh (compile gates, expectations stated first) and job_trk.sh.
  - trkdry.sh now also applies HASHLIST_CHANGES.tsv.
- Not hand-back: work/ and rv/ (scratch: objects, payloads with oracle, tracker sandboxes).
