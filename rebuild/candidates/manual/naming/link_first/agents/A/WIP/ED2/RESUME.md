# ED2: resume point, written by main on 2026-12-24 about 02:55 UTC
The user paused the agents; ED2 then stopped at the account's usage limit before it could write this. STATE_ED2.md (last lines) is ED2's own and is the better source.
1. E2_STHINGBODY_1 (80 rows, two opt-ins in engine/CScriptThing.h): built, pre-check passed 02:49 (codex_review/kits/E2_STHINGBODY_1). NOT handed over, NOT read by main, 7b (ownlink.sh) and README to be checked. Hand it over first: C_RESLOT_3 and C_STHINGDTOR_1 wait for its text.
2. E2_GETDEF_1 (38 rows): E2_LISTNAMES_1 has landed (0ce72a2019); final build when E2_GETSUBDEF_2 has landed (look in landq.log).
3. E2_CURE_1 (71 rows) and E2_CLASSTAB_1 (47 rows, texts need a cleanup): inputs in pause_1224/kit_inputs.tgz and fit_texts.tgz.
4. Second pass of the cure table: stopped by main with SIGTERM (pid 14175), lines so far in pause_1224/CURE2S.tsv; it continues by itself over the rows without a line: curetable3.py, OPTFIRST=1, OUT=CURE2S.tsv, ONLY=second2.lst.
5. E2_CACHEDDEF_1 after 2. The first 1,580-row table is in the repo (used_copies/CURE_TABLE.tsv); "none" of constructors and destructors in it is not final.
2026-12-24 06:25: given to C, take out of every plan: 00c40450 00c43570 00c52a80 00c6adb0 (SDK names), 00871250 005d9380 005d9bf0, headers engine/CCreatureActionBase.h and engine/CTCInventoryItem.h
07:30 E2_STHINGBODY_1 landed 3e9e1a70e5; CScriptThing.h given to C
09:10 full scan of C: 7,252 used differing copies; 1113 rows of ED2 given to C (ED2 keeps agents/A/WIP/HELD_2026-12-24/ED2_KEEPS.txt)
09:12: 0047f58b and 00597228 leave E2_CURE_1 (C cures them in C_DISKFILE_1)
- 00455e39 given to C 2026-12-24 (C_SIMVOICE_1); no edit of ED2 in it.
20:20 all rows and drafts given to C (agents/A/FROM_ED2_2026-12-24)
