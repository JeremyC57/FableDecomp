# B2: second builder machine of account C, resume page

Task and rules: `../README.md`. Brief of the two builders: `BRIEF_B2.md`. Session: its own machine (4 processors, 15 GB, no swap), branch `FullDecomp-B`.

| Step | State (2026-12-25) |
|---|---|
| Branch at FullDecomp-C b207bab4d3 | done |
| Lane (`rebuild_lane.sh`) | LANE_OK 03:50 UTC, five rows PASS |
| Census fill (`census/fill.sh 4`) | COMPLETE 05:37 UTC, 58,960 of 58,960 rows (1 h 46 min) |
| Scripts missing in the repository | delivered by C (81187dbf5f, `helpers/paths/`) and laid over the scratchpad |
| Work trees `wt_cb3`, `wt_cb3_t`, `wt_cd2`, `wt_cd2_t`, `wt_gen` | at FullDecomp-C dccc8b1962 (`wt_gen`; the builders move theirs); `lanes/CB3/ht` and `lanes/CD2/ht` are links to `wt_gen` (saves disk; `htup.sh` only on the coordinator's word) |
| Table tool proved on a small list | done (CTCPhysicsStandard, CTCActionUseReadable, CTCExplodingObject, CTCShapeManager): 2 called right, both agree with Fable.exe in every slot and length by a separate reader; 2 open. The tool does not list a deleting destructor's home (slot 0) that still has a made-up name: look at slot 0 of every table |
| Builders D1, D2 | D2 builds C_CTCTAB_2 since 05:38 UTC; D1 runs the census checks of C_CTCTAB_4 and C_CTCPHYS_1 |

## Setting up again on a new machine
1. `../README.md` section 3. Then lay the older scripts under the newer ones: `PAUSE_2026-12-24/CB1/t`, `CB2/tools`, `CB3/{cb,n,s,e,t}.sh`; then `RESCUE/CB1/t`, `CB2/tools`, `CB3/tools`, `CB4`; then `HANDOVER_TABLES/CB3` and `helpers` on top, `helpers/paths/.` last.
2. Lane CD2 is a copy of CB3 with `lanes/CB3`, `keep/CB3` and `wt_cb3` replaced by `lanes/CD2`, `keep/CD2` and `wt_cd2`.
3. A work tree takes about 5 GB; delete `dl/rar/full.rar` once Fable.exe has its checksum. `rebuild/candidates/manual/batches` is hard-linked between the trees: never edit there in place.
4. Resume pages of the builders: `lanes/CB3/STATE_D1.md`, `lanes/CD2/STATE_D2.md` in the scratchpad.

5. The table tool needs two things more: `ego_r.exe` beside the PDBs (C's main session has the source), then `pdbvt.py` with `S` = the `r2s` folder of the lane; and a link `wt_cb4_t` to `wt_gen`.

6. The first build fills `orphan_cache` (about 28,000 compiles, more than an hour); later builds use it. Do not start a second build beside the first one.
7. `tools/`: helper scripts of the builders (build line, checks, table reader).

## Kits
| Kit | Builder | State |
|---|---|---|
| C_CTCTAB_4 | D1 | LANDED ae83e465cb |
| C_CTCTAB_2 | D2 | LANDED 647ecb3b03 |
| C_CTCPHYS_1 | D1 | LANDED (its files stand at FullDecomp-C 28d43ba1d2) |
| C_SCRIPTSLOTS_1 | D1 | KIT_C_SCRIPTSLOTS_1_GATES_PASS at 77ca3dab43, sha 72174b3bd4, in `kits/C_SCRIPTSLOTS_1`; C stores it, A lands it |
| C_CTCTAB_6 | D2 | KIT_C_CTCTAB_6_GATES_PASS at 83963d8103, sha 09f423b6e3, in `kits/C_CTCTAB_6`; C stores it, A lands it |
| C_CTCLIST_1 | not built, claims given back (`RELEASE.tsv`); drafts in `closing/D2/drafts/C_CTCLIST_1` and `drafts_later` | home 004b8920 (C_CTCTAB_5 has it: read it at the head after that lands) and callers, with the tables CTCThingOwner (004ddaed 004e0122) and CTCParticleAttachmentTracker (004ded6f). Claimed |

## Facts from C's main session for later kits
- 0x004DF7FF gets its STLport name in C_DEFTAB_3G: `??0?$map@W4EClothingSuitPart@@JU?$less@W4EClothingSuitPart@@@std@@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@J@std@@@3@@std@@QAE@XZ`. Our row 0x004E7CC3 (CTCInventoryClothing) calls it `??0CSuitPartMap@@QAE@XZ` at the head: bind the new name when its class is built.
- These rows also stand in C's resting name kits. Our kits go first and take the name along where a table slot or a caller needs it; ask for the drafted name, never make up another: 0047df8a 004e0c61 0059eb0c 0047e07f 00728000 00cef950 00cfad30 0075cc60 007d5ad0 007d7520 004d545a 004d54b2 004d5500 004d5575 004db15e 004dc991 004dca3a 004dca91 004dcab9 004dcae9 007bbc65 007bcf67 007bf460.
- `CB3/LEFT_TABLES.tsv` calls five tables "done" that are still short: 01266314 (C_CTCPHYS_2), 0126cb60, 0126cb7c, 0126ffb4, 0126ffcc. `ROWS.tsv` has them right: make every new list from `ROWS.tsv`.
- Cure for used 30-byte copies of `??_G` of a `CIntelligentPointer`: landed switches in `engine/CIntelligentPointer.h`: `FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32` (CThingCreatureBase, home 0x004D6915), `FABLE_RETAIL_TAVERN_TABLE_POINTER_OWNER_PASS33` (CThingObject, home 0x0065D7BA).
- C_CTCTAB_5 went into its full gate at 06:07 UTC; A lands it after that.
- 2026-12-25 08:28 UTC: the machine was restarted after the account's usage limit; files stay, processes do not. After a restart: `mkdir -p /run/user/0`, five-row proof, then go on from the lanes' STATE files. `orphan_cache` is full (43,145 files).
- Owner, 2026-12-25, passed on by C: wrong class tables first, everything else after. From M2, S1, M3, S3 take only rows that correct a wrong table or that such a row needs; a kit that corrects none waits.
- What is left (without the kits here and C_CTCLIST_1): 256 tables in 351 rows, `tools/left.py [GROUP ORDER]`. Next after the kits in work: CTC order 1 (0124326c, 0125be0c, 01266fbc, 0126ae78, 0126ae94), then CTC order 2 (89 tables), SCRIPT order 3 (98), CTC order 3 (30).
- Before every build (C, 2026-12-25): `strongdef_check.py` on ALL trial objects (also rows without a self_symbols line); each table a row stops writing needs a row that writes it whole; no landed row keeps a retired name; constructors and destructors from strong to pick-any go in one list with their proof, and C asks A once.
- A call through the class table on a local object can mean an expanded member that calls the virtual through `this`: `!x.IsDead()` gives a call of slot 75 (IsAlive) in retail (00e1bc70).
- Owner, 2026-12-25: finish C_SCRIPTSLOTS_1 and C_CTCTAB_6, then end all work on this machine. No new kit is started here.

## At the end of the work here (2026-12-25)
- **What is left:** `REMAINING.tsv` (made by `tools/left.py` from `ROWS.tsv`: 190 tables, 231 rows without a kit of this machine). It does not know kits of other machines: 0x0125BE0C landed with C_CTCBASE_1. By group: CTC order 1: 4 tables (C_CTCLIST_1 and landed ones); CTC order 2: 57, all too short, 14 of them shot definitions; CTC order 3: 28; CTC order 4: 2; SCRIPT order 2: 1; SCRIPT order 3: 98.
- **What was tried and failed, per group:** `closing/D1/OPEN.md` and `closing/D2/OPEN.md`.
- **Claims to release or move:** `RELEASE.tsv` (766 lines: item, kit, action). 753 of them belong to drafts that rest in `state/RESCUE/CB3/in` and go with those drafts.
- **Drafts:** `closing/D1/drafts` (tools), `closing/D2/drafts` (C_CTCLIST_1, shot definitions, test tools), `drafts_later`.
- **SCRIPT order 3** (98 tables) has the same cure as C_SCRIPTSLOTS_1: rows on the shared script header, the constructor behind a `_CTOR` switch, the deleting destructor as a thin row of `Alloc`.
- **The work on this machine has ended (2026-12-25, order of the owner).** Five kits: C_CTCTAB_4, C_CTCPHYS_1, C_CTCTAB_2 landed; C_SCRIPTSLOTS_1 and C_CTCTAB_6 passed all gates and go to the queue. Nothing is running, no builder is at work, no half-built kit exists.
- First gate run of C_SCRIPTSLOTS_1: 0x00CDEC30 matched only with a swept flag, then plainly in eight single regrades and in the second whole run; cause not proved (probably one failed compile). `step4.sh` deletes its folder after a stop: keep it if this comes again.
- The full scratch folder is not saved: compilers, game files, census cache (58,960 rows at 77ca3dab43) and `orphan_cache` have to be made again on a new machine as `BRIEF_B2.md` says.

## Second start, 2026-12-27
- The owner gave the order in C's main session and confirmed it in this one: two builders work here again. The lines "ended" above are of 25 December.
- FullDecomp-C is merged and pushed; work trees at 4a1b914bfa. The container has kept its files: compiler 13.10.3077 answers, Fable.exe and the three PDB files are there, five rows PASS at 392f281cf5. No rebuild of the lane. Census filling in the background; old helper scripts in `keep/helpers_1225`.

| Kit | Builder | State |
|---|---|---|
| (research) | D1 | all 111 script tables measured, causes and plan of six kits in `research/PLAN.md` |
| C_SCRIPTBIND_1 | D1 | LANDED 4f218bf912 (gates at 215e173393) |
| C_SCRIPTCTOR_1 | D1 | LANDED 61ec294f53 |
| C_BANKFILE_1 | D2 | LANDED e7b5839dd6 |
| (research) | D2 | all 53 engine lines measured, causes and kits in `research/ENGINE_PLAN.md` |
| C_LEVELWAD_1 | D2 | LANDED b45427705c |
| C_ANIMPHYS_1 | D2 | LANDED e1bf454bb9 |
| C_INPUTCON_1 | D2 | LANDED (5d2d39e878) |
| C_FILEFONT_1 | D2 | LANDED 568427b6b8 |
| C_CWADFILE_1 | D2 | LANDED ef0014969c |
| C_GRAPHBANK_1 | D2 | version 2 LANDED 871759669c (gate at 0c7aad990f, sha 92dae733cf, 36 rows) |
| C_NAVSOUND_1 | D2 | LANDED (72025b57f7 notes it), 15 rows |
| C_ACTPTR_2 | D2 | passed at b0aa5ecb72, LANDED (stage files equal in the tree, 27 Dec). 0082cfd0 (new row, draft kept by D2) and 00778de0 (new row, not begun) wait for the owner's word on its 36 bytes in NEW_ROWS.tsv; nobody fills the column before; D2 writes both as normal C++ after its two kits |
| C_ACTPTR_3 | D2 | LANDED (15a693890a), 6 rows |
| C_APPEAR_1 | D2 | LANDED (94035fa070), 26 rows |
| C_SCRIPTREST_3 | D1 | LANDED (0a49340af6), 3 rows, none whole |
| C_HEROSOULS_1 | D1 | LANDED (2a1830cc78), 3 rows, all whole |
| screening of 83 script rows | D1 | `SCREEN_FILTER.tsv`. Next, count only: 14 CPredicate_And rows and 4 like them, and 00ce15e0 00d22880 00d38f70 00d701c0 00d93c30 00d95910 00df4be0 00e292c0; test first for a local class without its base. 00d21040 00d81c50 00da6d50 00da7830 00dce230 00e17840 wait (only with the inline region, not whole). 20 rows: no known form. The region gives ??_GCIsThingAlive 46, never 45; the way to 45 is ~CScriptThing declared only, in an object that does not write the thing's table. RESULT 27 Dec 22:5x (`SCREEN_AND.tsv`): none of the 26 rows becomes whole: no form gives ??_GCIsThingAlive 45 bytes and a called ~CIsThingAlive of 84 in one object; 00ce15e0 00d22880 00df4be0 are movie rows; 00ef5bc0 (3 to 1) and 00ef5c40 (4 to 1) get better with the And destructor written as in the homes. No kit from this list |
| 0x00751790 (lead) | open | very likely CTCLook::InitialiseConsoleVariables, no row; then g_bLookConstructedOnce 013bad59 is its static `initialised`. Would need a new row: open work, not now (C) |
| C_NEWROWS_1 | D1 | KIT_C_NEWROWS_1_GATES_PASS at 9cd96dfd8b, sha 36a6fe582b, in `kits/C_NEWROWS_1`; C stores it, A lands it |
| C_IPRIM_3, C_BILLBOARD_1, C_CLOTHSIM_1, C_PRIMHOMES_1 | D2 | NOT to be built: landed on 26 Dec in C_PRIMTAB_2 and C_PRIMTAB_3 |
| C_LOCALDETAIL_1 | D3 | LANDED (4d350a96f6), 7 rows |
| C_CAMPOINT_1 | D2 | LANDED (ed8e8b0c52), 2 rows |
| C_SHARED_1 (26 rows), C_SHARED_1B (27), C_SHARED_1C (24), then C_SHARED_2 | D3 | from C, before the C_HOMENAME kits: one name on several functions. Table `WIP/SHARED_1_NAMES.tsv`, accepted by C 27 Dec (00ea5130 00ecca10 to be proven first; 00a98600 00b840a0 two tries; 00c258d0 alone to CVector3). _1C: 14 CVectorMap rows, the std::sort homes 006a3f20 007441d0 006bf6a0 0081e090 0086dd20 00af3b70 and the Sort twins 0081e170 0086de70 00af3bf0 00cbdff0. _2: the 47 names with equal code of `agents/A/for_c/SHARED_NAMES.tsv`. C_SHARED_1 drafted (37 rows with 14 that come along); headers accepted by C 27 Dec 22:41; four MAY lines (00403510 0073cf70 0078df30 007936c0) asked of A, the GATE waits for them; 009aad20 is the tree's clear; may be built when the order pairs for 009d31b0 and 0076d7b0 are settled. _1: all checks through but the header readers and the trial 6b, then the build. _1B: 34 of 36 drafts done; asked C 27 Dec 23:0x for 00c4c440 00c4c7a0 00c3bf30 00c2d9b0, CQuestManager.h (CObjective behind a switch) and 0052dec0 0052d900 0052d940 0055bd50. C, 27 Dec 23:03: build _1; _1B = 27 + 00c2d9b0 + 0052dec0 0052d900 0052d940 0055bd50, without 00c4ceb0; text of CQuestManager.h first. 27 Dec 23:09: 00475dfa joins _1 (38 rows), D3 builds; headers of _1B accepted |
| C_MASTEROBJ_1 | D3 | KIT_C_MASTEROBJ_1_GATES_PASS at f1238c29f0, sha 653864d2ac, in `kits/C_MASTEROBJ_1`; C stores it, A lands it |
| C_HOMENAME_1, _2 ... | D1 | new list from C 27 Dec: `../TO_B2/HOME_WRONG.tsv`, 581 addresses whose landed home has a name that no PDB has; kits of about 40 rows, row list to C before the drafts. C, 27 Dec 22:53: count again at the current head, drop claimed rows and those of C_SHARED kits, sort by class family (one header, one kit), about 40 proven rows, list to C before the build. Row list `WIP/HOMENAME_1.tsv` (36 rows with 00693b30 and 00693dc0, no header edited; 00789ab0 failed its trial, 12 bytes for 8; six left for a later kit: 0045389e 004e001a 004e1367, and 009fc410 00a23b00 00b2ad90 with 009fc250) accepted and claimed by C 27 Dec 23:06; ten operator= turn pick-any (MAY lines asked of A, step 7d waits); rest of the free addresses in `WIP/HOMENAME_REST.tsv`. 27 Dec 23:26: 33 rows (008f8440 in; 0081e810 00aed050 009be2d0 009bfb30 007fc820 007fc8e0 to the next kit); C_ANIMENTRY_1 has to land before the build (00693b30 00693dc0 on the new CAnimationEntry.h) |
| C_ENGCLASS_1 | D1 | LANDED (8a7ca3c84c), 7 rows. 00415e50 stays as at HEAD (WIP/00415e50, ALIGN_EDGE.tsv). Later: the home of 009e9900 gets the CArray spelling in a kit that touches it |
| C_SCRIPTREST_2 | D1 | LANDED (ca8a895e8e), 3 rows; 00efeb60 is not whole |
| C_ACTTAB_3 | D1 | LANDED (91fe241669), 5 rows |
| C_QUESTSTRONG_1 | D1 | LANDED (ddffaca4fe), 6 rows |
| later rows | D2 | after C_GSITAB_1: 00712e40 00716b30 00716de0 take DefaultCameraTagIndex (01380c34) and CameraLine (013bad00); 007e8870 (local parameter classes). 00778de0 (CTCDNavigationSeed::Create) has no row and waits for the owner like 0082cfd0 |
| C_CTCPLAIN_1 | D2 | LANDED 16307bd522 (54 rows, 23 tables; gate at 8cd7885f04, sha b7692643b0) |
| C_CTCPLAIN_2 | D2 | LANDED (1fbc4bd62d notes it), 18 rows |
| C_COMBATACT_1 | D2 | LANDED (3ccba952da), 28 rows |
| C_ACTPTR_1 | D2 | LANDED (37e2dd2436), 83 rows |
| C_ACTBASE_1 | D2 | joined with C_ACTPTR_1 |
| C_SPAWNEDHDR_2 | D1 | LANDED 10e12365a1 (gate at ac767696ae, sha 0f6500f816; 101 rows, 98 right) |
| C_SPAWNEDHDR_3 | D1 | LANDED 3b1026f123 (gate at 1914142b2f, sha 3092ffafb7, 101 rows, 99 right) |
| C_SPAWNEDHDR_4 | D1 | LANDED d7705c37a7 (gate at 78ba56a260, sha be98f1f3cd; 101 rows, 98 right) |
| C_SPAWNEDPROC_1 | D1 | LANDED (02532c56dc), 37 rows |
| C_THINGDTOR_1 | D1 | LANDED (d1cae12243), 12 rows |
| C_SCRIPTBASE_1 | D1 | LANDED (54424843b0), 4 rows |
| free rows for D1 (C, 27 Dec 17:21) | D1 | 00d22880 00d71b30 00d9feb0 00da4e30 00df4be0 00df80b0 00e0f4e0 00e386e0 00e7f1f0 00ef87d0 00efeb60; from CB2 00d29db0 00d2a180 00ef3f00; 00ce15e0; (006e7150 006e7740 006e7d50 went to CB1, 27 Dec 18:02); a fresh look at ??_GCIsThingAlive 0x00CDF160 on sample rows, figures to C |
| C_SCRIPTREST_1 | D1 | LANDED (d50263bf8c), 7 rows. 00e0f4e0 waits until A has taken the two member bindings of NullCoord out, then goes with 00e386e0 (header needs a new claim) |
| 00e386e0 CChestHidingAssassin::Main | D1 | own function equal, 4 tables right, test written; waits for a pair in link_order_first.tsv (home 00ef7ab0 before 00e386e0; asked C 27 Dec 19:00) and for company (00e0f4e0). The other free script rows are out: SCRIPT_LEFT.tsv |
| second kit of free rows (plan) | D1 | one proper try each: 00d22880 00df80b0 00efeb60 00d71b30 00da4e30 00e386e0. Open, not in a kit: 00d29db0 00d2a180 (movie handle destructor), 00ef87d0 00ef3f00, 00d9feb0 00e7f1f0 (their constructor rows 00d9e930 00e7ef70 must go to the shared headers first) |
| C_SCRIPTPRED_1 | D1 | KIT_C_SCRIPTPRED_1_GATES_PASS at c6c8d4fc65, sha 5bcb5a795d, in `kits/C_SCRIPTPRED_1`; C stores it, A lands it |
| (slot 0 research) | D1 | handle solved (`research/SLOT0.md`): take the `_OUTOFLINE_DTOR` switch out of the row; proof row 00dc7490 repeated by the coordinator; kit proposed to C. Movie and thing open |
| C_SCRIPTSPAWN_1 | D1 | LANDED 447e579f59 |
| C_SCRIPTHANDLE_1 | D1 | LANDED 2727826d79 |
| C_SCRIPTHANDLE_2 | D1 | LANDED |

- Both builders started on 2026-12-27. Order of the owner in this session: when a builder ends, start a new one on what is left of `RESTART_SCRIPT.tsv` and `RESTART_ENGINE.tsv`, so that two keep working, until the lists are done or the owner stops it. A successor goes on from `STATE_D1.md` / `STATE_D2.md` in its lane.
- Drafts of kits that wait: `drafts_wait/KIT` (inputs of the builders). Tools of this round: `tools/calltgt.sh`, `tools/thinof.sh`, `tools/gate1.sh`.
- **Overlaps (C, 2026-12-27):** before a draft, look for its rows in `state/RESCUE` (CB1, CB2, CB4, coordinator/research/RESTING.md) beside claims and p7_inflight. A table kit goes before a resting name kit (C_SIG_*, C_R3HDR_*, C_R3PLAIN_4, C_R2PLAIN_*, C_CALLERNAMES_5, C_ALLOC_1..3, C_USENAMES_2, C_CONSOLE_1): take the row and its proven names, and write "row X taken from kit Y" into PLAN.md. Ask C for rows of the waiting table kits: C_CTCLIST_1 C_HEROCOMBAT_1 C_HEROEXP_1 C_STATICS_2 C_PGUIDEF_1 C_PSCTAB_1 C_CLOTHSIM_1 C_SHAPES_1 C_QUADRICS_2 C_IPRIM_3 C_BILLBOARD_1 C_PRIMHOMES_1. 00479574 004dcedd 004edf0a stay with C.
- **README rule (C, 2026-12-27):** every home whose selection changes is named in the same line as the word "pick-any" (C's store step reads line by line).
- **Count of right tables (A, 2026-12-27):** a table counts as right only when the names of all slots fit and no copy that the table uses differs from its home. Before an unused copy is called harmless, look up home and row in link_order.txt: the home must stand first.
- **`??_GCIsThingAlive` (home 0x00CDF160, 45 bytes): cause found (D1, 27 Dec).** 231 rows use a wrong copy; list with sizes and tries in `THING_ALIVE_LEFT.tsv`. The right 45 bytes together with 84 (`??1CIsThingAlive`) come when one source holds two functions: an earlier one where a plain `CIsThingAlive(Me)` is destroyed inline, and a later one that calls the destructor (0x00E1E7A0: CAttackingBandit and CTraderToEscort). A row with one function that calls `??1` (160 rows) cannot reach it alone. C, 27 Dec: whole wrong tables first; curable rows (ten with own function equal) only inside a kit or when nothing else is wrong; 00d33280 is free for D1 and goes into one of its next kits. No row takes a second function without C's word.
- **Movie handle's `??_G` (home 0x006E7BD0, 87 bytes): cause found, question closed (D1, 27 Dec, 25 compiles).** It comes out right when some function of the object calls `~Movie` (0x006E7B80) out of line; functions that only call 0x006E7AB0 give 46 bytes. 196 rows in `MOVIE_LEFT.tsv`: 96 call both, 89 only 006e7ab0, 5 only `~Movie`, 6 neither. The 89 (with 00ce15e0 00df4be0 00d22880 00d29db0 00d2a180) wait for the whole-file form of the scripts; for the 96 no form of the own function was found (D1 8 rows, CB2 10 rows). One more condition: the body of 0x006E7AB0 must be visible, and it changes the own function; see the head of the list. ALL movie rows rest. A never-called helper (C's idea) makes the copy right but the own function then calls ~Movie: 3 of 3 rows not equal.
- **Loop macro of the original (D1, 27 Dec evening):** `if (false) { } else for (...)` halves the compiler's estimate of a block and decides which destructors are expanded. Solved 00efeb60 (natural, but ??_GCIsThingAlive stays wrong as at HEAD). Method, table of 28 screened rows and scripts in `WIP/DONOR`. It cures no further row; open is why Fable.exe calls a member nested in another expanded one (~CScriptThing in ~CIsThingConscious, the counted pointer in ~Movie). The class records were compared too: no cure, the movie rows rest for good (C, 27 Dec).
- **Script list, recount of 27 Dec 14:15 (strict rule):** 96 of 111 lines closed. Causes in all script rows: ~CSpawnedFuncBase 343 rows (proven), ??_GCIsThingAlive 233, ??_GCIsThingConscious 32, movie ??_G 180 (no cure), handle ??_G 69, ??_GCScriptThing 46 (no cure), SuspendableProcess 25. Order agreed with C: SPAWNEDHDR kits, then SuspendableProcess after one more proof row, then ONE trial for the predicates with the local classes.
- **Engine list (D2, 27 Dec 14:20):** 51 of 52 tables right with C_CWADFILE_1, C_FILEFONT_1, C_GRAPHBANK_1 and C_NAVSOUND_1; open 0129ab38 in 009a4e40.
- **New list for both (C):** `../../OPEN_TABLES_2026-12-27.tsv`. D2: rows 0x00727000 to 0x00B10000 in no kit (about 90; not 007d5ad0 007d7520 00762090 00762110, not C_PSCTAB_1); first a plan by family, no build. D1: script rows from 0x00CB0000 after the C_SPAWNEDHDR kits. C's own builder has everything below 0x00727000.
- **D2's plan for the new list, agreed with C (27 Dec 14:40):** 77 rows, 69 tables, all measured as open. Kits: C_CTCPLAIN_1 (about 28: components on CTCBase, 009002c9, 009a4e40, 0077cd30; being drafted), C_COMBATACT_1 (24), C_ACTPTR_1 (scripted-control actions, CTCParamsPhysicsBase, pointers, and from CB1 the talk actions 00712df0 00714d30 00717950 00717bc0 00717e60 with neighbours 007190c0 00713240 00718d90 0071a530 0071a5a0 0071a500 00718840; two kits above 45 rows), C_APPEAR_1 (16), then one by one 00891d50 00850410 009e99c0 00b0f310 00900241. Neighbours of ours below 0x00727000: 004dabbc with 004dac1a, 00715710, 007158f0; 004cbfb0, 006a06e0 and 00713140 only after a word to C.
- **Rules for it:** C reads every new header before the first build that uses it (members, virtual functions, slots, proven size, differences to the PDB named); look into `rebuild/include/engine/_quarantine/` before calling a header new; a switch in CTCActionUseBase.h or CCombatAction.h only after a word to C.
- **Check for every kit from 27 Dec on (A):** `agents/C/tools/access_def.py ROWSFILE OBJDIR` on the built objects, exit 0; its line goes into the README.
- **Step before a kit goes to C (27 Dec 16:38, C):** rows on the lists of A's editors ED1 to ED4: `tools/edhits.py ROWSFILE` (claim lines and WIP files) and, on the built objects, `tools/edplan.py ROWSFILE OBJDIR` (planned name edits done or not, and why); result in `ed_hits/KIT.txt`, hits to C with the kit. Before each gate compare the stage list with those of kits that are queued or stored.
- **Editors ED1 to ED4 have ended (C, 27 Dec 21:11):** a row on their lists may be taken when a kit needs it; send C the address, C writes the claim line. A hit of `edhits.py` is a note from now on, no stop, as long as the claim is there.
- **Another step before the sha (27 Dec 16:56, C):** what the README says about tests must agree with the `_test.cpp` lines of FILES.tsv. Done for all 21 kits in `kits/`.
- **Another step before the build (27 Dec 17:05, C):** read the HOME_NAME lines of vtgate2 on the trial objects: homes of the tables with an old name go into the kit as thin rows, the rest is named in the README.
- **Rule for tests (27 Dec 17:36, C):** a test asks nothing of freed memory, neither `_msize` nor its content. The test has its own `free` or `operator delete` that notes the block (freed exactly once). `_heapwalk` does NOT work under Wine: small blocks are no entries of their own (D2, 27 Dec), so the landed test of 0x00758B00, which uses it, may see too little. Proof for a kit: run its tests with freed blocks filled with 0xDD.
- **Inline controls ARE allowed** for a residue that is only an inline decision (owner, 2026-11-08, EXTRA_RULES.md line 136; it overrides the ban of 2026-11-02): plain C++ first, then /d2inlT<N> or /d2inlS<N> per row, then a scoped pragma or header switch; marker `// Inline-budget:`. So 00f051d0, 00ef3f00, 00ef87d0, 00da4e30 and the movie rows are looked at once more (D1, 27 Dec 20:41); "rests for good" further down is void for them. The device is marked in the SOURCE of the row (README alone is not enough), also when it is an existing header switch, and the flag is tried first (C, 27 Dec 22:11).
- **Flag search done (D1, 27 Dec):** /d2inlT 1 to 800 and /d2inlS 1 to 200, 202 values each: 00f051d0 forms 2 and 4, 00ef3f00 (nearest 544 for 547), 00df4be0 with ~CCountedPointer in sight: 0 equal. 00df4be0 with it declared only: 26 equal, but equal without a flag too, and its ??_G has 46 bytes: no gain. Movie, handle and map cost the same at an exit, so no value expands ~Movie alone; 00d32630 rests on that trace, not compiled. A count of zero counts only when the scanner found the function by name in every object. Every scan also needs one value whose result is known (C).
- **One region instead of six (D1, 27 Dec):** `inline_depth(0)` round the definition of ~CIsThingAlive alone, with ~CScriptThing in sight, gives 00da4e30 (1,389) and 00d71b30 (1,453) equal; the used ??_GCIsThingAlive is then 46 for 45. Reason: ~CScriptThing scores 63 in ??_GCScriptThing (must be expanded) and in ~CIsThingAlive (must be called), so no flag value does both. Lead: 71 rows have that destructor expanded; tried on two only.
- **egor_obj_functions.tsv:** compare proc_name, not decorated_public; folded functions share the public name of their address (27 Dec). **HOME_CHANGE.tsv:** a kit with a strong home that turns pick-any (no ??_G, no template member) must have the file; land_check skips the step silently without it. **Order pairs** for unused differing copies must be in link_order_first.tsv BEFORE the build. access.py, alltests and pdbname.py run on the trial objects before every build.
- **Strong or pick-any is read from the source lines (A, 27 Dec):** `coordinator/srclines.py FableWin.pdb FableWin.exe ghidra_out/fablewin_obj_functions.tsv 'Class::Function'`. A line in a header means inline (enough for a MAY line); in the .cpp in line order means strong. The place in Fable.exe is no sign any more. The offsets per line inside a function also show which statement a piece of code belongs to (00ef87d0, 00d71b30).
- **/alternatename does nothing for a name that the C library defines** (malloc, free, operator new and delete ...; C, 27 Dec): the test then checks nothing there and stays green. It has to define the function itself, with a control. Tool `../TO_B2/altname.py`, over the tests of every kit before its sha.
- **PDB sets (C, 27 Dec):** Ego_d has every name that FableWin has: a name in FableWin counts as two sets, write "FableWin and Ego_d".
- **No specialisation in a row for a copy that nothing uses** (C, 27 Dec): the plain row, a DIFFCOPY line with the emulator run, and the order pair. Before the build also leafeq.py on the trial objects and the predicted tracker moves (EXPECTED_MOVES.tsv).
- **Look every new kit name up in the SHIPPED.tsv lists** (agents/C, agents/B) before the first build: store and queue refuse a name that has landed once (C_SUMMONER_1, 27 Dec).
- **Homes that only a `// Leaf:` line names (C, 27 Dec):** 23,058 rows have a Leaf line but no line in self_symbols.tsv, so a copy check by that table alone misses differing copies. `../TO_B2/homes/homes.py` over the trial objects before every build.
- **Shared trees are read-only** (wt_gen, wt_coord, wt_census): a trial writes only below its own lane, and its script stops when a target lies outside. On 27 Dec 23:17 a cached path table let a trial overwrite 29 files of wt_gen; restored after three minutes.
- **When a test fails in a gate:** leave the gate's folder (`lanes/GATE/run_KIT`) as it is, run the `.exe` once by hand and write down return code and text before anything else. No second run of a gate until green without a cause or a repair. The folder of the stopped gate of C_NAVSOUND_1 is kept, copies in `lanes/GATE/flaky`.

## 27 Dec 23:36: terms from C, passed on to both builders
- C_NEWROWS_1 (D1): header text accepted, only the two rows 0082cfd0 / 00778de0 and the one switch in CTCDNavigationSeed.h; column script stops on a difference or a missing binding, tested with a wrong object; the three conditions of the owner on top of the README; form of NEW_ROWS.tsv as in C_MISSROWS_1.
- C_SHARED_1 (D3): six unused outside copies accepted; landing switch SHIP_UNUSED_OK=1; after the gate copy keep_KIT/OUTSIDE_COPIES.txt to logs/OUTSIDE_COPIES.txt in the kit folder. Next: sha from D3, my reading, C, gate.
- C_HOMENAME_1 (D1): 33 of 33 drafts equal; waits for the landing of C_ANIMENTRY_1.

## 27 Dec: C_SHARED_1 stage 44c7520cf9 read, back to D3
- Good: names, six outside copies, access letters, altstage, claims, base. Not yet sent to C.
- Open: 00a98600 00b840a0 009a7b70 0076d7b0 use header switches with __declspec(noinline) that are new to them and not marked in the source; order plain C++, flag, keyword; every switch not needed goes. New sha follows.
- Reading rule: `grep -E 'NOINLINE|OUTOFLINE|EXPANSION'` over the rows of a stage and compare with HEAD; declaration-only switches are fine, noinline ones need `// Inline-budget:`.

## 27 Dec: C_NEWROWS_1 read, sent to C
- Stage 36a6fe582b0b1ce16b548243942e50dc22103e30, base 3e588b68161f; 2 new rows, 1 header; I repeated the bytes column from the objects: equal. In B2/in/C_NEWROWS_1. Gate after C's yes.
- C_NEWROWS_1: KIT_C_NEWROWS_1_GATES_PASS at 9cd96dfd8b, sha 36a6fe582b, in kits/C_NEWROWS_1; C stores it, A lands it. Next for D1: C_HOMENAME_1 after the landing of C_ANIMENTRY_1.

## 28 Dec 00:10
- C_ANIMENTRY_1 landed (43cd94fe35): D1 builds C_HOMENAME_1 (33 rows) on the new tip.
- C_SHARED_1 (D3): rebuilt without unneeded noinline switches (00a98600 00b840a0 with /Gr); pre-check runs; sha to come.
- C_SHARED_1B: fable_algorithm.h v2 accepted by C (comment names six rows and says the compiler keeps __find 0052dec0 out of line).
- C_MASTEROBJ_1: 16 rows (00c1da30 with it, 00c1b030 not) and 30 unwind rows without text change. Accepted by C: SFileReply with constructor, IUserCallback novtable, no CAsyncFileReader.h but CAudioFile::ReadRemote behind FABLE_RETAIL_CAUDIOFILE_READREMOTE. I retraced the chain 00c17640 to 00c3bf30 and the slots: right. Open work: CAudioFile is probably PKCFile (C plans a kit).
- C_NEWROWS_1 LANDED (cb6a03c93c); stage files and the bytes column compared: the same.
- C_SHARED_1 stage 20330121f0bacdd5bc6705129c464b2e3b970197 (base 7018e0d698) read, good, in B2/in/C_SHARED_1, sent to C 28 Dec 00:15; gate after C's yes; afterwards keep_C_SHARED_1/OUTSIDE_COPIES.txt goes to logs/. Landing switch SHIP_UNUSED_OK=1.
- C_SHARED_1C: 24 rows equal; asked C: 006a3d30 00743ec0 00743430 0073d720 006bf480 0086da30 0086cff0 00af3700 (made-up names of sort helpers) into the kit or open work.

- READING RULE (C, 28 Dec): run `python3 B2/tools/localmodel.py TREE ROWS...` over every stage: a class, std helper or operator a row writes itself although a shared header has it. "0 new models" of the model check does not see one that stood at HEAD. C_SHARED_1 20330121f0 goes back once more for 008df3a0 (engine/CCreatureAction_ScorpionTailPlunge.h), 0076cc00 (std::find), 0076d7b0 (operator==); then gate at once.
- C_SHARED_1B grows to 45 rows (0058119b 005b27d6 005bbb34 005cc31b 005d8730 005aecc0 005cd074: copies of __distance and of ??_GCAction made right), claims asked. C_SHARED_1C: eight helpers yes, 00743b70 equal; final list to C for the claims.
- C 28 Dec 00:26: 1B yes, 45 rows (005aecc0 first without its two __distance specialisations); 1C yes, 33 rows, fable_containers.h switch accepted, build only after C_FILLINSERT_1 (CB2) has landed. Order D3: SHARED_1, 1B, MASTEROBJ_1, 1C.
- C_HOMENAME_2 (D1, next): 19 rows, 13 header texts in drafts_wait/HOMENAME_2_HDR, asked C 28 Dec; 007fc6f0/007fc710 same bytes, order from the PDBs only. C_HOMENAME_1 waits for build.lock.
- C_HOMENAME_2: C says yes to all 13 headers, rows claimed (28 Dec 00:36); conditions sent to D1 (kraken pair: second leg from FableWin; skipped offsets; friend marked as inference; SetPhase private).
- NEW CHECK for every kit (C, 28 Dec): TO_B2/testinc.py TREE KITFOLDER before the sha; run the listed outside tests on the stage, output in logs/.
- C_SHARED_1 stage 3bf90dfa81cc534daf9b27f162063c4c58297bd9: difference to 20330121f0 only 008df3a0, 0076cc00, README, FILES.tsv, DIFF_KINDS; testinc 0; gate started 28 Dec. C_SHARED_1B: wrong used copies 14 at HEAD, 0 in the kit (005b43a2 cured too).
- C_SHARED_1: KIT_C_SHARED_1_GATES_PASS at 7f07c9d28f (second run; the first stopped at step 5 because the README had lost its two "Cures tried for" lines), sha 3bf90dfa81, in kits/C_SHARED_1 with logs/OUTSIDE_COPIES.txt; landing with SHIP_UNUSED_OK=1. READING RULE: each DIFFCOPY_REF line needs its "Cures tried for" line; the pre-check does not reach step 5.
- C_SHARED_1 stored by C (5bc847eefa), waits for A. FORM RULES from C: (1) the README paragraph with "pick-any" names EVERY home whose selection changes by address (SELECTION_CHANGE lines of land_check.log, step 7d); (2) DIFFCOPY_OK lines of outside copies: "- home 0xHOME SYMBOL: 0xROW. The home has N bytes, the copy M ... Nothing in its object refers to it ... Copy sha1 ..."; (3) hand-written README sections belong in the file the README is made from.
- C_HOMENAME_2: two more rows asked (009fbfb0, 009fc020); C_HOMENAME_1 builds on 5beab6b15c.
- C_SHARED_1 reviewed and queued by A (b27e5fc195). C_HOMENAME_2 fixed at 23 rows. For C_SHARED_2A: 009ac870 as thin row of 009a7b70 under its real name (??_ECBankFileManager slot 0 of 0129b018, claimed), and the six callers of 0070b8a0 (0070b8f0 0070b990 0070b9b0 0070b9e0 0070ba00 0070ec30). NEW LIST: agents/C/state/LEAFHOME_COPIES.tsv, every wrong used copy in all rows; cure those of a row that is changed anyway.
- 28 Dec 01:16: 005b43a2 stays in C_SHARED_1B with three strong bodies (old LNK2005 debt, 945 equal; declared only 1,015 / 995 / 987). Later kit C_GETSUBDEF_1 after C_SHARED_2A: homes 005935c4 0057ff92 0042af3c and 14 rows to pick-any (addresses from D3, then claim). 2A rows claimed. C reads the other 29,803 landed rows for wrong copies (pick-any or strong) in the background: no hand search before that list.
- C_GETSUBDEF_1 rows (claim asked): 005935c4 0057ff92 0042af3c | strong 00659164 0071da70 007744a0 00811470 008115a0 008ed1f0 | pick-any other code 005d66ba 007327f0 00746860 0076c8a0 0076c9a0 007b7b60 007cbdc0 | 005b43a2.
- C_SHARED_1 LANDED (d2e70a26f9), stage files compared with FullDecomp: all 83 the same. FullDecomp-C at f555fff073.
- C_HOMENAME_1 stage c36ef97b9c read, good but 007c3070 (GETSUBDEF_NOINLINE unmarked): back to D1 for that row only, then C. C_HOMENAME_2 may be built when strongdef_check over its 23 rows is clean.
- C_HOMENAME_1 stage df29c74f95d3afcb6abd7a2a61deafb3bef3d40a (007c3070 without any switch) in B2/in, sent to C.
- C_HOMENAME_1 df29c74f95 accepted by C, full gate runs (28 Dec 01:33).
- C_SHARED_1B: 44 rows now: 005b2779 in, 00428d39 and 0053e880 out (12 unused outside copies behave differently from ~CAction's home; must not be excused). New kit C_ACTIONDTOR_1, 16 rows, all claimed: 00428d39 0053e880 00549b20 0054b4b0 00558e10 0055b040 00601310 006096e0 0060c900 0060eeb0 0061b610 0061e6d0 00622a00 00626110 00626750 0053e4e0 (switch FABLE_RETAIL_CACTION_ORIGINAL_DTOR_DECL_PASS26, size mode first).
- Order D3: MASTEROBJ_1, 1B, ACTIONDTOR_1, 1C (after C_FILLINSERT_1), 2A, GETSUBDEF_1.
- C_HOMENAME_1: full gate at 7a562ac592 stopped at step 3d: 009bae10 (landed, local class with inline Init) defines the old name of 009baa10. It joins the kit (34 rows), claim asked; new sha, then whole gate again.
- READING RULE: the pre-check reaches neither step 3d (kit/orphan_check.py) nor step 5 (Cures tried lines): both are run by the builder before the sha.
- C_HOMENAME_1, 34 rows, stage a09787082ba851c25311947dfb8f3c510fd38f0a: difference to df29c74f95 read (009baa10, 009bae10 and its test); full gate started again.
- C_HOMENAME_1: KIT_C_HOMENAME_1_GATES_PASS at 9cbcf46579, sha a09787082b, in kits/C_HOMENAME_1; C stores it with the override for four unused copies.
- C_MASTEROBJ_1 (28 Dec 02:39): step 6 stops because novtable removes the extra table ??_7IUserCallback from 00c32060 / 012141c0 and vtbetter.py knows no "emitter none". No untrue VT_GONE lines. Decision C: novtable behind a switch, off by default, set only in 00c62e60; the other two keep HEAD's table, open work; header text to C before the build. Rule for such tables: asked of A.
- C_MASTEROBJ_1, final (28 Dec 02:46): way D (switch FABLE_RETAIL_IUSERCALLBACK_NOVTABLE only in 00c62e60), no VT_ACCEPT lines. A's proof "no one-slot table in libpk" does not hold: 012b328c 012b329c 012b400c 012b4020 012b4d30 012b4d38 012b7d60 and 012b3420 are one-slot __purecall tables with constructors 00c1c7a0 00c1d760 00c26750 00c26d50 00c311b0 00c311e0 00c465a0 (no rows). Never write "Fable.exe has no such table" there; open work.
- C_HOMENAME_1 queued by A (cc1c1eb397).
- C_HOMENAME_1 LANDED (7427904d05); all 68 stage files compared, the same.
- C_HOMENAME_2 stage 4410e80394a080f51af644e76487df5e4c0655ad (base a0692e65fb) read, nothing to mend, in B2/in, sent to C. Next names kit: 009bf7e0 009be340 009be380 009bfb30 in one file; 007fc800; 00789ab0 0042e3ce 00aecf90 004fa860 (trials); 0040f390.
- C_HOMENAME_2 accepted by C, full gate runs (28 Dec 03:02). C_HOMENAME_3 (D1): 13 rows, trials equal; five decisions asked of C (drop /EHsc in the display manager file; 009c0e50 009c1050; 0040f390 pick-any; ConvertFromOld 004fa860 004fa7f0; two headers).
- C_SHARED_1B: 43 rows (00c5edf0 out: its class table would be new and wrong). Later kit C_SALOUTKS_1: 00c5edf0 00c5e630 00c5ead0 00c5e2a0 00c5ed80 00c5ed90, claims asked.
- C_HOMENAME_2: KIT_C_HOMENAME_2_GATES_PASS at 423e8944b8, sha 4410e80394, in kits/C_HOMENAME_2; C stores it. C_HOMENAME_3 builds after its landing.
- C_HOMENAME_3 (D1): 14 rows (007fc730 as 14th), all four header texts accepted, 004fa860 / 004fa7f0 pick-any (MAY lines of A); build after the landing of C_HOMENAME_2. EHSC_ROWS.tsv: 0065a5bb 0081e9c0 0090df60 0090dfb0 lose /EHsc when a kit touches them; 0075a530 00724630 keep it. Open: 009be980 InitVirtualPixels private.
- C_HOMENAME_2 LANDED (83dbbb7881), 59 stage files compared. C_HOMENAME_3 may build. C full run over all rows done: LEAFHOME_COPIES.tsv; 69 used GetSubDef/GetDef copies are strong definitions under the home name (LNK2005): C_GETSUBDEF plan with kits of 15 to 30 rows, lists to C before any build (D3).
- C_MASTEROBJ_1: 17 rows, 00c4a3b0 joins as caller of 00c3bf30 (sha 6e14612523 is void); build again. C_HOMENAME_3: go for the build.
- BUILD RULE (28 Dec): before every build list the callers of all renamed homes from reloc_bindings.tsv, the sources and the call index; each landed caller is in the kit or has the new name.
- 28 Dec 03:33, agreed with C: C_MASTEROBJ_1 fixed at 17 rows (00c1df70 with 00c1d950 00c1b030 in a later small kit; trial equal, needs the novtable switch). C_SHARED_1B fixed at 43 rows; 99 landed rows with stand-ins for 0042a34e (53) 004292c0 (39) 0099b720 (5) 004aa840 (2) are old debt: caller kits after the 69 lookups, first 0099b720 and 004aa840, then rows that DEFINE the stand-in.
- The caller rule means homes whose name the kit CHANGES; other stand-ins in outside rows are old debt.
- Order D3: MASTEROBJ_1, SHARED_1B, ACTIONDTOR_1, SHARED_1C (after C_FILLINSERT_1), SALOUTKS_1, SHARED_2A, GETSUBDEF plan and kits, caller kits.
- Plan for the lookups defined twice (D3): GETSUBDEF_PLAN.tsv, 57 rows + 7 pick-any rows in three kits; trials equal for five types; question to C where the text stands (advice: once per type in the shared header behind a new switch). Not in the plan yet: 007744a0; 008ccd70 is in C_COPYHOME_1 (CB2). C_HOMENAME_3 waits for the build lock (58 landed copies of vector<char>::erase equal the new home, not 16).
- OWNER'S RULE (28 Dec, passed on by C, word for word): "Yes, make sure you check whether retail has multiple under the same name before you mark as wrong copy". For every copy called wrong or replaced, in the README: (1) which address Fable.exe calls at the row's own call, (2) overloads of the name in the PDBs, (3) whether the name has more than one home. (1) and (3) for the 252 strong copies: agents/C/state/COPY_CALLS.tsv. Equal bytes elsewhere prove nothing, the call target decides.
- C_COPYHOME_1 landed (4a6b472ce5). C_HOMENAME_3: 12 rows (007fc800 007fc730 out, R1c asked).
- Lookup plan accepted by C (28 Dec 03:49), all rows and 15 homes claimed: text from the ONE template in engine/CDefClassBase_GetSubDef.h; existing _SIZE_BODY switches first, new <CLASS>_SIZE_BODY only where none exists, no new noinline; same for GetDef in CDefinitionManager.h; homes to pick-any in the first kit that touches them, README names outside strong copies and the link's behaviour; header text to C before the first build; 008ccd70 stays in kit 3. Kit 1 after C_ACTIONDTOR_1.
- Lookups, linker test: homes as shared template plus explicit instantiation (pick-any, equal); a home is free of LNK2005 only when its last strong copy is gone. Eight EQUAL strong copies are in no table: 0041e6d3 008c0900 008f3100 (0042b1a6), 0041e6d3 (0042af9e), 0041d8e7 (0042b312), 005850fd (0057ff92), 00646dbd (0042b040), 007744a0 (0042af3c): kits 2 and 3, claims asked; 0041e6d3 read again at the new head.
- DOUBLE_DEFS_2026-12-23.tsv (A, on FullDecomp) compared with the three lookup lists: for our 15 homes only 009041a0 (GetDef<CExpressionDef> by name, home 00593666, equal, source changed since) is missing: read again, kit 3. Order of C: the 148 differing first, then the other differing, then the 104 and the 19; equal ones only along with a row that is in a kit anyway.
- LOOKUP_CHECK.tsv: strong lookup copies of 23 Dec outside our 15 homes; D3 reads the selections at the present head (cured, or strong and unused); no kit before the three planned ones. 009041a0 claimed for kit 3.
- LOOKUP_CHECK_RESULT.tsv (D3, 4a6b472ce5): 38 of 42 pick-any, used, equal; four strong, used, equal: 0064bfba (00655d28) 007d3820 (007d4bd0) 007d8570 007d8e20 (007d9a80): along with their rows only. 009041a0 clean, claim released.
- C_HOMENAME_3, 12 rows, stage 08d1f5a3a544d0c5fc30bea7fba63c22aa586fac (base facc33723d) read, in B2/in, sent to C. D1 takes C_GETSUBDEF_1 (23 rows, home 00485815) from D3, header text first; beside it trials for InitVirtualPixels 009be980 009bf160 009bf220 009c0e50.
- C_HOMENAME_3: KIT_C_HOMENAME_3_GATES_PASS at 3c2119c09e, sha 08d1f5a3a5, in kits/C_HOMENAME_3; C stores it. After its landing: C_DISPLAYPRIV_1 (009be980 009bf160 009bf220 009c0e50, private in all three PDBs).
- C_GETSUBDEF_1 (D1): 23 of 23 rows and copies equal in trial; header texts in drafts_wait/GETSUBDEF_1_HDR and DISPLAYPRIV_1_HDR, asked C.
- C_GETSUBDEF_1 and C_DISPLAYPRIV_1: header texts accepted (28 Dec 04:17); trial of 00963640 GetPFirstThing with CThingSearchTools.h first; 006aeb10 candidate for the MAY list; no copy of EqualsCaseInsensitive may stay in 006aeea0.
- C_GETSUBDEF_1: 006aeb10 joins as pick-any with its own file (24 rows) once A has put it on the MAY list, else 22 rows without 006aeea0. C_DISPLAYPRIV_1: fourth caller of 009be980 is 009bea10 (SetVirtualCoordsAsResolutionIndependant, no row, owner decides on new rows).
- C_HOMENAME_3 LANDED (96d7ac6293), 28 stage files compared, the same. 006aeb10 on the MAY list (ebc7adebec): C_GETSUBDEF_1 with 24 rows. C_DISPLAYPRIV_1 may be built.
- C_MASTEROBJ_1, 17 rows + 37 unwind rows, stage 653864d2acac3e9178ee1d1fa5191dbfd7c37cd2 (base 4a6b472ce5) read, in B2/in, sent to C. Then C_SHARED_1B (pre-check through, closing checks run).
- C_DISPLAYPRIV_1, 4 rows, stage f38b5cd0985937ec1449228206a04a836d161793 (base f531a6f0bd) read, in B2/in, sent to C. D1 goes on with C_GETSUBDEF_1 (24 rows).
- C_MASTEROBJ_1 accepted by C at 653864d2ac; full gate runs (28 Dec 04:51). Open: eight unwind rows (01214e90 01214e98 01214ea0 01214ea8 01215ff0 01215ff8 01216000 0121600b) keep the parent's old name in a comment, for the next kit that touches them.
- C_SHARED_1B, 43 rows, stage 82d52e0a22f2fd2a10b422042d95cee1a996c856 (base 4a6b472ce5) read, in B2/in, sent to C. After MASTEROBJ_1 has landed: line 00c4ceb0 out of EXPECTED_MOVES.tsv, pre-check on the new head, then the gate. D3 goes on with C_ACTIONDTOR_1.
- C_DISPLAYPRIV_1 accepted at f38b5cd098 (gate queued after MASTEROBJ_1), C_SHARED_1B accepted at 82d52e0a22 (gate after MASTEROBJ_1 has LANDED, 00c4ceb0 out of EXPECTED_MOVES, README 178/179).
- C_GETSUBDEF_1: 00707930 joins (one file with 007079e0; else 007079e0 leaves). 005b36e9: GetPos strong as at HEAD, unchanged check decides whether it stays. No exception in the clash check (line6.sh). From now on name rows of A's lists ED1 to ED4 when a kit goes to C.
- C_MASTEROBJ_1: KIT_C_MASTEROBJ_1_GATES_PASS at f1238c29f0 (first run), sha 653864d2ac, in kits/C_MASTEROBJ_1; C stores it. Gate of C_DISPLAYPRIV_1 follows by itself.
- C_ACTIONDTOR_1: 14 rows (00428d39 and 13 with the landed switch CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY); 0053e880 0053e4e0 out (open work). C_GETSUBDEF_1: seven more rows join (00811470 008115a0 005d66ba 00664ba0 006de8c0 0072f170 008af850), all claimed; 005b36e9 waits for a real cure of its GetPos copy; the lane check stays unchanged (a change needs the user).
- C_GETSUBDEF_1: all seven equal in trial; 005b36e9 cured (GetPos only declared, named local for the start of the list), 32 rows. Second header text drafts_wait/GETSUBDEF_1_HDR/GETSUBDEF_1_HEADERS_2.diff asked C.
- C_DISPLAYPRIV_1: GATES_PASS at 92404b5764 (first run), sha f38b5cd098, in kits/C_DISPLAYPRIV_1; C stores it.
- C_SALOUTKS_1 (D3): five changed rows 00c5e630 00c5ead0 00c5e2a0 00c5ed80 00c5edf0 (thin row of 00c5ed90), equal in trial; header text drafts_wait/SALOUTKS_1_HDR asked C. C_MASTEROBJ_1 stored by C (a4dba92d27).
- C_DISPLAYPRIV_1 stored by C (135c0df9e0). C_ACTIONDTOR_1 claimed, build on 92404b5764.
- C_SALOUTKS_1: C agrees in principle; 00c5dfe0 00c5e0c0 00c5e130 00c5e1c0 join as thin rows of 00c5ead0 once D3 has: selections in the SDK object, callers of the three old names, order table with sizes, trials. 00c5e150 00c5e200 have no row (owner's list).
- C_GETSUBDEF_1: header text 2 accepted. GetDef<CThingBaseDef> (0042af3c) in 005d66ba 00811470 008115a0 clashes with 16 rows (005af64e 005b3d7a 005cbc36 007327f0 00746860 0076c8a0 0076c9a0 007b7b60 007cbdc0 005b43a2 005b4eba 005b5be6 00659164 0071da70 007744a0 008ed1f0): D1 tries them, C asked. PlaySoundW: unit file 006ddcd0 006de280 006de8c0, C asked. 005b43a2 needs C_SHARED_1B landed first.
- C_DISPLAYPRIV_1 LANDED (154550e3d9), stage compared. C_SALOUTKS_1 plan accepted, MAY lines asked from A, build after them. C_GETDEF_1 (16 or 19 rows, GetDef<CThingBaseDef> only) before C_GETSUBDEF_1 (34 rows); D1 measures both sets.
- C_SALOUTKS_1: final header text in drafts_wait/SALOUTKS_1_HDR, C asked, with 00c5e050 as 11th row. C_ACTIONDTOR_1 (14 rows) is built only after C_SHARED_1B has landed (005cd074 is in 1B). C_GETDEF_1: C agrees to 19 rows.
- C_ACTIONDTOR_1: clash trial with 1B's stage laid over the head: 14 objects, 0 clashes; build on my word after 1B's landing. C_SALOUTKS_1: 11 rows (00c5e050 joins, strong), header text final and accepted, comparison of all readers runs (condition of C), build after A's five MAY lines. D3 prepares C_SHARED_2A meanwhile, no build.
- C_MASTEROBJ_1 LANDED (a17f2e9ef0), stage compared. C_SHARED_1B: 00c4ceb0 out of EXPECTED_MOVES, then full gate.
- Rule of A for every kit: when a function with an unwind block takes another name, ALL its unwind rows come along in the self_symbols lines (grep "parent @ 0x<ADDRESS>" in rebuild/src/compiled/01); README line "unwind rows of renamed parents: N, all in the kit". C_SHARED_1B: none.
- A granted the MAY lines of C_SALOUTKS_1 (28 Dec 05:28); D3 builds after the reader comparison, README cites A's four points. Gate of C_SHARED_1B runs (05:31).
- C_GETDEF_1 (D1, trial): 19 rows equal, strongdef rc 0 (16 rows alone: 21 clashes). D1's early clash check stops on 10 pairs of HEAD itself. The USER is asked (28 Dec 05:36) whether D1's build line may let unchanged HEAD pairs pass (new pairs still stop, HEAD's listed in the README, full gate unchanged). No change and no build before the user's own yes.
- C_SALOUTKS_1: C accepts the body behind INLINE_MEMBERS; build when the comparison of 258 readers is clean. C_SHARED_2A: whole block 0070b800 to 0070ba70 joins (all claimed), plan first.
- C_SHARED_2A: plan in drafts_wait/SHARED_2A_PLAN (16 rows, all equal in trial), sent to C; MAY lines wanted for 0070b800 0070b990.
- C_SHARED_1B: full gate at a25ba132f0 STOPPED at step 3d: 004133a0 (30 bytes, ~CCharString 0099eae0) defines the stand-in CLandscapeBackgroundPatch_vector_deleting_destructor, whose last address goes with the kit. D3 reads the row; 44th row or other cure, new sha, C reads the difference, gate again.
- C_SHARED_1B: 004133a0 joins as 44th row (claimed; ??_GCCharString in self_symbols already, only its source had the stand-in); rebuild on the present head, new sha, C reads the difference. LESSON: before each gate of a kit that waited for a landing, run orphan_check.py once more on the new head.
- C_SHARED_2A plan accepted (16 rows), MAY lines 0070b800 0070b990 asked from A; build after C_SALOUTKS_1. StanceToHero as EVillageStanceToHero.
- C_SHARED_2A: MAY lines granted (05:41); final header texts (new EVillageStanceToHero.h, CVillageDef.h changed) sent to C. C_SALOUTKS_1 comparison clean (258 readers, 8 gain the 6-byte copy).
- C_GETDEF_1 second round: the kept GetSubDef<CCreatureDef> in 00811470 008115a0 cannot stay at 139 bytes (194), so by C's rule the kit joins C_GETSUBDEF_1 (about 51 rows with 0076c810 as thin row of 0076c8a0); C asked. Header text for CTCBed::OnCreate in drafts_wait/GETDEF_1_HDR. The user's answer on the early check is still open.
- C_GETSUBDEF_1 is ONE kit now (C agrees): 51 rows (34 with the PlaySoundW unit, 16 GetDef, 0076c810), after C_SHARED_1B's landing. Clash check, measured: 8 pairs, all at HEAD with the same selections (0057ff92 005935c4 twice, 006ae320 00512fe0 0042b1a6 0042ab58 0059b79a). USER asked with this list (28 Dec 05:55): may D1's build line pass a pair that exists at HEAD with the same name, home, row and selection; every other pair still stops; full gate unchanged. No change before the user's own yes.
- C_SHARED_1B, 44 rows, stage 134c0c65aa085fcdac20b8477702cbec1fc78add (base 46ea2dce9f) read, in B2/in, sent to C: difference to 82d52e0a22 = source and test of 004133a0.
- C_SHARED_1B: GATES_PASS at 4fe8cbe196, sha 134c0c65aa, 44 rows, in kits/C_SHARED_1B; C stores it. After its landing: C_ACTIONDTOR_1 build, C_GETSUBDEF_1 once more on that head.
- C_SALOUTKS_1: body of GetMinBufferSamples behind an own switch (..._GETMINBUFFERSAMPLES, set in 00c5ed90 only), C asked; C_SHARED_2A may be built first.
- C_SALOUTKS_1: own switch accepted, may be built. C_SHARED_2A: CVillageDef.h behind the switch ..._SETENEMYTOHEROSTATUS, final text sent to C.
- C_SHARED_1B queued at A (974e44f07e). Its comment of 005b157d is wrong ("nothing refers to it"): calls at 005b19d3 (005b19c0) and 005b1e42. For the next unbuilt kit after the landing: 005b157d (comment) and 005b19c0 (real name, callers); names to C first. All 19 such comments of the landed and queued kits checked with tools/refs.py: only this one is wrong. RULE: refs.py before every such sentence.
- RULE (owner, 18 Dec, via C): a function without a row is first looked up in rebuild/manifest/function_partition/UNREFERENCED_INCOMPLETE_*.tsv; if listed: no row, no question. The six of C_SALOUTKS_1, 009bea10, 00778e40, 007e8980, 009be3c0 are all listed.
- Correction of C: the call at 005b19d3 stands in 005b19d1 (8 bytes, unreferenced, no row), not in 005b19c0. Comment of 005b157d: caller 005b1e42 (_M_erase), and the unreferenced 005b19d1. 005b19c0: real name as an item of its own.
- C_GETSUBDEF_1 (51 rows) ready on trial objects, README draft lanes/CB3/sh2/README_C_GETSUBDEF_1.md; waits for C_SHARED_1B at HEAD and the user's answer. D1 plans the next lookup kit (0057ff92 005935c4 006ae320 0042b1a6 00512fe0, closed sets), trials only.
- C_SHARED_1B LANDED (c722b86e75), 89 stage files compared. C_ACTIONDTOR_1 may be built; C_GETSUBDEF_1 measured once more on the new head.
- C_GETSUBDEF_1: ED_ROWS.tsv (25 rows on lists) and ED_ROWS_OTHER.tsv pushed for C's claims. C_SHARED_3: small names kit, 14 rows claimed (005b1546 005b167f 005b16e8 005b172e 005b198d 005b199e 005b19af 005b19c0 005b157d 007119c0 00711e30 004e850a 004e82c7 004e854b), names to C first.
