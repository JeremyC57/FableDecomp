# D2: C_CTCTAB_2, resume page (2026-12-25; wt_cd2 and wt_cd2_t at 28fa606c0d, ht at dccc8b1962; rebuild/src, tests, include and oracles are equal in all three)

## C_CTCTAB_2: inputs complete in in/C_CTCTAB_2, NOT built (no build, no step 6b until the coordinator says so)
- 59 rows (rows.txt), 17 headers (1 new: CTCStealableItemLocation.h), 59 new tests, all record files, DIFFCOPY_OK.txt, LEFT.tsv. d2/fillin.py writes the folder again from d2/src, d2/hdr, d2/tests, d2/rowsC.txt. HOME_CHANGE.tsv is not needed: only ??_G and template functions turn pick-any.
- 006866d0 is out (LEFT.tsv, ruling b): no form without the copy of ??0COpinionSet. Open work: slot 0 of 0x0125BC3C keeps a home with a made-up name.
- ??0COpinionSet in 00684420: unused, equal to HEAD (d2/copycmp.py), five conditions in the README. Three cures tried (d2/alt/a1 a2 a3). The third lacked FABLE_FORCEINLINE on allocator<float>::allocate and uninitialized_fill_n; a fourth attempt needs the coordinator's word.
- Tests: d2/gentests.py (constructors, deleting destructors), d2/genhomes.py (homes, callers) -> d2/tests; run with d2/rt.sh (d2/rt_all.log). d2/mut.py, mut.sh: eight deliberate errors, all found (d2/out/mut.log).
- README draft: readme_ctab2.md (from d2/mkreadme.py, d2/vthead.py). Tokens still open: BASESHA GATEDSHA LOCALMODELTEXT EFFECTTEXT STEP6 INCLTEXT PREBASE STEPS TESTLINE MOVESTEXT.
- Checks on the folder: d2/runtests.sh -> d2/vtpre.log, uckpre.log, pretest.log.
- OPEN_CALLERS.tsv: 004db68f -> 004da3e7, 004e1bbb -> 004dfb5e, 004df9a0 -> 004dd4b1.
- Functions without a row that call or jump to the homes: 004dd050 004dd062 004e34d5 004e34e7 00780060 0070a930 (README). Claims on 004dcfbb 004e34b2 00780040 0070a910 are released.

## Drafts kept for other kits (d2/src, d2/hdr)
- C_CTCPHYS_1: 006b0730 006b14d0 006b14f0 006b0150 006b1450 006afbf0 006af790; open there: slot 91 (00880800, 008803e0 and its callers 00880510 00880730), caller 00723450.
- C_CTCLIST_1: 004ddaed 004e0122 004ded6f 004e1261, CTCThingOwner.h, CTCParticleAttachmentTracker.h.

## Next, when the census is complete and the coordinator says so
overlap (CD2 is added by the coordinator), predef.py, build with chain_hdr.sh, step 6b, local_models.py, vtreadme/effect, finkit.sh.
