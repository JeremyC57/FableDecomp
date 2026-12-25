# D2: resume page (2026-12-25, end of the work on this machine)

- C_CTCTAB_2: landed.
- C_CTCTAB_6: BUILT at 95db229fb7, pre-check PASS at 2a66e18424, 77 rows, stage sha cfe748b4e3ef70f3281267a1b91bd8255e6e1172; waits for the full gate. README token open: GATEDSHA. Rebuild: d6/line.sh, then tools/finkit.sh C_CTCTAB_6 readme_ctab6.md.
- Everything else: closing/ (drafts, RELEASE.tsv, OPEN.md).


## C_CTCTAB_2: BUILT at 1e7dee9a42, pre-check PASS at be1a336baa, 59 rows, stage sha 99e99a860072dd36c52a8c961b12675d5d5dc0e7; no full gate, waits for the coordinator
- Kit: $S/codex_review/kits/C_CTCTAB_2. Pre-check PASS, all short checks done (numbers in reports 5 and 6). README token open: GATEDSHA.
- Left out: 007783d0 (d2/LEFT.tsv, d2/gone): thin row of 007744a0 would bring a new strong copy of GetDef<CThingBaseDef>; slot 0 of 0x0126A94C open.
- Known debt: 007f98e0 used stand-in body of GetSubDef, as at HEAD.
- A rebuild is d2/line.sh (it repeats expect.py and OPEN_CALLERS.tsv), then finkit.sh; d2/retired.sh looks for landed users of retired names.

## Drafts kept for other kits (d2/src, d2/hdr)
- C_CTCPHYS_1: 006b0730 006b14d0 006b14f0 006b0150 006b1450 006afbf0 006af790; open there: slot 91 (00880800, 008803e0 and its callers 00880510 00880730), caller 00723450.
- C_CTCLIST_1: 004ddaed 004e0122 004ded6f 004e1261, CTCThingOwner.h, CTCParticleAttachmentTracker.h.
