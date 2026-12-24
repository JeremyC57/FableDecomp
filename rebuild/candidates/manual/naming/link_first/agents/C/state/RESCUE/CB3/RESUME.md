# CB3 resume note (paused 2026-12-24 04:45 UTC on the owner's word)

S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB3; KITS=$S/codex_review/kits. Longer log: $L/STATE.md.
Env files (source one first): cb.sh = wt_cb3 (builds), t.sh and n.sh = wt_cb3_t (gates), ht.sh = $L/ht (HEAD tree without git, for trials).
Nothing of mine runs. wt_cb3 stands clean at 05f6bf2966, wt_cb3_t clean at 98f78565db, no local commits. Base for every build: origin/FullDecomp-C (0df348471e when I stopped).

## First commands
1. `rm $L/line2.stop $L/gqt.stop`
2. `nohup setsid bash $L/nv/line2.sh > $L/line2.log 2>&1 < /dev/null &` builds the kits of $L/line2.txt in order (own census cache by pcache.sh, chain_hdr.sh, preb.sh with steps 4 4c 4d 6b 7b and the tests):
   C_OWNNAMES_1, C_IPTR_1, C_DISKFILE_1, C_CTCTAB_1, C_TABFN_2. It marks a kit in $L/line2.done/ when it starts it: remove the mark to build again. Results: $L/KIT.chain.log, KIT.build.log, KIT.pb.log.
3. The gate runner, when a kit is accepted: `nohup setsid bash $L/tools/gqt.sh 1 > $L/gqt.log 2>&1 < /dev/null &` gates the first kit of $L/gqt.txt with $L/ready/KIT and without $L/gated/KIT. Read the head of the script for its argument (a pid it waits for).
After a build: README draft -> `python3 $L/tools/fill.py KIT DRAFT BASESHA` -> `bash $L/tools/usedck.sh KIT` (CB1's usedcopies.py) -> `bash $L/tools/presha.sh KIT` -> list of files with shas -> send main the stage sha -> gate after main's word.

## Open kits
| Kit | State | Next |
|---|---|---|
| C_CRATETEAM_1 | GATES_PASS 98f78565db, stage 921ced1325, in the queue | nothing |
| C_TABFN_1 | GATES_PASS 803927ed01, stage 67ae872154, in the queue | nothing |
| C_SPAWNEDHDR_1 | GATES_PASS 7a6fd3d1a1, stage a402b2867a, in the queue | after it lands: C_SPAWNEDHDR_2.._4 |
| C_OWNNAMES_1 | 19 rows. Inputs complete in in/C_OWNNAMES_1 (constructor inline in 00bbbdb0, HOME_CHANGE.tsv agreed). No valid build: the last one missed 7 of 16 renames (no census cache entry); kit folder marked DRAFT | build; README draft readme_on2.md; compare with C_OWNNAMES_1.shas.txt (e7e62d58eb) for the list of changed files; send sha; THE GATE WAITS FOR MAIN'S READING, then rm $L/gated/C_OWNNAMES_1 |
| C_IPTR_1 | The kit folder still holds the accepted build 57bf5b5dd4, whose 0x004D5995 has a cast; the fix is in in/C_IPTR_1/src/004d5995.cpp, not built | build; README draft readme_ip.md; compare with $L/nv/ip_v1_kit (main's read copy); send sha; if only that source, its test, README, logs and hashes differ, touch $L/ready/C_IPTR_1 at once |
| C_DISKFILE_1 | 14 rows with 0x00415C10 and its HOME_CHANGE line in in/C_DISKFILE_1, not built; kit folder marked DRAFT (12-row build) | build; README draft readme_dk.md (placeholders HDRLINE, MOVESLINE, OTHERSLINE [97 identical copies, 97 of 98 definers, from keep_C_DISKFILE_1/], OLDLINE); send sha when 6b is clean; tell main about 0x00415C10 (it was in B_CALLERNAMES_5) and its HOME_CHANGE line. usedck.sh lists used differing copies in 0047f58b, 00597228, 00598463 that HEAD has too: OLDLINE must name them as open work |
| C_CTCTAB_1 | 111 rows, inputs ready in in/C_CTCTAB_1, never built | build; readme_ctc.py C_CTCTAB_1 $L/readme_ctc1.md; fill SWREASON_ and LEFTTEXT; usedcol.py, neqold.py; send sha |
| C_TABFN_2 | 22 rows, 8 tests, 2 headers (CTCPhysicsNavigator.h, CTCUserActionPointBase.h, claimed 0df348471e), inputs ready in in/C_TABFN_2 (made by tools/mkin_fn2.py, tools/hdr_fn2.py), never built. All 22 compile with the right name; local_models.py: 0 new models; the tests pass alone, the new test of 007feaf0 was run before its row moved to the header | build; README draft readme_fn2.md (tools/readme_fn2.py; HDRLINE and OLDLINE to fill); send sha |
| C_ACTTAB_1 | action tables. 32 rows OK in nv/act1, 9 of them are LENT to A's ED1 (00842370 008424f0 00842570 00842960 00842c70 008440c0 00865940 008ed650 00945410): in/C_ACTTAB_1 must be made again without them. Cures in nv/act2 (destructor lines), 13 of the first 16 OK, 14 not tried | `cd $W; python3 $L/tools/tabtry2.py $L/uc/act2.txt $L/nv/act2 $L/uc/act2.try.tsv` goes on where it stopped; build after C_TABFN_2 has landed (about 12 more rows wait for its names) |
| C_UITAB_1 | trial of 98 rows in uc/ui1.try.tsv: column 3 = `?` means that vtgate2 had no git there; run those again with tabtry2.py (nv/u4 shows it works). Many rows change only names of secondary tables (NAMES): they need HAND lines | after C_ACTTAB_1 |

Then, in main's order: rest of the component rows and C_DELDTOR_1..3; header kits (C_AITAB_1, C_CTCTAB_2) with the draft of TABLES_LEFT.tsv; C_SPAWNEDHDR_2, _3, _4; C_LEFTOVER_1/_2 (ask main for DIFFCOPY); C_BASEDTOR_3; ~CMovieImpPointer kit; the small kit for the open ??_G copy of 0x004D6931 in 0x005EC8A0 with the component rows of that kind; six B drafts; table of the 5-byte functions that jump to 0x0099A300.

## Waiting for others
- A's kit E2_STHINGBODY_1 (engine/CScriptThing.h): C_STHINGDTOR_1, C_RESLOT_3.
- A's ED1: 25 lent rows and engine/CCombatActionBase.h; engine/CTCInventoryItem.h (0x005D9380, 0x005D9BF0; drafts in $L/later/); engine/CCreatureActionBase.h needs GetPCreature() (0x00871250); rows 0x006922E0, 0x00812EB0, 0x00813860, 0x008138A0.
- No open question to main.

## Rules learned today
- Every name kit: pcache.sh before the build, step 7b before the hash, usedck.sh beside usedcp.py. line2.sh stops a kit whose LEFT.tsv says "no census cache entry".
- A row that sets FABLE_RETAIL_CTCPHYSICSBASE_COLLISION_RESPONSE needs FABLE_RETAIL_DEF_CLASS_BASE too, or cl hangs until the timeout.
- vtgate2.py needs a git tree: run it with W = wt_cb3_t.
- C_ACTTAB_1, nv/act2: 'OK' above means the table check only. These rows still show a differing copy in columns 4/5 of uc/act2.try.tsv and must be read before they go into the kit: 008bb8f0 008bb9a0 008bbcc0 008bbd80 008c5d40 008c9860 008c9930 
- Added by main: C_SPAWNEDHDR_1 landed (fee70ac390); C_SPAWNEDHDR_2.._4 are free after the pause.
- Added by main 07:32 UTC: E2_STHINGBODY_1 landed (3e9e1a70e5, merged into FullDecomp-C). engine/CScriptThing.h is claimed for C: C_RESLOT_3 and C_STHINGDTOR_1 can be built. C_TABFN_2: headers engine/CCreatureActionBase.h and engine/CTCInventoryItem.h and rows 00871250 005d9380 005d9bf0 are C's now (A's answer of 06:13 UTC in the log gives the signatures).
2026-12-24 hold: 0047f58b and 00597228 (C_DISKFILE_1) also stand in A ED2_KEEPS.txt; not to be built until A answers in the log
2026-12-24 answered: 0047f58b and 00597228 are C (A log 09:10 UTC), the hold is off; build them with the kit
later, header kit: the _Alloc_ rows of 0x004Dxxxx model their class locally on engine/CTCBase.h; where engine/<Class>.h exists (e.g. CTCTavernGameShoveHaPenny.h), a static Alloc declaration as opt-in would let them use it
