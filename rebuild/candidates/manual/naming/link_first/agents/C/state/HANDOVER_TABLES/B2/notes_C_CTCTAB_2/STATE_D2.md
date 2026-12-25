# D2: C_CTCTAB_2, resume page (2026-12-25; wt_cd2 and wt_cd2_t at 28fa606c0d, ht at dccc8b1962; rebuild/src, tests, include and oracles are equal in all three)

## C_CTCTAB_2: inputs complete in in/C_CTCTAB_2, NOT built
- 23 tables, 60 rows (rows.txt), 17 headers (1 new: CTCStealableItemLocation.h). All record files are there; d2/fillin.py writes the folder again from d2/src and d2/hdr. HOME_CHANGE.tsv is not needed: only ??_G and template functions turn pick-any.
- README draft: readme_ctab2.md (from d2/mkreadme.py, d2/vthead.py). Tokens still open: BASESHA GATEDSHA LOCALMODELTEXT EFFECTTEXT STEP6 INCLTEXT PREBASE STEPS TESTLINE MOVESTEXT.
- Checked on this folder: vtpre.sh 60 OK, 0 STOP; uckpre.sh one new differing copy (below), 5 NONAME lines, all five to homes that the kit renames; pretest_ht.sh 60 PASS, but none of the 60 tests runs the row's object.
- Unused copy ??0COpinionSet in 00684420 (as at HEAD) and 006866d0 (new): two cures tried (d2/alt), reason in the README.
- OPEN_CALLERS.tsv: 004db68f -> 004da3e7, 004e1bbb -> 004dfb5e, 004df9a0 -> 004dd4b1.

## Not in the kit (my mistake in the first report): 004dcfbb 004e34b2 00780040 0070a910
They do not call the homes. The call sites lie behind their last byte, in functions without a row (004dd050 004dd062 004e34d5 004e34e7 00780060 0070a930). d2/sites.py checks every site against the end of the function.

## Drafts kept for other kits (d2/src, d2/hdr)
- C_CTCPHYS_1: 006b0730 006b14d0 006b14f0 006b0150 006b1450 006afbf0 006af790; open there: slot 91 (00880800, 008803e0 and its callers 00880510 00880730), caller 00723450.
- C_CTCLIST_1: 004ddaed 004e0122 004ded6f 004e1261, CTCThingOwner.h, CTCParticleAttachmentTracker.h.

## Next, when the census is complete and the coordinator says so
overlap (d2/overlap_cd2.py has CD2 in its list), predef.py, build with chain_hdr.sh, step 6b, local_models.py, vtreadme/effect, finkit.sh.
