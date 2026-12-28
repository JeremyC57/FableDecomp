# Dependencies of lanes 3 and 4 (28 Dec 2026, read 21:02 to 21:15 UTC)
Table: `DEPS.tsv` (64 kits, one line each). Scripts, all here, read only: `deps.py` (files, moves), `an*.py`, `pairs.py` (three-way merge of both texts of every shared file), `stagechk.py` (prepared text against HEAD), `final.py` then `fin2.py` (write the table). `show.py` prints two texts side by side.
Sources: KIT_FILES, KIT_ITEMS, ORDER, HOW_KIT, SAME, FAULTS, EXTRA; the real folders `lanes/CB3/in`, `lanes/CD2/in` for the seven kits begun and C_SHARED_3; HEAD = wt_census a682da34d1. No compile was run.

## In short
- 53 kits are not begun. 35 of them are free (no shared file, thin row or switch with another kit). Three more have nothing before them, but others wait for them: C_NENGINE_1, C_WSCRIPT_4, C_WCURE_16. 15 have a kit before them.
- ORDER.tsv has "-" under "needs kits" for 42 of the 64. Three of those do have to wait: C_GETSUBDEF_3, C_NTEXT_3, C_NHEAD_3.
- 12 of the 15 waiting kits can be prepared by hand now. Not yet: C_NENGINE_2 and C_NENGINE_3 (hand work of the kit before is open) and the header of C_NHARD_3 (text of C_BANKFILE_1).
- **The order file is out of date in both directions**: several "needs" are void, and several real links are missing.
- **Most of the "a = only build and test" kits are not that.** By the letter of BUILDERS.md point 4 every row with a cure needs a test on its own object: about 1,360 rows (estimate from the texts, see Tests below).

## What forces one kit after the other
The gate compares the sha of every edited file with HEAD (`FILES.tsv`). A shared source, test or header therefore blocks build and landing, never hand work. Example: C_GETSUBDEF_1, `gates.C_GETSUBDEF_1.log` line 2, "NOT GATED: STALE CTCBed.h". So a later kit is BUILT only when the earlier one stands in its base.

| First | Then | Why | Second text on top of the first |
|---|---|---|---|
| C_NSOUND_1 | C_NSOUND_2 (5 rows), C_NSOUND_3 (23), C_NSOUND_4 (11), C_NR407_6 of lane 2 (7) | same files; ORDER names only the first | now; the later texts already hold the lock and assert names |
| C_NSOUND_2 | C_NSOUND_3 | 00c2d5e0; NSOUND_3 is written on NSOUND_2's headers | now |
| C_NSOUND_3 | C_NSOUND_4 | 2 rows, CSoundEventManager.h | now; 29 files of hand work open in NSOUND_4 |
| C_GETSUBDEF_1 | C_GETSUBDEF_3 | step 6b: 005cbc36 cures 8 clashes (STATE_KITS_D1.md). **Not in ORDER** | done |
| C_GETSUBDEF_1 | C_NCURE_17 (34 rows), C_WSCRIPT_5 (5), C_NTEXT_7, C_NMIX_24, C_NHARD_18 (1 each + CTCEnemy.h), C_NENGINE_2 (header CTCHeroAttachableAppearanceModifiers.h) | same files | now |
| C_GETSUBDEF_1 | C_NGDEL_2 (lane 1); also C_NIPT2_1, C_NIPT2_2, C_NR407_5, C_NR402_1 (lanes 1, 2) | thin row 007783d0 of 007744a0; same files | now |
| C_GETSUBDEF_3 | C_NCURE_17 (4), C_NMIX_11 (2), C_NTEXT_7 (1), C_NMIX_24 (1) | same files | now |
| C_GETSUBDEF_2 | C_NCURE_17 (3), C_WSCRIPT_5 (1), C_NHEAD_4 (1); lane 1: C_NFAULT_1, C_NR402_3 | same files | now, most merge cleanly |
| C_COMPDELETE_1 (lane 2) | C_WSCRIPT_5 (9), C_NCURE_17 (7), C_NCURE_21 (00549230), C_NHEAD_4 (fable_map.h) | same files; 005cdd86 uses its switch FABLE_RETAIL_CMANAGER_LEVELSLIDER | now (text in ready_fixed) |
| C_ONEFILE_2 (lane 1) | C_NCURE_17 (4), C_NHEAD_4 (fable_string.h) | same files | now |
| C_STRPARSER_1 (lane 2) | C_NHEAD_4 | fable_string.h. **Not in ORDER** (EXTRA kit) | text on the other machine |
| C_WEATHER_1, C_SHARED_3 (both queued) | C_NHEAD_4 (CEngineWorldMap.h); C_NMIX_11 (007119c0) | same files | now |
| C_NENGINE_1 | C_NENGINE_2 (12 rows), C_NENGINE_3 (0070a570) | same files | after hand work of NENGINE_1 on the shared files |
| C_NENGINE_2 | C_NENGINE_3 | 0070a570, 00a4b020 | after it |
| C_WCURE_16 | C_NHEAD_1 | 00ef8d30 uses FABLE_RETAIL_CVILLAGER_CRATE, which only WCURE_16 adds | now |
| C_NMIX_1 | C_NHEAD_3 | CSalPlatform.h. **Not in ORDER** (stands in BRIEF_ORDER) | now |
| C_BANKFILE_1 (lane 2) | C_NHARD_3 | CBankFile.h. **Not in ORDER** | after its text is there |
| C_WSCRIPT_4 | C_NTEXT_3 | 007bab30 becomes a NEW thin row of 007b9fc0, whose text WSCRIPT_4 changes. **In no list** | now |

Longest chains behind a kit: NSOUND_1 > 2 > 3 > 4 (NR407_6 of lane 2 waits for 1 and 3); GETSUBDEF_1 > 3 > NCURE_17 / NMIX_11 / NTEXT_7 / NMIX_24; NENGINE_1 > 2 > 3. All else is at most one step.
**C_GETSUBDEF_1 is the most valuable landing: 14 kits of all lanes stand behind it.** NSOUND_1 has 4, GETSUBDEF_2 has 5, GETSUBDEF_3 has 4.

## "Needs" of ORDER.tsv that no longer hold
- Needs on C_WHDR_ENG, C_WHDR_STL, C_LASTTABLES_1/2, C_ACTIONDTOR_1: landed.
- **C_GETSUBDEF_2 needs C_GETSUBDEF_1: void.** No common file; its README says "Independent of C_GETSUBDEF_1".
- **C_GETSUBDEF_2 has 8 rows, not the 28 of the order** (20 left out), GETSUBDEF_3 left out 9. So C_NENGINE_1 is free now; void also for NENGINE_2, NTEXT_6, NMIX_11, NHARD_17. The 20 + 9 addresses are listed by `DROPPED` in deps.py; no row in LATER.tsv rests on them.
- **C_COMPDELETE_1 needs C_GETSUBDEF_3: very likely void.** The reason was five strong copies of GetDef<CUIMiscThingsDef> (CB1_STATE.md 1271, 1274). They landed in C_GETDEFUI_1 (8761ddac70, 12:10). If the other machine's 6b trial agrees, the kit can land early and opens four kits of lanes 3 and 4. Lane 2 has to confirm.
- NTEXT_6 and NMIX_11 on C_WEATHER_1, NMIX_24 and NHARD_17 on GETSUBDEF_2/3, WEATHER_1, ONEFILE_2: no common file, at most a caller's name.

## Soft links (no waiting, but look)
- Reader of a changed header (no STALE, but try the row again): WCURE_16 changes CPersonalScript_EmptyScript.h for every reader (line 146). C_WCURE_3 has three readers (00ef7be0 00ef80a0, new 00ef7600) and C_NHARD_18 one (00ef3000). Best order: WCURE_16 first. WCURE_3 is **not in ORDER**. C_NSOUND_2: 29 thin rows that join C_NTEXT_5 read its headers (n2/r88.txt).
- Name of a home that another kit gives (FAULTS.tsv): C_WSCRIPT_3 (from NTEXT_2, NCURE_21), C_NCURE_7 (NMIX_24), C_WCURE_4 (NHEAD_1), C_NMIX_21 (NSOUND_2), C_NHEAD_4 (NTEXT_10), 00c120a0 (joins NSOUND_3). The README of GETSUBDEF_3 records the same case (007bed30, renamed by NMIX_11): binds by address, 6b does not stop. Either keep HEAD's name until the home lands, or move the row.
- Moved rows: 00c55270 NMIX_17 -> NMIX_1; 005c3180 NCURE_6 -> GETSUBDEF_3; 006b1a20 006b1d30 007f53b0 NCURE_7 -> GETSUBDEF_3; 00b3c5d0 NCURE_20 -> ONEFILE_3; 0053e880 -> NCURE_17. The table counts them so.

## Kits that can be cut free
If the shared rows are left to the end, the rest of the kit has no shared row. This needs the coordinator's word: C_NTEXT_7 38 of 40 rows, C_NMIX_24 61 of 63, C_NMIX_11 45 of 48, C_NCURE_21 36 of 37, C_WSCRIPT_5 84 of 99. C_NCURE_17: 52 of its 79 rows stand in five earlier kits, only 27 are its own. Take that kit last. C_NHARD_18 (18 of 19) keeps CTCEnemy.h, where the prepared change is the same switch that C_GETSUBDEF_1 lands: it may simply fall away.

## Work left
- Hand edits (HOW_KIT, state how / check, by file): 618 files, 1,112 + 41 lines in the kits not begun. 247 of the open texts equal HEAD. Most: C_NTEXT_8 91 files, NMIX_14 48, NMIX_18 45, NMIX_17 39, NMIX_13 38, NMIX_22 37, NMIX_24 35, NMIX_21 34, NHEAD_4 32, NSOUND_4 29, NHEAD_3 28, NCURE_21 23. Prepared headers of NSOUND_4, NHEAD_3, NHEAD_4 still equal HEAD for the most part.
- C_NCURE_17 is marked "a" but is not ready: 10 prepared texts conflict with what landed since (list in the table), 42 with earlier kits.
- Faulty texts: 41 in lanes 3 and 4 by FAULTS.tsv as it stands now (the brief says 21 + 16 = 37) (count per kit in the table).
- Switches a prepared row defines that no header has (HEAD or kit): e.g. 005179c0 FABLE_RETAIL_CRGBCOLOUR_EMPTY_CTOR_PASS27 (a possible reason for its "other bytes"), 0081bc90, 00515020, 0051cd80, 006604d1, 00c34010, 00a42af0, 00501450. `stagechk.py` prints them; remove or find the header.

**Tests.** Low = rows with a cure or a changed flag whose test does not include the source; high = also rows whose text changes in more than identifiers.
| | low | high |
|---|---|---|
| all kits not begun | 1,359 | 2,981 |
| of these scripted and proved cures (16 kits) | 1,234 | - |

The high figure is far too high as a count of tests: in C_NSOUND_3, 36 of the 42 rows of that kind differ in names only (n3/nameonly.txt). Low is an ESTIMATE too: of 1,349 cure rows 841 have a test that is certainly a copy, 1 includes the source, 507 cannot be told by text. In C_NSOUND_1 only 7 of 33 such tests linked the object. **Question for C before the cure kits start:** does point 4 hold in full for a row where a cure changes only template copies and its own bytes stay equal? The answer decides the size of the swarm's work more than any order of kits.

## Candidates for joining (free, no shared file, no reader of the other's headers)
| Join | Rows | Hand files | Reason |
|---|---|---|---|
| C_NHARD_6 + C_NHARD_10 | 45 | 27 | both CRandomAppearanceMorph containers and sorts |
| C_NHARD_1 + C_NHARD_17 | 49 | 11 | hard, lists |
| C_NHARD_19 with NHARD_6 (39 rows) or NHARD_10 (42) | | 15 / 16 | sort families; one of them, not both pairs |
| C_NENGINE_2 + C_NENGINE_3 | 68 | 9 | not free, but a chain: 3 has 4 rows, 2 of them in 2. Saves one gate in the chain |
| C_GETSUBDEF_2 + C_GETSUBDEF_3 | 24 | 0 | same subject; but 2 can go at once and 3 waits, so join only if both wait anyway |
| C_WSCRIPT_1 + 2 | 188 | 0 | scripted, no headers; size as C_NSOUND_1 (201 rows). Tests as above |

C_NHARD_7 + C_NHARD_12 (53 rows, 28 hand files) is possible too, but each has a header of its own. Not C_WSCRIPT_3 + 4: NTEXT_3 waits for 4 and two faulty rows are in 3. MAY rows (HOME_CHANGE lines): WCURE_16 52, WCURE_3 15, NCURE_20 11.

## Checked by hand in the texts (both versions against HEAD)
1. SHARED_3 / NMIX_11, 007119c0: both rewrite the whole function; SHARED_3's stands, the row can leave NMIX_11 if nothing else is open.
2. SHARED_3 / NR402_2, 005b198d: the same cure twice, SHARED_3 has the real name; the later hunk goes.
3. SHARED_3 / NR402_1, 005b167f: as 2.
4. NSOUND_1 / NSOUND_2, 00c48860: later text holds the first (g_pfnAssertHook) and new classes.
5. NSOUND_1 / NSOUND_4, 00c110a0: later text holds the first (g_soundSystemLock).
6. NSOUND_1 / NR407_6, 00c113b0: as 5.
7. NSOUND_3 / NSOUND_4, 00c35d50: two different edits of one class; NSOUND_4's has to be made again on top.
8. GETSUBDEF_1 / NIPT2_1, 00963640: 350 against 302 changed lines, two rewrites; take the first, add what is left.
9. GETSUBDEF_1 / NTEXT_7, 005b43a2: merges cleanly (enum of one call).
10. GETSUBDEF_1 / NMIX_24, 00783380: same cure twice; left is the leaf with the right signature.
11. GETSUBDEF_1 / NR402_1, 005b3d7a: same cure twice; left are size switches.
12. GETSUBDEF_1 / NHARD_18, 0076c8a0 and CTCEnemy.h: the same switch FABLE_RETAIL_CTCENEMY_IMPLICIT_DTOR twice.
13. GETSUBDEF_1 / NCURE_17, 005af64e 006aebf0 007b7b60: GetSubDef part done twice; left are map and LowerBound switches, and the member PreventHeroWeaponUse in 006aebf0.
14. GETSUBDEF_1 / WSCRIPT_5, 006de8c0: becomes a thin row in the first kit; the scripted switches must go to its host 006de280 or fall away.
15. ONEFILE_2 / NCURE_17, 0099bff0: two rewrites; the first makes it part of the unit file.
16. COMPDELETE_1 / WSCRIPT_5, 005ae6af: rewrite against one switch and one pragma; look whether the first already cures it.
17. COMPDELETE_1 / NCURE_21, 00549230: as 16.
18. GETSUBDEF_3 / NMIX_24, 008f3020: same cure twice.
19. GETSUBDEF_3 / NMIX_11, 008c89d0: two rewrites; NMIX_11's name for 007bed30 is wrong in the comment (SetKnockDown, README of GETSUBDEF_3).
20. GETSUBDEF_2 / NR402_3, 00b26360: different places (GetDef body against data names), adjacent lines only.
21. GETSUBDEF_2 / NFAULT_1, 00cbfb7d: clean.
22. NENGINE_1 / NENGINE_3, 0070a570 and NENGINE_1 / NENGINE_2, 005fa10a: the later text is the full rewrite of the same place.
23. WSCRIPT_4 / NTEXT_3, 007b9fc0 / 007bab30: new thin row, true dependency. If WSCRIPT_4 came second, 007bab30 would have to join it.
24. GETSUBDEF_1 / NGDEL_2, 007744a0 / 007783d0: the same form.
25. WCURE_16 / NHEAD_1, the header and 00ef8d30: true dependency.

Rule from these: where a begun kit shares a row with a later kit, the later prepared text is mostly a second cure of the same fault. Start from the landed text and add only what is missing; often the row leaves the later kit.

## Not checked
- No compile, no 6b trial: clashes between strong and pick-any definitions of two kits are known only where a state file or README names them. Any pair of "free" kits could still meet in 6b.
- Drafts of STRPARSER_1, BANKFILE_1, ONEFILE_3, MESHCHUNK_1, PERSISTCTX_2, CPPFORM_1 were not read, only their row lists and claims.
- State of the kits on the other machine is that of git at 21:02. The builders were still changing C_NSOUND_1 to 3 and C_GETSUBDEF_1.
- "Rows that change more than names" rests on text, calibrated on two kits, not on objects. Of the 34 rows shared by GETSUBDEF_1 and NCURE_17 only three were read.
