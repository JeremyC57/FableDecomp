# D2: C_CTCTAB_2, resume page (2026-12-25; wt_cd2 and wt_cd2_t at 28fa606c0d, ht at dccc8b1962; rebuild/src, tests, include and oracles are equal in all three)

## C_CTCTAB_2: inputs FROZEN in in/C_CTCTAB_2, NOT built (wait for the coordinator: census complete)
- 60 rows (rows.txt), 17 headers (1 new: CTCStealableItemLocation.h), 60 tests, all record files. d2/fillin.py writes the folder again from d2/src, d2/hdr, d2/tests, d2/rowsC.txt. EDITS.tsv is empty on purpose (readme_tab.py opens it).
- ??0COpinionSet: the fourth form (d2/alt/a4.cpp, now d2/src/00684420.cpp) cures the copy; 006866d0 is back. Old records in d2/gone.
- 008026a0 uses engine/CTCTargetingBase.h (local_models.py had stopped on its own model).
- Checks on the folder: vtpre 60 OK; uckpre no new differing copy, 5 NONAME; pretest 60 PASS; local_models OK with 3 REVIEW (README); d2/inctext.py 343 includers, all the same text; d2/mut.sh eight errors found. overlap.py: 004df9a0 and 004e0c61 also in CB4's C_MAPCTOR_2; CTCTextureDecal.h also in CB4's C_CALLERNAMES_5 (the script does not read hdr/ folders).
- README draft: readme_ctab2.md (d2/mkreadme.py, d2/vthead.py). Tokens open: BASESHA GATEDSHA EFFECTTEXT STEP6 PREBASE STEPS TESTLINE MOVESTEXT.
- OPEN_CALLERS.tsv: 004db68f -> 004da3e7, 004e1bbb -> 004dfb5e, 004df9a0 -> 004dd4b1.

## Build line
1. git fetch; wt_cd2_t to the new head (n.sh scripts use it). 2. bash tools/chain_hdr.sh C_CTCTAB_2 "class tables" > C_CTCTAB_2.chain.log 3. bash tools/preb.sh C_CTCTAB_2 > C_CTCTAB_2.pb.log (fill.py reads both logs by these names) 4. bash tools/finkit.sh C_CTCTAB_2 $L/readme_ctab2.md
Known gap: names_chk.sh calls $S/r2/names/mk.py, which is not on this machine. d2/linecheck.sh looks up every path of the line.

## Drafts kept for other kits (d2/src, d2/hdr)
- C_CTCPHYS_1: 006b0730 006b14d0 006b14f0 006b0150 006b1450 006afbf0 006af790; open there: slot 91 (00880800, 008803e0 and its callers 00880510 00880730), caller 00723450.
- C_CTCLIST_1: 004ddaed 004e0122 004ded6f 004e1261, CTCThingOwner.h, CTCParticleAttachmentTracker.h.
