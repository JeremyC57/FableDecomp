# D2: resume page (2026-12-25, end of the work on this machine)

- C_CTCTAB_2: landed.
- C_CTCTAB_6: BUILT and pre-check PASS at 537337f1fd, 77 rows, stage sha 09f423b6e3b1e16314eaeae66efc453fdb2ace02; waits for the full gate. README token open: GATEDSHA. Rebuild: d6/line.sh, then tools/finkit.sh C_CTCTAB_6 readme_ctab6b.md.
- Everything else: closing/ (drafts, RELEASE.tsv, OPEN.md).


## C_CTCTAB_2: BUILT at 1e7dee9a42, pre-check PASS at be1a336baa, 59 rows, stage sha 99e99a860072dd36c52a8c961b12675d5d5dc0e7; no full gate, waits for the coordinator
- Kit: $S/codex_review/kits/C_CTCTAB_2. Pre-check PASS, all short checks done (numbers in reports 5 and 6). README token open: GATEDSHA.
- Left out: 007783d0 (d2/LEFT.tsv, d2/gone): thin row of 007744a0 would bring a new strong copy of GetDef<CThingBaseDef>; slot 0 of 0x0126A94C open.
- Known debt: 007f98e0 used stand-in body of GetSubDef, as at HEAD.
- A rebuild is d2/line.sh (it repeats expect.py and OPEN_CALLERS.tsv), then finkit.sh; d2/retired.sh looks for landed users of retired names.

## Drafts kept for other kits (d2/src, d2/hdr)
- C_CTCPHYS_1: 006b0730 006b14d0 006b14f0 006b0150 006b1450 006afbf0 006af790; open there: slot 91 (00880800, 008803e0 and its callers 00880510 00880730), caller 00723450.
- C_CTCLIST_1: 004ddaed 004e0122 004ded6f 004e1261, CTCThingOwner.h, CTCParticleAttachmentTracker.h.

C_CTCTAB_6 corrected (destructor of CTCCameraPointShapeActivationBase protected), built at 537337f1fd, sha 09f423b6e3b1e16314eaeae66efc453fdb2ace02; the earlier kit (cfe748b4e3) is keep_C_CTCTAB_6_cfe748b4e3. No full gate run on the new one.
