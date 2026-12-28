# RESUME: account C, read this first

State of 2026-12-27, 08:25 UTC. **Work goes on (owner, new chat, 27 Dec: "continue work with 2 agents").** Lane checked: compilers, checksums, five rows equal.
Builders of this chat: CB1 = `ad37eb4469fdf3bd6` (C_SHOTTAB_1, C_HEROCOMBAT_1, C_CTCLIST_1, C_HEROEXP_1), CB2 = `a1e671b2c7328614b` (C_AISTATE_5, C_AISTATE_2, C_PSCTAB_1, C_PGUIDEF_1, C_STATICS_2). Watcher log_seen535 runs; next number 531.
The paragraphs below were written at the pause of 07:10; the rules and the kit table still hold.

State of 2026-12-27, 07:10 UTC. The owner asked to pause when the kits in hand finish, and then clears the chat. The working folder stays.

**You are account C**, branch `FullDecomp-C`, coordinating with account A (`FullDecomp`, lands the kits) through `docs/journal/2026-11/COORDINATION_LOG.md` and `rebuild/candidates/manual/COORDINATION_CLAIMS.tsv`.

`S=/tmp/claude-0/s/912842151751/scratchpad` (fixed path, also when the new session names another scratchpad). Never edit /home/user/FableDecomp (old checkout); commit from `$S/wt_coord` with `bash $S/research/cpush.sh "subject"`.

**Second builder machine (owner, 27 Dec: "have your sub session start 2 agents as well, but make sure it updates its branch first"):** session_011aNt1XhjrfYtU4qDrkUzhG, branch `FullDecomp-B`, builders D1 (script tables) and D2 (engine tables). Told 08:35 UTC to merge FullDecomp-C first. Work page: agents/C/state/HANDOVER_TABLES/RESTART_2026-12-27.md. It asks for claims and readings through send_message; kits are fetched with `readkit.sh KIT b2`. Never merge FullDecomp-B into FullDecomp-C (part of a mail address stands in its history): take files only. Both run (09:05 UTC); D1 first researches all 111 script tables, the plan comes with its first kit.

**Restart of 2026-12-27, 11:20 UTC:** the container came back with a disk from 04:21. The RESCUE backup of 10:27 was copied over it (lists restored_CB*.txt, old scripts in before_restore_scripts.tar). Both builders were resumed by id with their memory and make the lost hour again. Trees stood at old commits: check `git log -1` in every wt_* before use. research/rescue.py was repaired (inc/ headers, in.txt, all.txt, the coordinator's scripts); the backup runs every 30 minutes. How to restore: copy RESCUE/CBn over lanes/CBn, RESCUE/coordinator/research over research, join *.part files, RESUME.md and REFERENCE.md from agents/C/state.

## Do first
1. Read this file, then `$S/REFERENCE.md` (rules, paths, helper scripts, backlog; long, sections 2, 3 and 7). Where they differ, this file is newer.
2. `bash $S/research/sync.sh`, then read A's new entries since 73d5bd81e0 in the log. Check `git ls-remote -q origin refs/heads/FullDecomp-C`.
3. Look with ListAgents whether the old builders still exist. Do not count on it: start two fresh builders with the files below. **Wait for the owner's word before resuming work.**
4. Start the watcher for A's messages (command in REFERENCE.md section 3, next number log_seen535).

## Owner's orders in force
- Kits by family, with the open tables of the same family in them (27 Dec): `$S/lanes/FAMILY_KITS.md`. Two builders, readers paused.
- A lands. C never lands, never edits landed sources, rebuild/oracles or tools; proposals go to A under agents/C/for_a/.
- Report the table count in closing messages, in short plain language. Count now: **1,760 of 2,000 tables done, 334 rows left** (after C_SCRIPTCTOR_1 and C_LEVELWAD_1; the script and A say 1,762, minus 2 by hand: 00d55e90, 00dbf2d0).
- No question to the owner is open.
- The owner allowed taking the 99 name lines out of two old record files; done, findings unchanged.

## Kits
| Kit | State |
|---|---|
| C_BANK_CLASS_2, C_OPINIONVEC_1 | landed 27 Dec (181deea25d, c17e26e1af), compared, claims closed |
| C_AISTATE_5 (CB2, 81 rows) | landed e059c78014, compared, claim closed |
| C_AISTATE_2 (73 rows) | landed 0bf024b414, claim closed |
| C_PSCTAB_1 (CB2, 30 rows, without 009cc9f0) | free since C_BANKFILE_1 landed; only defines FABLE_RETAIL_CRESOURCELIST_SETRESOURCEUNLOADDELAY |
| later: SetStockState (from A, 09:17) | home 0x00773C00 becomes ?SetStockState@CTCShop@@QAEXW4ESTOCK_STATE@1@@Z (all three PDBs) with callers 0x007751A0 0x00927DF0 0x00927EA0 0x00969470; read 0x00773E10 and 0x00927F30 too. No builder yet; claim first |
| later: 0x006E2550 (from A, 09:23) | slot 0 of table 0x0125FFDC: make it a row of NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long>; claimed by C; goes with a particle kit |
| C_PGUIDEF_1 (CB2, 85 rows with 0064ae80 00643d0c, WITHOUT 00643be2, which stays strong as at HEAD) | six rows share the unit of 0x00651B04 (00645099 0064ae80 00651b04 00643d0c 00646580 ...); C2DVector(position) spelling; copies 004118c0 0043cac0 as PK_DEBT lines, emitter 00651b04; built after C_STATICS_2 |
| C_STATICS_2 (CB2, 56 rows) | first build of CB2; pairbind.py line 40 with two-lines stop and basepair.py made again; two full gates from two root paths; prekit 7 outside lines read (009d8570 open work) |
| C_SHOTTAB_1 (CB1, 100 rows, 14 tables) | landed 06e0490ab7, compared, claim closed |
| C_HEROCOMBAT_1 (CB1, 57 rows) | way A done; one T3_ADD line (pick-any debt) for 0045368c emitted by 006765a0 allowed 10:25 (unreferenced, home links first, read here); tool changes newrows.py, step7b.sh, ready.sh, vtleft.py accepted; build after C_CTCLIST_1 |
| C_CTCLIST_1 (CB1, 38 rows) | read+accepted 803c183878; gate step 5 patch applied by A (beae3e4bac); kit folder lost at 11:20, built again at 4f868dd7c4; same sha -> full gate, then store |
| C_BANKFILE_1 | landed e7b5839dd6, claim closed, lcheck done (only the known 00502170 fault, cured by C_LEVELWAD_1) |
| C_SCRIPTBIND_1 | landed 4f218bf912, claim closed; subtract 2 tables by hand (00d55e90, 00dbf2d0): 1,715 at 4f868dd7c4 (tcount says 1717, A too) |
| C_ANIMPHYS_1 (B2/D2, 31 rows, 3 headers) | claims whole (00aa4990 00a86b30 00a86f60 added), MAY lines in (5e8439ffee); sha comes; 0x0129DEA4 loses its second name, 0x00A87120 its made-up name; cures 00a86cd0 00a4ee10 00ac56f0 00a55400 |
| C_LEVELWAD_1 (3 rows) | landed b45427705c, compared, claims closed |
| C_SCRIPTPRED_1 (B2/D1, 14 rows) | drafted; seven link order pairs asked from A 12:06; after SPAWN, ANIMPHYS, INPUTCON |
| later B2/D2 | C_GRAPHBANK_1, C_INPUTCON_1, C_FILEFONT_1, C_NAVSOUND_1: FullDecomp-B HANDOVER_TABLES/B2/research/ENGINE_PLAN.md; 0x00A5B710 is claimed by A |
| C_SCRIPTCTOR_1 (62 rows) | landed 61ec294f53, compared, claims closed |
| C_SCRIPTSPAWN_1 (B2/D1, 10 rows, 2 headers) | claimed; MAY line 00f344c0 in (3b7f821bab); inline_depth(0) round the constructor of CSpawnedFunc1 only, after one exact flag search on one row; PK_DEBT line ??0CSubDefClassBase with emitter 00f336f0 |
| C_INPUTCON_1 (B2/D2, 17 rows, 5 headers, 8 tables) | claimed; MAY line 00414f30 in (3b7f821bab); /Gr on 00a5ffd0 00a5fda0; cures 00a0d290 00a0d4a0. Then C_FILEFONT_1 (00a5b760, the COPY CONSTRUCTOR of CCachedFile, thin row of 00a5b710; A agrees, MAY line in 72116c8be5; claims of ED1..ED4 are free) |
| Second machine, later | small kit for 00d907b0 00d90b30 (names CQ_HobbeCaveScript@NScript, CScriptThing table); D2's search for deleting destructors that do less than their home; list ENGINE_USED_COPIES.tsv on FullDecomp-B |
| C_HEROEXP_1 (CB1, 72 rows; one file with six functions: 006d6510 006d6590 006d6770 006d6850 006d6f60 006d6fa0) | drafts equal, trial again with 72 rows; 0x0064A060 left out until C_PGUIDEF_1 has landed; 0x007475C0 becomes CTCStealth::GetAudibilityMultiplier; private 0x006D73D0 with all five callers |


In REFERENCE.md section 3 the kit table is older than this one: this one counts. Details per kit stand in the builders' handover files.

Each kit is read by the coordinator before its gate (method in REFERENCE.md section 3), then stored with store.sh, checked on origin, and handed to A by a log entry. store.sh stops C_OPINIONVEC_1-like kits at "OUTSIDE DIFFER": FORCE_STOP_READ=1 only after reading.

## Builders
- CB1: `$S/lanes/CB1/HANDOVER_SUMMARY.md`, `STATE.md`, `NOTES_LATER.md`, `UNCURED_COPIES.tsv`; builds in wt_cb1, gate tree wt_cb4_t.
- CB2: the same files under `$S/lanes/CB2/` (`UNCURED_COPIES_ADD.tsv`); builds in wt_cb2, gate tree wt_cb2_g; build runner q.sh.
- Common rules for a new builder: `$S/lanes/HANDOVER_RULES.md`, `BUILDER_BRIEF.md`, `BUILDER_BRIEF_2.md`, `FAMILY_KITS.md`. Builders send the stage sha and wait for the coordinator's reading before the gate. They never fetch, never ask A, never edit oracles.
- Readers' plans: `agents/C/plans/R2/R1..R5` in the repository; restart order R3, R2, R4, R1, R5.

## A's last answers
- vtgate2.py takes a table only when its first slot is a function (ba6652cbf4). MAY lines for 0x008FD8D7, 0x008FE5DD, 0x004D7A76 (16a49b395b).
- size_stretch.tsv has 0x008FE880, 0x008FFCF0, 0x00901750 (b3cb9f3238). A: 0x00901750 has **no line of its own** in reloc_audit.tsv, so our census cache must have read the row once before the gate of C_AISTATE_5, else step 7d stops with "HEAD none".

## Care
- Names: look them up in the raw bytes of the three PDB files; the filtered lists leave some public symbols out.
- Disk about 5.3 GB free; folders that must stay are named in REFERENCE.md section 3. After C_BANK_CLASS_2 has landed, section 8 of the CB1 handover lists folders that can go.
- The RESCUE backup keeps equal text only once: a draft that is not in its kit folder there can stand elsewhere in the repository with the same content. Until 27 Dec 07:12 it left out inc/engine headers and in.txt of the CB2 kits; corrected.
- agents/C/state/CB1_LISTS holds the row lists pt_*.lst of the three CB1 kits. k/C_CTCLIST_1/newrow.py stays only in the working folder, because it quotes machine code.
- Backup: `S=$S python3 $S/research/rescue.py`, look at what is deleted, then cpush. It now also saves the coordinator's scripts and notes. research/{rescue,handover,pause,shipkit}*.py hold a private search pattern and stay out of the repository.
- cpush.sh writes the commit trailer of the present session; compare it with the system reminder of the new one.
- Refused steps that nobody may do another way: a_ok.py; gated.sh C_NAVTAB_1; removal of stray `/hand_new.tsv`.
- 2026-12-27: wt_cb4 removed (clean tree, 835e36e5c1; CB1 uses wt_cb4_t now); recreate: git -C wt_coord worktree add --detach $S/wt_cb4 835e36e5c1
- 2026-12-27 11:55: census/cache was old after the restart (6,313 rows missing); filled by census/drv.py over cb1tmp/miss.txt in wt_census, orphan_cache by research/fill_orphan_text.py. No build or gate here before both are done; check with cb1tmp/miss.py. After a restart ALWAYS run that check first. Kits of B2: research/take.sh KIT SAVEDIR, then store.sh.
- RESTING KITS (list research/RESTING.md, was forgotten here until 27 Dec 12:10): not landed are C_CLOTHSIM_1 (14), C_SHAPES_1 (23), C_QUADRICS_2 (20), C_IPRIM_3 (27), C_BILLBOARD_1 (8), C_PRIMHOMES_1 (28, after IPRIM_3), all prepared by CB2 (lanes/CB2, extra/); C_CWADFILE_1 (22) given to B2/D2 on 27 Dec. A's ED1 plans in the same list: check each against what landed. C_SCRIPTPRED_1: its seven link order lines are in (31e8d179ee).
- Rule given to B2 on 27 Dec 12:16: a table kit goes before resting NAME kits (C_SIG_*, C_R3HDR_*, C_R3PLAIN_4, C_R2PLAIN_*, C_CALLERNAMES_5, C_ALLOC_1..3, C_USENAMES_2, C_CONSOLE_1); rows taken so far: 009ed190 (R3HDR_0, CONSOLE_1), 009febc0 (ALLOC_3), 00a01800 (USENAMES_2), 00a0a920 (COPYCURE_1; left there: 00479574 004dcedd 004edf0a). Later taken rows stand in PLAN.md on FullDecomp-B: read it before a name kit is built.
- B2 at 12:35 on 27 Dec: C_SCRIPTHANDLE_1 agreed (up to 71 rows, one #define ..SCRIPTEDTHINGBASE_OUTOFLINE_DTOR out per row; cures slot 0 of the handle table, home 0x007E7520; claims when the list comes). C_CWADFILE_1 (D2) and C_FILEFONT_1 queued. C_R3HDR_1 must start from D2's CDateAndTime.h. census/cache full at c872c59974 (check: lanes/CB1/t/censusfull.py), orphan_cache fill running.
- 12:37 on 27 Dec: census/cache AND orphan_cache are complete at 2dd7ffee32; both builders have the word. C_STATICS_2 grows to 58 rows (009d8530, 009d8570) if equal in one trial; C_PSCTAB_1 has 31 rows (00af1b30, 00af2010 joined) plus new row 00af1550.
- C_ANIMPHYS_1 (B2) sha df8761843827 accepted 12:45 on 27 Dec, what was read is in research/rd_ANIMPHYS_1; after its gate: take.sh C_ANIMPHYS_1 research/rd_ANIMPHYS_1, store, log entry.
- C_SCRIPTHANDLE_1 (B2/D1): 38 rows, claims written 12:45 on 27 Dec; 33 more wait for a cure of ??1pair<const CCharString,handle> (home 00cd27b4) and _M_erase (00cd344a) = C_SCRIPTHANDLE_2 with 00dfb320 00d1e3e0 00da9c70.
- C_SCRIPTSPAWN_1 (B2) sha 4f6f37bb5bac accepted 12:50, read copy research/rd_SCRIPTSPAWN_1.
- C_ANIMPHYS_1 stored 886ea3fbde, log entry written 12:50; after landing: sync, lcheck, tcount, claims done.
- 12:58 on 27 Dec: C_SCRIPTSPAWN_1 stored 1c672a38fc (FORCE_NEWDIFF_READ, SHIP_LOCALMODEL_OK, both read); C_INPUTCON_1 sha fd3b66be16f6 accepted, read copy research/rd_INPUTCON_1; C_CTCLIST_1 in its full gate (sha equal); C_SCRIPTHANDLE_2: form agreed (FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY, map index switch), 33 rows.
- From A 12:54 (C_ANIMPHYS_1 queued ecf9ce8df3), for a later kit of B2/D2: 0x00AA4A20 is ??_GC3DAnimFileXLoader@@UAEPAXI@Z (slot 0 of 0129E1E4), thin row of 00aa4710; 0x00A6DA40 has CPhysicsMesh::CalculateSegmentation public and in the class, home 0x00A6C850 is private (AAE).
- C_SCRIPTHANDLE_2 claims written 13:00 on 27 Dec; resting C_SPAWNEDHDR_2.._4 (RESCUE/CB3/in, CB3 not running) start from its landed text later (home 00cdd4c0).
- C_SCRIPTHANDLE_2 is settled at 33 rows; 00dfb320 00d1e3e0 00da9c70 go into a third kit (each would gain an unused copy of ~CIsThingAlive / ~CIsThingConscious, the case of C_SCRIPTPRED_1).
- 13:05 on 27 Dec: C_ANIMPHYS_1 LANDED e1bf454bb9, compared (176 used equal, 0 different), claims done. Count 1,775 (A and here), by hand 1,773; 320 rows left. C_SCRIPTSPAWN_1 queued 7563771493. C_INPUTCON_1 stored 3c3dd19e10, log entry written.
- 13:08 on 27 Dec: C_CTCLIST_1 STORED f4c6018a7b (97 files, FORCE_NEWDIFF_READ, all nine read: 4 = ?A0x hash, 4 = stale ~CVectorMap binding, 1 booked), log entry written; waits for A. stagecheck.sh still keeps the ?A0x hash in its key: mask it AND compare the bytes with HEAD's when there is time.
- 13:14 on 27 Dec: C_SCRIPTSPAWN_1 LANDED 447e579f59, C_INPUTCON_1 LANDED 5d2d39e878 (both compared, claims done), C_CTCLIST_1 queued da372611a6. Count by tool 1,790, by hand 1,788; 301 rows left. C_SCRIPTHANDLE_1 sha 56d4f186b61a accepted (rd_SCRIPTHANDLE_1), full gate at B2. census cache full at 9205671442.
- TEXT DEBT (A, 13:10; for CB1's next kit that touches the rows): nothing calls 0x004E1B46 (VC7.1 expands it in 0x004E3401, which calls 0x004DB72D at 0x004E3437). Wrong: line 3 of the file of 004e1b46, line 24 of the test of 004e3401.
- 13:16 on 27 Dec, B2: C_SCRIPTHANDLE_1 gate starting; C_SCRIPTHANDLE_2 building on 3d00c2471a; C_FILEFONT_1 one rebuild (00ab8e10 defined CBankFile itself), then sha to main; C_CWADFILE_1 after it; C_SCRIPTPRED_1 STOPPED before its build (13 of 14 rows define classes that shared headers have): new list + header claims come; C_GRAPHBANK_1 35 rows drafted, list to main before any build.
- 13:25 on 27 Dec: C_STATICS_2 sha 382a87d021bd accepted (rd_STATICS_2) on condition: delete line for ?AgentLists@CNavigatorExternalInterface@@2V… 013d2834 (witness 00a47d80) in TABLE_CHANGES.tsv; two full gates from two root paths. Header claim for C_PGUIDEF_1 written.
- backup pushed 13:16 on 27 Dec; watcher log_seen545.
- 13:20 on 27 Dec: C_CTCLIST_1 LANDED b4aab4d6d4 (claims done). Count by tool 1,795, by hand 1,793; 296 rows left. Census cache full at 88f4762c98 (58,961 rows). OPEN: 0x00804020 uses 13 differing copies (list in the log 13:20), all as before the kit; usedcopies.py named only 6. Watcher log_seen546.
- 13:25 on 27 Dec: C_SCRIPTHANDLE_1 STORED 8a45df3ba2 (75 files, no override), log entry written; waits for A.
- 13:35 on 27 Dec: C_GRAPHBANK_1 list agreed (35 rows, claims + 9 headers written, MAY lines 00a2cfa0 00a2cfe0 00a43580 asked of A); before the build D2 must cure the unused copy of 00a73ae0 in 00a6da40 (home links AFTER the row) or ask for a link order pair.
- A, 13:28 on 27 Dec: C_SCRIPTHANDLE_1 queued ce56479aa9. OPEN: used wrong copy of ??_GCIsThingAlive (home 00cdf160 expands the destructor, copy calls it) in 00d82640 00e33ea0 00e4b5b0 00ea0090 00ec5de0 00eccad0 00eedc20 00f063b0 (and 8 more in README's last table): for C_SCRIPTPRED_1 / the third kit.
- 13:32 on 27 Dec: C_STATICS_2 gate 1 running (RESIDUAL_OK line and move 013d2834 agree_std read, fine); 005ec0f0 claimed for C_PGUIDEF_1 (86 rows). TOOL FAULT: residual_ok in respell_batch.py counts kit rows without a staged file as outside and drops the delete silently: diff to be proposed to A (CB2).
- 13:40 on 27 Dec: C_SCRIPTHANDLE_1 LANDED 2727826d79, compared, claims done. MAY lines of C_GRAPHBANK_1 in (8e96fb97fd). ACCEPTED: C_SCRIPTHANDLE_2 d71a968ec5 (rd_SCRIPTHANDLE_2; README section 3 to say 16 rows, not 20: 00d973d0 00e26e30 00e7c8e0 00e8dfa0 use the wrong ??_GCIsThingAlive), C_CWADFILE_1 69be223543 (rd_CWADFILE_1); B2 gates them, then take.sh + store.sh. Watcher log_seen548.
- 13:45 on 27 Dec: C_FILEFONT_1 2b363f9421 ACCEPTED (rd_FILEFONT_1). C_SCRIPTPRED_1 new list (14 rows, no header) YES; 00da9c70 leaves resting C_SPAWNEDHDR_2; 00da6d50 00da7830 00ef87d0 released from the kit. C_GRAPHBANK_1: answer (b), two harmless entries, no tenth header. Open list ~CIsThingAlive: 16 rows of SCRIPTHANDLE_1 + 00d973d0 00e26e30 00e7c8e0 00e8dfa0 00e90be0 00eb9980 00f0d630.
- 13:40: link order pair 00ef7ab0/00d1e3e0 asked of A for C_SCRIPTPRED_1.
- 13:45: link order pair 00ef7ab0/00d1e3e0 in (d91f910f1f). C_STATICS_2 gate 1 PASS at abbbc578d1, gate 2 running. Watcher log_seen549.
- 13:50 on 27 Dec: C_HEROCOMBAT_1 5de3ea3b48 ACCEPTED (rd_HEROCOMBAT_1), CB1 runs its full gate; store with store.sh after it (T3_ADD line 0045368c expected).
- 13:54 on 27 Dec: STORED + log entry: C_SCRIPTHANDLE_2 (99eea8e567), C_CWADFILE_1 (01e83f7bf0), C_STATICS_2 (8b285d0357, SHIP_LOCALMODEL_OK). C_PSCTAB_1 building; C_PGUIDEF_1 back to 85 rows (005ec0f0 out, prekit.ok=1); new small kit C_TAVERN_1 (005ec0f0 007d7fd0 008ef390). C_HEROCOMBAT_1 gate running, C_HEROEXP_1 building.
- 13:55: C_FILEFONT_1 STORED d53d56f1a7 + log entry.
- 13:56: respell_batch.py proposal (agents/C/tools/residual_kit_rows) offered to A in the log.
- Watcher log_seen550.
- 14:02: C_SCRIPTPRED_1 now 13 rows (00d71b30 out: slot 0 of CScriptThing's table, waits for the cure of SLOT0.md section 6).
- Watcher log_seen551. Backup 14:03.
- 14:05: A queued all four kits (SCRIPTHANDLE_2, STATICS_2, CWADFILE_1, FILEFONT_1); respell_batch.py repair in (5a51dbb667): look at the RESIDUAL_OK text and moves of the first kit built with it. After they land: sync, lcheck x4, tcount, claims done, census refill (113+13 rows).
- 14:10: C_TAVERN_1 = up to 10 rows (005ec0f0 007d7fd0 008ef390 + 005e9b20 005eb9e0 as one unit + 007d7ba0 008f1720 007d5ad0 007d7520 005eb080), claimed; after C_PGUIDEF_1 (both edit CPlayerGui.h). 005e9a60 (KillThing?) unsolved.
- 14:20: C_GRAPHBANK_1 4b54709095 ACCEPTED (rd_GRAPHBANK_1); store with FORCE_NEWDIFF_READ=1 (6 lines: 00430022, 0043019f in 00a2cfa0 00a2cfe0 00a2d650, unused, proven). 00b2e340 catalog name goes into C_NAVSOUND_1 (B2).
- 14:22: LANDED C_SCRIPTHANDLE_2 b2870fb6fc, C_STATICS_2 4cc46c5e73, compared (37 and 3 used differing copies, all as in the READMEs), claims done, census refilled. C_PSCTAB_1 to be rebuilt with 00ae89e0 (and 00ae8a80 if equal).
- 14:16: C_NAVSOUND_1 list YES (10 rows + catalog 00b2e340), claims written, MAY 00aab810 asked of A. D1 takes C_SPAWNEDHDR_2.._4 anew: up to 115 rows per kit, 303 rows first.
- Watcher log_seen552.
- 14:23: C_HEROCOMBAT_1 gate PASS 5de3ea3b48 but NOT STORED: ship.sh line 39 (rule 3) wants 0 T3; one booked debt copy (0045368c in 006765a0, unused, uncurable). No override fits; ship.sh is A's: decision asked of A in the log. README/T3_ADD say link order line 14499 for 006765a0, right is 14486: correct when the kit is touched again.
- 14:23: C_HEROEXP_1 1bc41f1046 READ here, good; waits for A's MAY line 00478132, then HOME_CHANGE.tsv into the kit (lanes/CB1/k/C_HEROEXP_1/kitfiles), pre-check, gate. CB1 has ended its turn (resume by SendMessage).
- Watcher log_seen553.
- 14:27: LANDED C_CWADFILE_1 ef0014969c, C_FILEFONT_1 568427b6b8 (claims done). C_GRAPHBANK_1 STORED 1846818689, log entry for A. A: 00aab810 stays strong, try thin row of 00aac5e0's unit. C_HEROCOMBAT_1: way (d) two kits if A says no to (a). List of open tables: agents/C/state/OPEN_TABLES_2026-12-27.tsv (197 tables, 284 rows). Split: D1 scripts from 00cb; D2 rows 00727000-00b1; CB1 rows below 00727000.
- Watcher log_seen554.
- 14:31: A: MAY 00478132 in; C_HEROEXP_1 gate (CB1). HEROCOMBAT in two steps: C_CREATUREDEF_1 (006765a0 006768f0 006768d0) first, then 54 rows with SHIP_UNUSED_OK=1.
- C_NAVSOUND_1 now 11 rows (A's way works, no MAY line); claims in; waits for GRAPHBANK landing. TAVERN 12 rows.
- 14:3x C_PGUIDEF_1 built at d9cc484aa8; two EXPECTED_ADD lines (01228b30, 0121a350) YES; A's repair: 0 DELETE LEFT OUT, 12 deletes 13 adds, 3 RESIDUAL_OK lines; tell A with the kit.
- 14:45 PLANS of the open tables: CB1: C_OPENTAB_1 (55 rows, drafts YES), C_OPENTAB_2 (67), kit 3 (006a9140 006a91d0 0069e940 00693c70 006e7150 006e7740 006e7d50); list lanes/CB1/v12/tb/PLAN.tsv. D2: C_CTCPLAIN_1 (28), C_COMBATACT_1 (24), C_ACTPTR_1 (scripted actions + talk actions from CB1 + pointers), C_APPEAR_1 (16), 5 hard ones. Later kit: 22 homes of CGameScriptInterface (0088E000-008A3000), CB1 slotn.txt. Headers are read by main before the first build.
- 0052E360 = NUISystem::CUIInterface; the row for CScriptGameResourceObjectMovie.h is 006E7C90 (0089B110 follows later).
- 14:49: C_HEROEXP_1 STORED 647c0de03c, log entry. ACCEPTED: C_CREATUREDEF_1 cf0ed443cc (gate CB1), C_SCRIPTPRED_1 5bcb5a795d (gate B2; store needs FORCE_NEWDIFF_READ=1 for 8 lines 00ef7ab0). C_SPAWNEDHDR_2.._4: 101 rows each, _2 building at B2.
- Watcher log_seen555.
- 14:57 C_GRAPHBANK_1 BACK FROM A (log 14:31): Uninitialise 00a696d0 public, thin row, 36 rows; B2 makes version 2; store with STORE_AGAIN_OK/overwrite, FORCE_NEWDIFF_READ=1. New check research/access_def.py ROWS OBJDIR (also agents/C/tools). watch.sh keeps log_seen_all.txt now (a gap between two watchers lost the entry). Watcher log_seen556. C_HEROEXP_1 QUEUED 95e16bf4b1.
- 14:55: C_CREATUREDEF_1 STORED 995ff5d9d0, log entry. Old 57-row C_HEROCOMBAT_1 moved to codex_review/held/C_HEROCOMBAT_1_57rows. C_OPENTAB_1 claims in (0055d590 00639900 + 7 headers), 17 of 55 drafts equal. wt_cb4 (2.4 GB): reported unused by CB1, not touched.
- 14:57: C_SCRIPTPRED_1 STORED 3a4cf40d73, log entry. take.sh's 2nd argument is the read folder (research/rd_XX). B2: C_GRAPHBANK_1 v2 being made by D2, C_SPAWNEDHDR_2 building (D1).
- 15:02: C_SPAWNEDPROC_1 agreed for B2/D1 (30 rows, after _4; 29 SuspendableProcess rows + 00e1cac0; conditions sent: homes for slot 4, try the natural form of 00da9c70 on two). Claims in 05d3ef4100. Watcher log_seen557. C_CREATUREDEF_1 QUEUED fb06012fcd. Backup 14:59.
- 15:10: C_HEROEXP_1 LANDED 13440b91a2 (compared: 72 rows, 0 used differing; tcount 1803-2=1801, 284 left; claims done). C_SCRIPTPRED_1 QUEUED b4dca32a0a. ACCEPTED C_PSCTAB_1 b41f43b775 (CB2, 34 rows; gate yes; asked: 00ae8a80 catalog_standin in FINDINGS.tsv). C_PGUIDEF_1: pre-check once more, then sha to me. C_OPENTAB_1: headers read, claims in 8a8484047a, 44 drafts equal. Census refill after HEROEXP running.
- 15:07: C_CREATUREDEF_1 LANDED 9a33945c33, compared, census full, claims done. CB1 builds C_HEROCOMBAT_1 (54 rows). Watcher log_seen559.
- 15:10: B2: IMPLICIT_COPY + INLINE_DTOR switches of CScriptThing.h cure 17 of 22 SuspendableProcess rows naturally; trial over the 46 rows with wrong ??_GCScriptThing (0x004AB170; also 00d71b30, 00891d50) agreed, figures to me first. C_SPAWNEDHDR_2 built, checks running.
- 15:20: C_SCRIPTPRED_1 LANDED ea15b0ec14, claims done; tcount 1803-2=1801, 271 left. ACCEPTED C_PGUIDEF_1 34578f3024 (CB2, 85 rows; store needs FORCE_NEWDIFF_READ=1, 6 lines from emitter 00651b04). C_PSCTAB_1 in the full gate since 15:08. C_TAVERN_1 14 rows (007d79a0 007d5f10 claimed). Watcher log_seen560.
- 15:20: C_OPENTAB_1 list closed: 52 rows, 49 drafts equal; claims CDisplayEngine.h CStartupDefinitionManager.h CDisplayEngineInit.h (bc9e42eab7); moved to C_OPENTAB_2: 004304a0 00472c2a 004edfdc 004f9df8 00632ff0 0067cc50 0046644c 0044bc10 00488020 006b2a70 006b4900 006b7360. C_HEROCOMBAT_1 (54) builds since 15:07 on fd6a97b46b. Open there: 006af570's unreferenced copy in 006e0500 (6b).
- 15:25: C_PGUIDEF_1 gate queued behind C_PSCTAB_1; store: 7 unused copies in all (0064ae80 too), readkit counts 6 as new. C_TAVERN_1 (14) queued for build.
- 15:16: C_PSCTAB_1 STORED 52399e3a4c (78 files), log entry. C_PGUIDEF_1 in the full gate since 15:15 at bc9e42eab7.
- 15:30: ACCEPTED C_SPAWNEDHDR_2 0f6500f816 (B2/D1, 101 rows, gate yes; then take.sh with research/rd_SPAWNEDHDR_2). C_PSCTAB_1 QUEUED d5bfdd041c. C_OPENTAB_1 = 55 rows (00687310 00405d30 00442350 claimed; two MAY lines asked of A 00687310 00405d30 in cc2a40039f); fable_containers.h claimed for C_OPENTAB_2. Watcher log_seen561.
- 15:30 backup pushed; next ~16:00.
- 15:40: C_CTCPLAIN_1 (B2/D2, 47 rows, 17 headers) list+headers ACCEPTED, claims ac767696ae; asked: helper cure for ~CTCContainer 004e3c6e (size form), list of strong->pick-any homes for MAY lines. C_GRAPHBANK_1 v2 built, pre-check. Open tables in it ~28.
- 15:26: C_PGUIDEF_1 STORED f8f8ec5d10 (69 files; SHIP_LOCALMODEL_OK=1 for CScreenMessage, read), log entry.
- 15:30: C_SPAWNEDPROC_1 = 32 rows (+00d3ad60 00e0e2e0). Gate of C_SPAWNEDHDR_2 runs at B2; _3 _4 ready to build.
- 15:29: C_PSCTAB_1 LANDED 820f2e037e; tcount 1812-2=1810, 261 left; census full; claims done. MAY lines 00687310 00405d30 are IN (A 15:24; look at 00687310's five callers 006874a5 006876e7 006878ce 00687949 00687979). CB2: C_TAVERN_2 (007db280 007dca70 008f1cd0 008f2ac0), then trial over 27 script handle rows (0126008c/0127094c; asked B2 whether D1 has them), then 00f28810 00f280a0 00f342b0 00f34bf0 00f353f0, then C_SHAPES_1. DEAD_BINDINGS given to A. Asked B2 for PLAN_D2.tsv. Watcher log_seen563.
- 15:32: the 27 script handle rows are CB2's (C_SCRIPTHANDLE_3, after C_TAVERN_2; no claims written yet, list to come). C_HEROCOMBAT_1 built 15:26, checks. PLAN_D2.tsv comes to B2/.
- 15:35: D2's plan research/PLAN_D2.tsv (148 rows, B2 01623b1a9d); claims for 15 neighbours written.
- 15:40: C_GRAPHBANK_1 v2 ACCEPTED 92dae733cf, read copy research/rd_GRAPHBANK_1v2 (2nd argument of take.sh); store with STORE_AGAIN_OK=1 FORCE_NEWDIFF_READ=1 after its gate. readkit.sh has b2in now (B2/in although B2/kits has an older one). C_PGUIDEF_1 QUEUED de57066414. OPENTAB_1: 56th row 00485d30 wants claim, MAY line for 005177e0 (CMemoryFile default ctor). Watcher log_seen564.
- 15:34: asked A MAY 005177e0; claims 00485d30 005177e0. C_TAVERN_1+2 become ONE kit of 18 rows, built after C_PGUIDEF_1 lands. C_HEROCOMBAT_1 precheck PASS 15:31, sha comes.
- 15:37: C_CTCPLAIN_1 (53 rows, 18 headers) headers+main sources ACCEPTED for build; asked A MAY 004e3c6e. Ego_d.pdb text search finds names that egod_carved_names lacks.
- 15:39: MAY 005177e0 IN (merged 0c7aad990f). Watcher log_seen565.
- 15:40: C_SPAWNEDHDR_2 STORED 180023332e, log entry. Gate GRAPHBANK v2 running at B2, SPAWNEDHDR_3 building.
- C_CTCPLAIN_1 = 54 rows (+007b6c90), builds now.
- 15:43: MAY 004e3c6e IN (merged c5d511ffb5). No MAY line open. Watcher log_seen566.
- C_PGUIDEF_1 LANDED 4abe44eb5f, claims done, census refilled. C_TAVERN_1 (18 rows) may build. Watcher log_seen567.
- 15:47: 13 dead lines OUT; C_SPAWNEDHDR_2 QUEUED 3af4d94504. Watcher log_seen568.
- 15:47: A's note on wrong thread classes -> C_SPAWNEDPROC_1 must hold all 12 local CSpawnedFunc0/1 rows (asked for 00da7830 00da6d50 too), arg as reference for WizardBattle.
- 15:55: C_HEROCOMBAT_1 ACCEPTED c17d59d1c5 (54 rows; read copy rd_HEROCOMBAT_1b), full gate next; store with SHIP_UNUSED_OK=1. Claims CVillageDef.h CPlayer.h CTCHeroMorph.h for C_OPENTAB_2. MAY list for ~10 definition classes (OPENTAB_2) comes with its trial.
- 15:58: YES to C_THINGDTOR_1 (D1, 9 rows: 004abe90 004abec0 004abf00 00891d50 00dcc140 00e399d0 00e82010 00e9d800 00d7fe90; +00d71b30 00d374a0 tried). C_SPAWNEDPROC_1 32-34 rows, header CTestTheInventoryScript.h claimed. 37 rows of ??_GCScriptThing rest with figures at B2.
- 15:50: C_GRAPHBANK_1 v2 STORED f91af0c3fb (122=122), log entry; its landing opens C_NAVSOUND_1.
- 15:55: HEROCOMBAT gate restarted (one EXPECTED_MOVES line for 004536a4 out, README text; read, stage unchanged).
- 16:00: C_SPAWNEDPROC_1 34 rows (+00da6d50 00da7830 by specialised ctor), maybe +00ce1c70 00ce3d70; C_THINGDTOR_1 10 rows (+00d374a0), 36 rest: state/lists/THING_LEFT_2026-12-27.tsv.
- backup pushed ~16:00; next ~16:30
- 14 rows with local CSpawnedFuncBase (B2/SPAWNED_LOCALS.tsv) rest: names right, no open table.
- 15:55 (clock): C_GRAPHBANK_1 v2 QUEUED 0853794ab0; _2 in gate at A. Watcher log_seen569.
- 15:58: C_COMBATACT_1 (26 rows, 8 headers) ACCEPTED for build; asked A MAY 0085c360 00868430 008e48d0 008e4940; claims written.
- C_SPAWNEDHDR_2 LANDED 10e12365a1, claims done, census. Watcher log_seen570.
- 16:08: C_TAVERN_1 sha 9aa2f09188 READ, not accepted: switch FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY to be tried (8 PK_DEBT lines go); read copy rd_TAVERN_1, new sha + differences to come.
- C_GRAPHBANK_1 LANDED 871759669c (1819 tables, 249 left by A's count); MAY lines of C_COMBATACT_1 IN. Watcher log_seen571.
- 16:07: C_SPAWNEDHDR_3 ACCEPTED 3092ffafb7 (read copy rd_SPAWNEDHDR_3). C_SPAWNEDPROC_1 37 rows. Log entry of 15:40 corrected (wrong switch name was mine): copy names from the file, not from memory.
- 16:15: C_SCRIPTHANDLE_3 = 5 clean rows (00ddd030 00e3e720 00e68b20 00f045e0 00f14770) + CDefPointeeBase group 00f28810 00f280a0 00f342b0 00f34bf0 00f353f0 if clean; 18 rows wait on the movie handle 006e7bd0/006e7b80 (two forms to try), 4 out (need hidden flag / unsolved: 00d29db0 00d2a180 00ef3f00 00eff930). C_TAVERN_1 rebuilt with size switch, debt gone.
- 16:20: C_SPAWNEDHDR_3 STORED 4210268df9 (138 files), log entry. C_NAVSOUND_1 built, comes for reading; C_CTCPLAIN_1 next at B2's lock.
- 16:22: C_HEROCOMBAT_1 STORED 7f9d9b1841 (109 files; FORCE_STOP_READ + SHIP_UNUSED_OK, read), log entry.
- 16:23: C_TAVERN_1 v2 ACCEPTED ff389a2dcd (read copy rd_TAVERN_1b, take/store from there), gate next. Movie handle forms a+b do not work (CB2), figures come.
- 16:24: C_SCRIPTHANDLE_3 = 14 rows (10 + 00f33d00/20/40/70), headers ACCEPTED (CFireHeartPatternDef IMPLICIT_DTOR, CAT_Sentry), claims in; builds next. Movie handle: figures in CB2 STATE, 18 rows parked. Watcher log_seen572.
- 16:25: backup pushed; next ~17:00.
- 16:29: C_OPENTAB_2 headers ACCEPTED; asked A: 16 MAY lines + size_stretch line 004d6320. 00415e50 (OPENTAB_1) measured NO for size_stretch: must keep alignment 16 or leave the kit. C_HEROCOMBAT_1 + C_SPAWNEDHDR_3 QUEUED. Watcher log_seen573.
- 16:30: B2: C_NAVSOUND_1 = 15 rows (+00aacb10 00aacb50 00aacda0 00aacef0), C_COMBATACT_1 28+ rows (claims 7 more in), C_CTCPLAIN_1 built, sha next (0079c570 007a62d0: old stand-in table name goes; fine).
- 16:31: C_OPENTAB_2 = 62 rows, 18 MAY lines asked (+0044bc10 004f9d15), build waits for size_stretch 004d6320. C_OPENTAB_1 = 55 rows (00415e50 stays as at HEAD), checks run, sha next.
- 16:33: A: 16 MAY + size_stretch 004d6320 IN (merged 4f7762e052); 0044bc10 004f9d15 open at A. Watcher log_seen574.
- 16:35: C_TAVERN_1 STORED 9e73642a4c (62 files), log entry. 005ec0f0 taken from ED1 by claim line.
- 16:37: C_OPENTAB_1 (55) ACCEPTED 2b93de3483 (read copy rd_OPENTAB_1), gate next.
- 16:38: C_SPAWNEDHDR_3 LANDED 3b1026f123; all 18 MAY lines of C_OPENTAB_2 IN. Watcher log_seen575.
- 16:39: claims for C_OPENTAB_2 written (ED1/ED2 rows taken by rule).
- 16:40: C_CTCPLAIN_1 (B2/D2, 54) ACCEPTED b7692643b0 (read copy rd_CTCPLAIN_1), full gate on B2 next.
- 16:41: C_OPENTAB_3 (CB1, 68): header texts ACCEPTED, no MAY line, claims in; 004ab470 = _List_base<CThing*> ctor. B2 now does the ED-list check itself (B2/ed_hits).
- 16:42: C_TAVERN_1 QUEUED 60c682048b. Watcher log_seen576.
- 16:48: C_OPENTAB_2 67 rows (+004663ae 004e78d4 004e793c), 3 more MAY lines asked (21 in all), claims in.
- 16:49: C_SCRIPTHANDLE_3 14 rows, builds next; home 00cdbf70 needs its right name (later kit).
- 16:50: C_SCRIPTHANDLE_3 16 rows (+00f33b90 00f2d6e0).
- 16:51: C_HEROCOMBAT_1 LANDED db7748b20b (A counts 1832 done, 238 left => 1830). Watcher log_seen577.
- 16:53: C_OPENTAB_1 STORED 68c3d6b252 (107 files, SHIP_LOCALMODEL_OK read), log entry.
- 16:56: C_TAVERN_1 LANDED 71938cb3dc (1835-2=1833 done, 235 left); README named 11 tests NOT in kit -> corrected, CB2 makes C_TAVERN_2 (tests only) after C_SCRIPTHANDLE_3. C_CTCPLAIN_1 STORED 6e24d26d18, log entry. NEW READING STEP: README test claims vs _test.cpp lines in FILES.tsv. C_OPENTAB_2 MAY lines all in (21). Watcher log_seen578.
- 16:58: backup pushed (CB1 STATE.md had passed the 200000 limit of rescue.py; 390000 for STATE.md now). Next ~17:30.
- 17:00: watcher log_seen579.
- 17:00: C_THINGDTOR_1 = 12 rows (+00da6740 00e33b00); C_SPAWNEDPROC_1 waits for landing of C_SPAWNEDHDR_4 (both change 00eeea90 00eeed20).
- 17:05: C_SPAWNEDHDR_4 ACCEPTED be98f1f3cd (gate on B2). C_CTCPLAIN_1 QUEUED da35d54ac6; A: 7 deleting dtors with old names -> C_CTCPLAIN_2 (D2): 00732c90 00770aa0 007bba30 007c3e70 007dfc80 007e5b10 008ece80. C_OPENTAB_4 (CB1, 43): headers ACCEPTED, claims in. C_SCRIPTHANDLE_3 17 rows (+00cdbf70). C_TAVERN_2: 11 tests + 4 PassPattern edits agreed. Watcher log_seen580.
- 17:07: C_ACTPTR_1 (B2/D2, 58): headers ACCEPTED, claims in, SIX MAY lines asked (00711fd0 00717e60 00903610 00903660 00905130 009036a0).
- 17:08: test audit CB2: C_JACKRUSH_1 C_PSCTAB_1 C_PERSTAB_1 C_SHADERTAB_1 READMEs corrected, A told; C_TESTS_1 = 17 tests (11 tavern + 6), CB2. CB1 to audit its kits.
- 17:09: C_OPENTAB_1 LANDED 2dd4be12f3 (A 1861 => 1859 done, 198 left), census full. Watcher log_seen581.
- 17:10: watcher log_seen582.
- 17:13: test audit finished for CB1 and CB2 lanes; C_BANK_LISTS_1 C_LISTDEL_1 C_TABREST_1 corrected; tests of 00c0f8e0 01211200 are still models (later). C_ACTPTR_1 MAY lines IN.
- 17:14: watcher log_seen583.
- 17:15: C_CTCPLAIN_1 LANDED 16307bd522 (A 1884 => 1882 done, 172 left), census full.
- 17:16: wt_cb4 removed again (clean, pushed 835e36e5c1, unused; recreate: git -C wt_coord worktree add --detach $S/wt_cb4 835e36e5c1).
- 17:17: C_ACTPTR_1 59 rows (+009054d0). ~CActionBase users 00713180 00713200 00716790 00717c50 007e71d0 009051f0 00905290 (+thin 00719120 0071a430) -> C_ACTPTR_2 with 00718630 00719150 00719cb0 007e7e40.
- 17:18: watcher log_seen584.
- 17:21: open rows 172 divided: research/PLAN_D1.md (D1 script rows + C_SCRIPTBASE_1 00cb8110 00cbd4f0 00eff930).
- 17:21: C_CTCPLAIN_2 (10 rows) yes; C_ACTBASE_1 = own kit for ~CActionBase (D2).
- 17:22: D2 HARD: 007876d0 00850410 009e99c0 00b0f310 00900241; 00d71b30 THING_LEFT.
- 17:25: C_SPAWNEDHDR_4 STORED e8fc57fb92 (138), log entry + question to A (fold_list lines 3,4 for C_ACTBASE_1). C_ACTPTR_1 10th header yes. C_ACTBASE_1 23 rows, claims in.
- 17:27: C_OPENTAB_5 (CB1, 36 rows): headers ACCEPTED (6; CTCWeapon #error asked), claims in. CEnvironment kit drafted next (006b4900 006b7360 006b7380), headers to me first.
- 17:28: C_NAVSOUND_1 (15) ACCEPTED c969692a1f, gate on B2. CB1: _3 and _4 merge into C_OPENTAB_3 (111 rows), _5 alone.
- 17:31: watcher log_seen585.
- 17:31: C_SPAWNEDHDR_4 QUEUED 377c482181. A takes the two fold_list lines out itself after C_ACTBASE_1; sources 00712000 007e7280 still spell ~CActionBase (told B2).
- 17:33: C_THINGDTOR_1 (12) ACCEPTED e971f16d9f, gate on B2. C_SCRIPTBASE_1: header CShowTargetedThingHealthScript.h yes, claim in. ??_GCIsThingAlive: figures first (233 rows).
- 17:33: backup pushed; next ~18:03.
- 17:36: C_NAVSOUND_1 gate STOPPED (tests 00a21f50 00a22330 ask _msize of freed block; trigger unknown); sha void; D2 repairs 3 tests, new sha comes. C_CTCPLAIN_2 = 10 rows + 8 test repairs (yes), rebuilt. Asked A: print output of failed test.
- 17:37: C_SCRIPTHANDLE_3 (17) ACCEPTED fbcdf16666, gate by CB2; then C_TESTS_1, C_SHAPES_1 (18 rows, 00762620 in, 00761f40 out).
- 17:37: B2: all its drafts free of _msize on freed blocks; C_THINGDTOR_1 in the gate; a second rare one-off deviation on B2's machine known from C_SCRIPTSLOTS_1 (00cdec30), cause open.
- 17:39: watcher log_seen586.
- 17:40: C_SPAWNEDHDR_4 LANDED d7705c37a7, lcheck 3 named, claims done, census full; 1882/2000, 172 rows. C_SPAWNEDPROC_1 may start.
- 17:42: C_THINGDTOR_1 STORED 51c1225f21 59=59, log entry to A. C_OPENTAB_6 = CEnvironment (11 rows) header text to read: lanes/CB1/pm/o6_headers.patch
- 17:42: C_OPENTAB_6 (CEnvironment, 11 rows, 8 headers): headers ACCEPTED, claims in; after _2. OldWindSpeed offset wrong (+0xC19) under _UPDATE/_TICKSTATES: later.
- 17:43: C_SCRIPTHANDLE_3 STORED 1fbc437944 58=58, log entry to A. CB2: C_TESTS_1 builds, C_SHAPES_1 behind. CB2 later: small NAME kit 00f33470 00f334a0 00f334c0 00f344f0.
- 17:44: C_OPENTAB_6 now 12 rows (+00886430), 7 headers, all ACCEPTED incl. OldWindSpeed cure; MAY line ??1CEnvironment 006b7380 asked of A.
- 17:44: C_SCRIPTBASE_1 (B2/D1) = 00cb8110 00cbd4f0 00eff930 00eeef70 + includer 00effcd0, claims in. ??_GCIsThingAlive: 14 landed rows (00e1e7a0 00e20600 ..) have all three copies right -> one object CAN; D1 looks for the form.
- 17:45: D2 repaired 3+8 tests (own free counting; _heapwalk is no good model under Wine). C_NAVSOUND_1 rebuilding, C_CTCPLAIN_2 18 tests; C_ACTBASE_1 25 rows incl. 0099a300; C_ACTPTR_1 clean, waits for lock.
- 17:49: C_TESTS_1 (17 tests) ACCEPTED ed7f4e4a86, gate by CB2; C_SHAPES_1 builds.
- 17:51: watcher log_seen587.
- 17:52: A queued C_THINGDTOR_1 6e3f8feffa and C_SCRIPTHANDLE_3 ae856bc491; verify_and_land.py prints TEST OUTPUT now; MAY line 006b7380 IN; A wants C_CTCPLAIN_2 before a kit with one of the eight test rows; A: 00f33b90 writes ??_7..GenericType table -> CB2's small kit.
- 17:52: C_NAVSOUND_1 second version ACCEPTED e5fa05ef93, gate on B2. 00778d60 landed as CTCDCameraPoint::Construct, should be CTCDNavigationSeed::Construct (C_ACTPTR_2 plan).
- 17:53: C_THINGDTOR_1 LANDED d1cae12243, lcheck 0 differing, claims done, census full.
- 17:54: census full for C_TESTS_1 gate. New small kit C_SUBCOMP_1 (CB2): ten rows + homes 00f33470 00f334a0 00f334c0 00f344f0, claims in. C_SHAPES_1 now 19 rows (+00765810).
- 17:55: C_SPAWNEDPROC_1 38 rows (+00eeee40); 00d33280 to D1. ??_GCIsThingAlive: 397 objects, 231 wrong; 10 curable, 160 call ~CIsThingAlive (stay, list by address); D1 cuts a good row down (<=25 compiles).
- 17:56: watcher log_seen588.
- 17:57: ??_GCIsThingAlive CLOSED: needs a source file with several functions (first Main expands ~CIsThingAlive, a later one calls it); 231 rows listed in B2/THING_ALIVE_LEFT.tsv (FullDecomp-B); knowledge for the whole-file form of scripts.
- 17:58: C_TESTS_1 gate PASSED c506676432, NOT stored: ship_c.sh line 10 finds no rows (tests only); asked A (a) parser takes _test.cpp or (b) tests join next kits.
- 17:59: C_NAVSOUND_1 STORED 936d04b13b 72=72, log entry. CB1: _5 = 36 + 13 (CEnvironment, +00887b00) = 49 rows; _3 = 111; _2 build 4 runs (CDrawn novtable).
- 18:00: backup pushed; next ~18:30.
- 18:00: watcher log_seen589.
- 18:01: C_SCRIPTHANDLE_3 LANDED bd5d2b391f, lcheck 11 differing = the README's, claims done, census full; 1885 (-2 = 1883) done, 161 rows left. Waiting at A: C_NAVSOUND_1; question C_TESTS_1.
- 18:01: NEW kit C_GSITAB_1 (CB1, ~27 rows, table 0x01260F0C 918 slots: 23 homes + 006e7740 006e7d50 006e7150 006e7180), claims in; those last rows taken from D1's plan (B2 told). After C_OPENTAB_5.
- 18:02: C_ACTPTR_2 (B2/D2, 7 rows 00715710 007158f0 00778d60 00779d20 0080c250 0082d920 00833800; 4 header switches; 00778d60 -> Construct@CTCDNavigationSeed) YES, after C_ACTBASE_1; C_ACTPTR_3 (00845350 008455c0 008c4cb0 0094d020 00956ce0 00977820) later.
- 18:04: watcher log_seen590.
- 18:05: C_TESTS_1 STORED 9a5138e71a 53=53, log entry; C_NAVSOUND_1 queued 79932bdfa4. Later: 009d88d0 scaffolding into unnamed namespace. lfc/ship_c.sh = A's version, line 4 with FullDecomp-C.
- 18:09: watcher log_seen591.
- 18:09: C_NAVSOUND_1 LANDED 1787cd1857, 0 differing, claims done, census full; 1891 (-2 = 1889) done, 153 rows. C_TESTS_1 queued d87c19b7d3.
- 18:12: C_SUBCOMP_1 (CB2, 16 rows, +00f26400 00f2d6e0) claims in; GONE stop of the GenericType table: asked/told A in the log, build may go, DON'T STORE before A's answer or a reasonable wait. C_SHAPES_1 25 rows (6 includers joined) builds.
- 18:15: ACCEPTED C_SPAWNEDPROC_1 3602e5cb.., C_SCRIPTBASE_1 4bef14c3.. (rd_*), gates at B2. C_SUBCOMP_1: PRE6 stops, question to A in the log: VT_ACCEPT for ten rows. C_SHAPES_1 prekit.ok 2 lines YES (checked). C_GSITAB_1 29 rows, headers accepted, claims in (+008abba0 008a0260). C_ACTPTR_2 8 rows (+0082cfd0). D1 next C_SCRIPTREST_1: 00e0f4e0 00d33280 + 00d9feb0/00d9e930 00e7f1f0/00e7ef70; 00ce15e0 00df4be0 wait for the movie handle's ??_G.
- 18:16: C_SUBCOMP_1: CB2's 'thin rows equal' was wrong for 00f33470 00f334a0 00f334c0 (no code in the object); they become own files, trial runs; 00f344f0 00f26400 being re-read. C_SHAPES_1 build first.
- 18:17: C_GSITAB_1 statics: 01380c34 DefaultCameraTagIndex, 013bad00 CameraLine (3 PDBs, private); 00716b30 00712e40 keep old spellings = open, for D2's talk kit.
- 18:17: watcher log_seen592.
- 18:18: A's YES to ten VT_ACCEPT lines (log 18:16; conditions per row in README) -> CB2 told. C_TESTS_1 LANDED 104771e5e8. A's queue is empty.
- 18:23: C_ACTPTR_3 (6 rows, CTCTavernGameMaster.h SetGame) list YES. NEW_ROWS bytes column: allowed by CONTRIBUTING.md 'What not to commit' (oracle TSVs hold the short spans); told B2. C_CTCPLAIN_2 built 352d085ae0, B2 reads.
- 18:26: C_SPAWNEDPROC_1 STORED bbc54e1fc2 94=94, log entry. ACCEPTED C_CTCPLAIN_2 352d085a. C_SUBCOMP_1 17 rows (+007e3930, claim). C_SHAPES_1: 3 unforeseen moves (all better) -> EXPECTED_MOVES by hand?
- 18:26: OPEN WITH THE OWNER: bytes column of NEW_ROWS.tsv for 0082cfd0 (36 bytes): B2's permission check stopped it, B2 asks the owner there. NOT filled here either; C_ACTPTR_2 can go without that row. C_SCRIPTREST_1 (D1, 6 rows: 00d9e930 00d9feb0 00e7ef70 00e7f1f0 00e0f4e0 00d33280) + header YES.
- 18:27: C_SCRIPTBASE_1 STORED 9c235154bb 44=44, log entry.
- 18:27: C_SCRIPTREST_1 six rows YES (unused ~CIsThingAlive 14->25 bytes, precedent C_SCRIPTPRED_1; DIFFCOPY entries). C_ACTPTR_2 back to 7 rows without 0082cfd0 (bytes column = owner's decision, asked).
- 18:28: C_SCRIPTREST_1 +00d9fed0 +00e7f210 (thin rows) = 8 rows YES.
- 18:29: C_SHAPES_1 = 27 rows (+006dfe70 006e13e0): 01380104 is anon DEFAULT_RHSET (3 PDBs; verified). If the measured move line differs: read it again.
- 18:30: watcher log_seen593. C_OPENTAB_2 sha 9281b9f7.. being read.
- 18:31: C_OPENTAB_2 ACCEPTED 9281b9f7.., rd_C_OPENTAB_2, gate at CB1. Store with SHIP_UNUSED_OK=1 (3 copies as at HEAD, read; 004F9DF8's one is held by its own table: say so in the log entry).
- 18:32: backup pushed b428253bc5; next ~19:05.
- 18:33: C_CTCPLAIN_2 STORED deb64aeebc 65=65, log entry.
- 18:37: CB2 wanted to remove w_/run_ of C_TESTS_1, C_SCRIPTHANDLE_3 and w_C_TAVERN_1 in lanes/CB2 (658 MB, landed kits); declined by the safety check -> USER asked; nobody removes before a yes. C_SUBCOMP_1 then C_SHAPES_1 build.
- 18:39: watcher log_seen594.
- 18:39: SPAWNEDPROC_1 02532c56dc and SCRIPTBASE_1 54424843b0 LANDED; lcheck ok (10 differing = README section 3 / 0); tcount 1892-2=1890, 148 rows left; claims done, census to refill.
- 18:43: C_COMBATACT_1 ACCEPTED 714d9c7e.., rd_C_COMBATACT_1, gate at B2.
- 18:45: movie handle ??_G (006e7bd0): right when a function of the object calls ~Movie 006e7b80 (D1; B2/MOVIE_LEFT.tsv 196 rows, 89 only 006e7ab0). Asked D1 to try never-called scaffolding on 00ce15e0 00df4be0 00d22880 (<=12 compiles); if ok: read text, ask A before many rows. C_COMBATACT_1 gate runs at cc78c03793. CB2 told: rows with 'both' first.
- 18:48: watcher log_seen596.
- 18:49: C_CTCPLAIN_2 LANDED e646d4f0eb, lcheck 0 differing, claims done, census full.
- 18:50: B2 asks: C_ACTPTR_1+C_ACTBASE_1 = one kit 84 rows: YES; 13 PK_DEBT lines (home 00711fa0 via 00905360, emitter 00903710): YES, A's order_link pairs, no ring.
- 18:51: C_SUBCOMP_1 ACCEPTED c25baebc.., rd_C_SUBCOMP_1, gate at CB2 (VT_ACCEPT 10 lines, A's yes 18:16).
- 18:52: asked A about NullCoord bindings 0143e8e4/e8 (00e0f4e0 waits; draft kept at B2). C_SCRIPTREST_1 = 7 rows. Movie ??_G helper idea: does NOT work (3 of 3), closed; 00ce15e0 00df4be0 00d22880 00d29db0 00d2a180 open until whole files.
- 18:53: C_COMBATACT_1 STORED 5571ef77c8 100=100, log entry. After landing release 008e4be0 008e4d20 009785f0 00978610 00978630.
- 18:55: C_SHAPES_1 third line yes (01380104 for DEFAULT_RHSET only), build again. MOVIE rows: ten 'both' rows tried by CB2, none usable -> ALL movie-handle rows rest (B2 told). CB2 next: 00e02950 00f051d0, then nine tests of C_TESTS_1. C_SUBCOMP_1 gate since 18:51.
- 18:56: C_SUBCOMP_1 STORED e37d69d18e 65=65, log entry.
- 18:58: C_ACTPTR_1 = 83 rows (with C_ACTBASE_1), novtable condition in CTCScriptedControl.h:90 YES (new switch FABLE_RETAIL_VT_CTCSCRIPTEDCONTROL_ACTIONBASE); no PK_DEBT, no order pairs. C_ACTPTR_2 building.
- 19:02: C_OPENTAB_2 STORED 3d2c231972 120=120 (overrides FORCE_STOP_READ SHIP_UNUSED_OK SHIP_DIFFCOPY_OK SHIP_LOCALMODEL_OK), log entry asks A about 004F9DF8's copy. _3 builds on 26005b61f7, gate after _2 landed. watcher log_seen597.
- 19:03: backup pushed; next ~19:35.
- 19:05: C_ACTPTR_2 ACCEPTED 8e9fc614 (gate on B2, rd_ saved). C_APPEAR_1 (D2, 25) list+headers YES; MAY 007a6650 asked; must take C_OPENTAB_2's CMultiStaticMeshDef.h. D1 gets singles 009e99c0 00b0f310 007876d0 00850410 00900241, then 00415e50; 00e386e0 into a D1 kit with order pair 00ef7ab0:00e386e0 (no ring, checked). CB1 later: 004f9df8 0067cc50 0067cdd0 with PK_DEBT+pair. 148 open split: OPENTAB_2 24, movie 23, COMBATACT 15, OPENTAB_3 13, APPEAR 12, ACTPTR_1 12, OPENTAB_5 8, ACTPTR_2 7, ACTPTR_3 6, singles 5, SCRIPT_LEFT 5, GSI 3, SHAPES 2, SCRIPTREST 2, CB2 2, others.
- 19:08: C_COMBATACT_1 LANDED 3ccba952da, lcheck 0 differing, claims done; 1904-2=1902 tables, 133 rows left; census full. OPENTAB_5 now 57 rows (8 CEnvironment claimed, no switch). watcher log_seen598.
- 19:08: C_SHAPES_1 VT_GONE line for 006e11f0 YES (checked in exe), rebuild, then steps 6 6b 7b + sha. C_TESTS_2 (CB2, 10 rows: 00e02950 + nine tests) YES, build after SHAPES. 00f051d0 RESTS (1272 1384 1416 1480 for 1224).
- 19:09: OPENTAB_5: 8 CEnvironment rows' objects identical, evidence +0xC1C at 006b64e8/006b64ef given; GetRainStrength strong pair (006b3ff0/006b2bd0) stays open as at HEAD. OPENTAB_3 build 2 runs.
- 19:12: C_SUBCOMP_1 LANDED 5d91958eb1; C_OPENTAB_2 QUEUED 6693c18c01 (004f9df8 stays OPEN work: draft whose only difference is an unused copy may come); MAY 007a6650 in (RENAMED.tsv line needed: HEAD's name lacks NTCMessages). watcher log_seen599.
- 19:13: C_ACTPTR_2 STORED da66820e33 55=55, log entry. Next at B2 lock: C_SCRIPTREST_1, C_ACTPTR_3.
- 19:14: C_ACTPTR_3 ACCEPTED 041c0e63 (gate on B2; all 6 rows on ED1/ED2 lists but claims C). C_APPEAR_1 26th row 0071ee70 YES (name 2 PDBs).
- 19:17: C_SCRIPTREST_1 ACCEPTED 7db8f005 (gate B2, rd_ saved). D1's plan for singles (009e99c0 00b0f310 00850410 00900241+0090027f, 007876d0+004d483f+004d486f) YES; MAY 004d483f asked; claims in.
- 19:18: C_TESTS_2 ACCEPTED cb73a8ce, gate at CB2. Disk 2.5 GB.
- 19:21: C_ACTPTR_3 STORED 6c8fecf60c 50 files, log entry; C_ACTPTR_2 QUEUED 51d356da8d; later row 00778de0 CTCDNavigationSeed::Create. C_SCRIPTREST_1 gate at B2. watcher log_seen600.
- 19:23: C_SCRIPTREST_1 STORED 432fc46cbc 55=55, log entry. C_CARDVEC_1 (CB1 later kit, 34+ drafts: nine later rows, 004ebdf1, 12 new claims + 0067cdd0 from ED4, CCardDef.h); 004ebdf1 needs DESCRIPTIVE line (told A). 00778de0 = NEW row, waits for owner like 0082cfd0 (bytes in public repo). Novtable question closed (7 rows, none wrong). C_ACTPTR_1 before build.
- 19:24: MAY 004d483f in; D1 engine kit may build; C_ACTPTR_3 QUEUED 002659df41. watcher log_seen601.
- 19:27: C_TESTS_2 STORED 9fdc1b8987 46=46. CB2 next C_PGUI_1 (CPlayerGui: 00437500 004387f0 00438aa0 0043a080 0043a380 0043cb60 + CScreenMessage header), claims in; draft only.
- 19:31: C_OPENTAB_2 LANDED 814dc5e0e1 (lcheck 325 equal / 0 differing), 1918-2=1916 tables, 109 rows left, census full, claims done. C_OPENTAB_3 gate free after reading. C_CARDVEC_1 (33 rows, 004f9df8 out = open work) headers YES. Backup pushed; next ~20:05. watcher log_seen602. Disk 2.3 GB.
- 19:31: D1's engine kit = C_ENGCLASS_1 (7 rows); optimize(s) round header in 007876d0 YES; 00b0f310 only by explicit instantiation, no inline_depth, else out.
- 19:32: CB1's own temp dn_* + rfiles.lst (470 MB) may go (its mktemp files). CB1 GROUP 1 = build folders of LANDED kits 630 MB (lanes/CB1: out/C_OPENTAB_2 run_C_OPENTAB_2 run_pre_C_OPENTAB_2 pm/base_o2pre.idx s56_C_OPENTAB_2 t6b_C_OPENTAB_1 s56_C_HEROEXP_1 s56_C_CREATUREDEF_1 t6b_C_OPENTAB_2): USER ASKED, wait for yes. C_QUADRICS_2 (20 rows) by CB1 after C_CARDVEC_1.
- 19:34: C_ACTPTR_2 LANDED e00b1fffdf; A: 1920-2=1918 tables, 102 rows left (tree already has C_ACTPTR_3's sources: 1923/96). C_TESTS_2 QUEUED 6d11639fdc. watcher log_seen603. CB1's temp files gone, disk 2.7.
- 19:34: C_OPENTAB_3 build 2 through; LEFT_OK line for 0071ac70 YES (exact text); callers 00714f60 00717450 00864580 need ?SetEmoteText with EEmotePriority@1@ = small later kit CB1.
- 19:37: asked A about size_stretch for 00415e50 (B2/D1 form ready); not built before answer. C_SHAPES_1 sha ccfbc619 in reading.
- 19:38: C_SHAPES_1 ACCEPTED ccfbc619 (gate CB2). C_ACTPTR_3 15a693890a + C_SCRIPTREST_1 d50263bf8c LANDED, claims done, lcheck 0 differing; count 1923/2000, 94 functions left; census refill running; watcher brluasdyz log_seen604.
- 19:40: C_OPENTAB_3 needs build 3: +3 callers 00714f60 00717450 00864580 (114 rows), LEFT_OK dropped, test 006e3890 (claimed), 12 tests to repair.
- 19:42: 00415e50 = A says NO (rule stays; edge rows as ONE list later, A asks the owner; B2/ALIGN_EDGE.tsv). Watcher b1yaamwsn log_seen605. Asked B2 how far C_ACTPTR_1 is.
- 19:44: B2: CPredicate_And rows 00ef6f40 00ef6fe0 00ef7060 CLOSED (homes 00ef6e40 / 00ef5b80 of ??_G contradict in one text; B2/WIP/IDEAS) = stay hard cases. 00efeb60 856/751 bytes, 8 tries left. C_ACTPTR_1 post-build checks running.
- 19:47: OWNER SAID YES (chat): build folders of landed kits may go AS LONG AS the kit is applied on FullDecomp. The 14 items are deleted (checked: 7 kits landed, files identical at the landing commit). Same rule for later landed kits: check landing commit is on origin/FullDecomp first. 36 bytes 0082CFD0/00778DE0 still OPEN.
- 19:49: C_SHAPES_1 STORED 04a175ec8e, log entry to A (queue awaited). C_TESTS_2 LANDED a25652d182 (claims done; lcheck/census to do). NullCoord lines OUT 403b5a8faa: 00e0f4e0+00e386e0 free for B2/D1 (claims in). C_PGUI_1 headers ACCEPTED, may build. Second name g_ZeroVector of 0143e8e0 (witness 00d6b240) = later. 93 functions left.
- 19:51: B2/D1: 00efeb60 SOLVED on trial objects: cause = loop macro 'if (false){} else for(;;Game->NewScriptFrame())' halves cl's run estimate (FableWin.exe: xor reg,reg; je at loop head). May reopen 00ef3f00 00da4e30 00d71b30 00ef87d0 and the 23 movie rows: D1 screens all, 4 compiles each. C_SCRIPTREST_2 = 00e0f4e0 00e386e0 00efeb60.
- MOVIE_TEN.tsv is in agents/C/state for B2; D1 measures all movie rows, CB2 none.
- 19:52: OWNER (chat): 'The 36 bytes must be recreated code not taken straight from retail' = 0082CFD0/00778DE0: write C++ that compiles to it; NO retail bytes copied into the repo.
- 19:53: way for 0082cfd0/00778de0: C++ (B2/D2), NEW_ROWS bytes column from OUR object, never from Fable.exe; log entry to A; told the owner how I read it, correct if they object.
- 19:53: B2 leaves the bytes column EMPTY and asks the owner there directly whether filling it from our own object is meant. Do not fill it here before the owner's answer.
- 19:55: C_SHAPES_1 QUEUED 427f17a280. C_OPENTAB_3 = 115 rows (+00713290 CActionTalkBase::GetText), build 3 next, all 115 tests pass on trial. C_QUADRICS_2 headers ACCEPTED+claimed. Backup pushed 20dbc1f54e; next ~20:30. Watcher log_seen608.
- 19:55: CORRECTION B2: 00efeb60 is NOT whole: used ??_GCIsThingAlive 30 for 45 bytes as at HEAD (THING_ALIVE_LEFT.tsv). May go into C_SCRIPTREST_2 named in the top list, stays on functions left. Reopened rows whose Main calls ~CIsThingAlive/~Movie = natural text only, not whole.
- 19:58: C_SCRIPTREST_2 pre-build clean, header CBenTestScriptsScript.h ACCEPTED, waits for lock at B2 behind C_ENGCLASS_1. Screen: most movie rows have NO loop head; with heads: 00ef87d0 00d2a180 00dc93f0 00dd4ad0 00e06440 00f0a960. C_ACTPTR_1: 01380fb9 -> agree_unverified YES (Ego_r local static FirstTimeInit), pre-check again.
- 19:59: C_SHAPES_1 LANDED 9a5a8611af, claims done. A: no landing step fills the bytes column (apply_new_rows copies it as is). Count 1924/2000, 91 functions left. Watcher bv0doe9q5 log_seen609.
- 20:00: census full after C_SHAPES_1.
- 20:01: deleted CB2 run_/w_ of C_SHAPES_1, C_TESTS_2 (landed, owner's rule). C_PGUI_1: pre-build stop vector<float>::resize (0x00442770) cured by the existing switch; build queued again.
- 20:04: SCREEN DONE: loop form cures no further row (B2/WIP/DONOR); movie rows rest, cause = nested member call in expanded member; D1 looks at class records once. The 91 left sorted: 25 RESTING, rest in kits (OPENTAB_3/_5, GSITAB_1, CARDVEC_1, ACTPTR_1, APPEAR_1, ENGCLASS_1, SCRIPTREST_2) except 007ebdd0 + 00693c70 (D1 next, C_ACTTAB_3), then 00f051d0 loop head, 00415e50 waits.
- 20:04: B2: 007ebdd0 = ~CTCActionUseBed (??_G 83 for 28); D1 tries 007876d0's form with 004dac1a thin; + 00693c70 = C_ACTTAB_3, plan to me first (maybe MAY line for 004dabbc). Then 00f051d0.
- 20:06: asked A MAY lines 004dabbc (C_ACTTAB_3, plan YES) + 00713290. C_OPENTAB_3 = 114 rows again (00713290 out; proposed to CB1: strong row under PDB name via declared-only switch). C_APPEAR_1 building at B2.
- 20:07: class records compared, no cure: movie rows REST for good, CScriptThing.h untouched (B2/WIP/DONOR/METHOD_DONOR.md). D1 drafts C_ACTTAB_3.
- 20:10: C_PGUI_1: 0043cb60 own small file (explicit instantiation), all 12 tests link; PeekGuiDef 3 definitions as HEAD = open work; build next.
- 20:11: A: MAY 004dabbc YES (87c72ea6c0); 00713290 stays STRONG. Watcher bbnfnlit9 log_seen610.
- 20:12: NEW later kit C_TALKBASE_1 (CB1, after C_QUADRICS_2): 007132c0 00713290 00714f60 00717450 one unit, GetText strong out of line (A's proof 20:08; coordinator/fwcallers.py = inline or written).
- 20:16: C_ACTTAB_3 (B2/D1) trials equal, now 5 rows: 004dabbc 004dac1a 007ebdd0 00693c70 +00696830; DIFFCOPY 3 unused copies YES, optimize s at file end YES; header text awaited. C_ENGCLASS_1 building.
- 20:17: 00711fd0 MAY line stands (4 objects in Ego_r); fwcallers.py blind for virtual inline functions, told A. C_ACTPTR_1 being BUILT AGAIN (test 009054d0, access letters 00717bc0 0071a5a0), C_APPEAR_1 follows (two flag lines were missing).
- 20:18: C_ENGCLASS_1 ACCEPTED 554ab2e9 (gate on B2, rd_ saved). C_SCRIPTREST_2 next at B2's lock, then D2's two.
- 20:18: checked landed kits without HOME_CHANGE.tsv for silent strong->any (see output)
- 20:19: 00711fd0: proof 'four objects' WRONG (folded address; compare proc_name in egor_obj_functions.tsv); asked A whether the MAY line stays on the place alone. C_ACTPTR_1 gate only after A's answer.
- 20:20: asked A for 3 pairs in link_order_first.tsv (00ef7ab0:00e386e0; 00450e6e, 0045170f:00693c70). C_SCRIPTREST_2 waits for it. CTCActionUseBed.h header YES. C_ENGCLASS_1 gate running.
- 20:20: C_OPENTAB_3 BUILD 3 started 20:21 (114 rows). C_TALKBASE_1 drafted, header one-line change YES (GetText declared only).
- 20:21: C_PGUI_1: twoname stop 004387f0 = row's own old binding line; per-kit TWONAME_OK.txt with exact text allowed (no general rule); proofs with sha: delete line in TABLE_CHANGES.tsv + old name in no new object.
- 20:22: C_PGUI_1 TWONAME_OK: 3 exact lines (004387f0, 00442770, 0129aaf4). LATER names kit: 0129aaf4 = CCharString::NullChar in 00404720 005dcf70 009eb2c0 009eb590 00a63db0; 00442770 in 007020d0 00bcd660.
- 20:24: C_ENGCLASS_1 STORED a0b84c5bd2, log entry to A; queue awaited.
- 20:26: 00f051d0: equal only with a switch holding inline_depth(0) = NO (owner's note 2026-11-02); one compile left without the pragma, else rests for good (B2/WIP).
- 20:26: C_PGUI_1 BUILDING since 20:24. NEW: C_MISSROWS_1 (CB2, 12 functions without a row, all equal as C++; bytes column EMPTY until owner answers, like 0082cfd0/00778de0 = 14 functions); C_NULLCHAR_1 (CB2, 7 rows, names) goes FIRST. Claims in.
- 20:28: A: 00711fd0 STAYS; 3 order pairs IN; C_ENGCLASS_1 QUEUED 5cf930a5c9; home 009e9900 to be respelt to CArray by a later kit. B2 told. Watcher bb7hrf2zq log_seen611. Backup now, next ~21:00. OWNER QUESTION open: list bytes from our own object for 14 new functions (0082cfd0 00778de0 + 12 of C_MISSROWS_1).
- 20:31: 00f051d0 CLOSED (1,240 of 1,224 without pragma; B2/WIP/00f051d0) = rests. C_SCRIPTREST_2 behind C_ACTPTR_1 at B2's lock; C_ACTTAB_3 finished, waits for C_APPEAR_1 landing.
- 20:36: C_NULLCHAR_1 = 9 rows (+00a64230 00887830), claims in; header texts to me before build. C_PGUI_1 build passed, PRE6 running.
- 20:37: C_ENGCLASS_1 LANDED 8a7ca3c84c, checked: **1,930 tables, 86 left**. Gate step 7d new (home_change --report stops). C_QUESTSTRONG_1 (D1): 0061a8a0 strong + 5 callers. 00b7c510: proof or strong (asked A to give it). LATER: 0041c150/0041c700 same name twice; bodies also 00a00b90 00b2ed60 00b2eec0 (~CGraphicFrame, UnInitialise, ReleaseData, _Destroy<CGraphicFrame>).
- 20:38 **RULE CORRECTED (my mistake):** `#pragma inline_depth` / `/d2inlT<N>` / `/d2inlS<N>` are NOT banned. Owner decision 2026-11-08 (EXTRA_RULES.md line 136 ff.) overrides 2026-11-02: allowed for residues that are INLINE decisions only, order: plain C++ first, then flag /d2inlT|S<N> (smallest N), then scoped pragma / noinline / forceinline; conditions: own function equal, test passes, no asm/volatile, no second class view, marker line `// Inline-budget: <device> -- <sites; evidence>`. Every earlier note here saying "no inline_depth, owner's note 2026-11-02" is wrong. To look at again: 00f051d0, 004f9df8, the ten movie rows, others the builders name.
- 20:38 **OWNER YES (user, in chat):** "Yes it may use our code": bytes column of the 14 new functions (0082cfd0 00778de0 + 12 of C_MISSROWS_1) from OUR compiled object, call/data addresses filled in from our own tables; nothing copied from Fable.exe into any file.
- 20:38 C_TREEBASE_1 (CB1, 22 rows) claimed 03e4fe142b, after C_OPENTAB_5.
- 20:39: B2: bytes column of 0082cfd0/00778de0 stays empty until the owner says yes IN B2's CHAT (its permission check stopped the step; do not work round it, do not fill it here). D1: list of rows dropped for the inline rule, then 00f051d0, 00ef3f00, one movie row 00df4be0. C_ACTPTR_1 building since 20:18.
- 20:42: **C_PGUI_1 ACCEPTED fd148305f1** (rd_ saved), full gate at CB2. C_NULLCHAR_1 10 rows (+00a64360), all header texts ACCEPTED. 004f9df8: no inline control gives both; may come in a later kit with DIFFCOPY proof line, row stays not whole. C_OPENTAB_3 build 3 through, checks running. C_TREEBASE_1 tests done.
- 20:42: A gave 00b7c510 00b70230 to C (for D1).
- 20:47: C_QUESTSTRONG_1: one unit in 0061a8a0 + 5 thin rows, header block out: YES. 00b7c510: MAY line asked of A (place signs). B2/INLINE_ONLY.tsv = 20 rows for inline controls (00f051d0 00ef3f00 00df4be0 first; movie rows after 00df4be0; 00da4e30 IN on 00efeb60's terms).
- 20:50: **C_PGUI_1 gate PASS, STORED cfcfc99161** (73 files), log entry; queue awaited. LATER: EPlayerGuiMode copies in 004374b0 004374d0 00437770 00438400 00438440; one unit with 0043b570+00439070. C_NULLCHAR_1 tests done, chain then build.
- 20:57: C_PGUI_1 QUEUED 43971074ba. NEW TOOL (A) `coordinator/srclines.py "$S/pdb/debug tlc/FableWin.pdb" ".../FableWin.exe" ghidra_out/fablewin_obj_functions.tsv 'obj:first-last'|'Class::Func'`: source file + lines. Header line = inline (pick-any, enough for MAY); .cpp in line order = strong. Place in Fable.exe is NO sign. 00b7c510 MAY settled (hpp 769). C_CPPFORM_1 (later): 004afd80 00aa7590 00aa75c0 00aa76d0 00abc890 00abc7b0 009fc5c0 0083fbc0, claimed.
- 20:57: C_NULLCHAR_1: answers given (GetString/ReadFromParserAsString stay inline + open work 'lib_console2.cpp as one unit'; /Gr for 00bcd660 yes; destroy helper as in 004047d0 yes; 007020d0 00404720 stay strong) -> chain, build, sha.
- 20:58: MISSING ROWS: at least 7 more (009ea4b0 00a64190 009ea4d0 009ea4e0 009ea560 009ea580 009ea590 008d6440). CB2 makes GAPS.tsv (read-only); asked A if a list exists. Owner's yes on bytes covers 14 only: ask again with the number. own quick scan research/gapscan.py.
- 21:00: **C_OPENTAB_3 ACCEPTED fd2c77f18d** (rd_ saved), gate at CB1 in wt_cb4_t.
- 21:05: **C_PGUI_1 LANDED ab6092bb8c**, checked. Count 1,930 / 86 (kit had no table row). A has list for_c/UNCATALOGUED_STARTS.tsv: 33,174 small functions without a row (634 KB), unused in the game; NO rows from it beyond C_MISSROWS_1's 12; owner decides after the names.
- 21:03: census full after C_PGUI_1.
- 21:04: deleted CB2 w_/run_C_PGUI_1 (landed ab6092bb8c, files identical). Backup pushed; next ~21:40.
- 21:05: C_OPENTAB_3 gate running (wt_cb4_t); C_OPENTAB_5 BUILD started (57 rows, base 86e215d765). C_TREEBASE_1 now 16 rows (six are in C_OPENTAB_5 / C_CARDVEC_1). 0069e910 = own copy of CView3DBase ctor, in A's uncatalogued list, no row.
- 21:06: **C_SCRIPTREST_2 ACCEPTED c3d851f448** (rd_ saved), gate at B2. C_NULLCHAR_1 = 9 rows (00404720 out -> C_PARSERCTOR_1 with 00ae8d50, asked A for MAY + row). 00f051d0: flags 202 values x2 forms none; form 3 next.
- 21:12: A: 00404720 on MAY list, 00ae8d50 given -> C_PARSERCTOR_1 (needs HOME_CHANGE.tsv line). **ED1..ED4 have ended: C may take any row on their lists; name it in the claim with "taken from ED4 / given by A 2026-12-27 21:07", no question needed.** Watcher b0589ff3f log_seen617.
- 21:11: C_NULLCHAR_1 = 8 rows (build next); C_PARSERCTOR_1 = 00404720 00ae8d50 005dcf70 00471a09; MAY 00471a09 asked of A.
- 21:13: **C_SCRIPTREST_2 STORED 883314992e** (50 files), log entry; expect 84 left after landing. C_ACTPTR_1 sha follows.
- 21:22: C_SCRIPTREST_2 QUEUED by A (9c0a1c7adf). MAY 00471a09 ok -> C_PARSERCTOR_1 may build. **C_FILLINSERT_1 (CB2, new)**: _M_fill_insert is PUBLIC (FINDINGS_LOG 729); 7 IAE homes 0067ef00 0075bb00 007afe20 007b9b40 009d3a20 00a97f70 00f281e0 + fable_containers.h protected: line + 00bcd660; refused CB2's wish to make 00bcdca0 protected. C_NULLCHAR_1 = 7 rows. Watcher boqbjb9q5 log_seen619.
- 21:18: 00bcdee0 joins C_FILLINSERT_1 (claimed). C_NULLCHAR_1 7 rows: 007020d0 00887830 009eb2c0 009eb590 00a63db0 00a64230 00a64360.
- 21:21: C_NULLCHAR_1: 4 lines for TWONAME_OK.txt YES (009eb220 009eb260 00442770 0129aaf4), build starts. **C_CONSOLE_1 (CB2, later)**: nine CConsole_Retail homes -> CConsole (009ea5a0 009ea660 009ea980 009ea9e0 009eab80 009ec710 009eb220 009eb260 009eac80), after C_FILLINSERT_1.
- 21:35: **C_OPENTAB_3 STORED 2f2c303f7d** (182 files), log entry. **C_SCRIPTREST_2 LANDED ca8a895e8e**, checked, census full. Count: tcount says rows left 83, but 00efeb60 has a wrong used copy -> report **84 left by hand (tcount minus nothing, plus 1)**, 1,930 tables. C_OPENTAB_5 = 58 rows, build 3 running on ec30de953b.
- 21:25: watcher bzj0rp0zh log_seen620 (next 621). C_NULLCHAR_1 build queued.
- 21:30: C_QUESTSTRONG_1 (B2/D1, 6 rows): header text ACCEPTED (block 501-528 of CTCInventoryQuests.h goes out); 15 pairs asked of A (for_a/PAIRS_QUESTSTRONG_1.tsv); models as tests are enough. Rest: 00d32630 (no control can pick the movie alone). 00ef3f00 202/202 none, 00df4be0 none, 00f051d0 2x202 none -> form 3 next.
- 21:40: **C_ACTPTR_1 ACCEPTED f533980c65** (83 rows), **C_APPEAR_1 ACCEPTED 71c67957d7** (26): rd_ saved, gates at B2 (ACTPTR first). C_ACTPTR_1's 39 new unused ~CActionBase copies: store with FORCE_NEWDIFF_READ=1. After landing A takes two 0099a300 lines out of fold_list.tsv (say it in the log). C_OPENTAB_3 QUEUED d3e4f974fd. Watcher bpsgze9l6 log_seen621.
- 21:30: C_NULLCHAR_1 builds since 21:28. C_PARSERCTOR_1 ready behind. C_FILLINSERT_1 = 18 rows, header text ACCEPTED (one line public).
- 21:31: C_NULLCHAR_1 rebuild with EXPECTED_ADD line 009eb220 (yes).
- 21:50: B2/D2: drafts 0082cfd0 (+0082d920) 00778de0 007e8870 equal; more rowless functions 00778e40 007e8980 007e89e0: NOT as rows now (Open work, drafts kept in WIP). D2's next work = resting kits C_IPRIM_3, C_BILLBOARD_1, C_CLOTHSIM_1, C_PRIMHOMES_1 (drafts at state/HANDOVER_TABLES/TO_B2) -> no longer CB2's. List of the rows left: python3 $S/tmp1/left.py.
- 21:55: gates of C_ACTPTR_1, C_APPEAR_1 run at B2. **C_SCRIPTREST_3 (B2/D1) YES: 00f051d0 (form 3, own function equal at last), 00da4e30 (flag first)**; both keep one wrong used ??_GCIsThingAlive, not whole. 00ef3f00 stays as at HEAD. Open work: 00751790 = probably CTCLook::InitialiseConsoleVariables (no row), 013bad59 its static `initialised`.
- 21:33: pairs for C_QUESTSTRONG_1 IN (told B2). C_OPENTAB_5 BUILD OK, sha next. Watcher bb403tq6b log_seen622.
- 22:00: **The four "resting" kits had LANDED on 26 Dec under other names** (C_PRIMTAB_2/_3; RESTING.md was stale): nothing to do. D2: C_LOCALDETAIL_1 (4-6 rows 00bf9bc0 00bf9cc0 00bfaba0 00b98da0 00b991d0 00b9ab30) YES; C_CAMPOINT_1 headers ACCEPTED. **NEW big work: names. TO_B2/{HOME_WRONG 581, CALLER_WRONG 358, BOTH_PDB 8, NEITHER 1751}.tsv** (made by tmp1/diffnames.py + namesplit.py); D2 starts with HOME_WRONG, kits C_HOMENAME_n of ~40.
- 21:36: C_LOCALDETAIL_1 = six rows, claimed with 3 headers. C_NULLCHAR_1 PRE6 OK, sha next.
- 21:37: C_FILLINSERT_1: 41 same/16 letter (0067f220 sixth caller), /Gr for 00bcdee0 YES. CB2's old header comparison had wrong -I order: to be re-run for C_NULLCHAR_1/C_PARSERCTOR_1.
- 21:39: **C_NULLCHAR_1 ACCEPTED 4a1a5a771d** (rd_ saved), CB2 runs the full gate; then store + log entry. CB2's readers comparison was right (only hdrcmp.py had the -I error).
- 21:42: CB1's t/altname.py = finds test stand-ins (/alternatename) that a VC7.1 library defines itself (do nothing). Open kits of CB1 clean/mended (C_TREEBASE_1 had 4). CB2 to run it over landed C tests (read only). C_OPENTAB_5 build 5 on b6133be335; 006b42f0 uses a differing copy as at HEAD -> not whole, README on top.
- 21:50: **C_NULLCHAR_1 GATED, stored 2293b2fba2 (56 files), log entry to A: queue.** A 21:38: DOUBLE_NAMES is C's; FIRST SHARED_NAMES.tsv (A/for_c; 66 names on 170 rows): 19 names/67 rows with different code = **C_SHARED_1, claimed, D2** (after C_LOCALDETAIL_1), then 47 equal ones, then HOME_WRONG 581, 358, 8, 1751. Watcher bc323je64 log_seen623. Backup 0ed86a9a48 21:44, next ~22:15.
- 21:43: altname.py over 1508 landed C tests: 40 dead stand-ins in 21 tests, 17 with a missing watch (_malloc _strncmp __ftol2 __purecall; 11 of C_PGUI_1, 6 of C_ENGCLASS_1/C_DEFTAB_6). Repair = tests-only kit **C_TESTS_2** (CB2, after C_CONSOLE_1). Table lanes/CB2/state/altname_c.tsv.
- 21:44: B2: C_ACTPTR_1/C_APPEAR_1 tests clean (altname); C_QUESTSTRONG_1 rebuild (proof line form, 0045bb8f via PK_DEBT); 00d71b30 own function equal, wrong copies 1 for 4 (D1 tries 2 more forms). D2 full: fresh builder takes C_SHARED_1.
- 21:55: **C_OPENTAB_3 LANDED ce91418401**, lcheck 88 equal 0 differ, tcount 1944 (-2 = **1,942**), rows 2591 -> **71 left**, claims done, census full. C_NULLCHAR_1 QUEUED 63d1e05008. ALTNAME list sent to A (for_a/ALTNAME_C.tsv). Watcher bazl9uu9r log_seen624.
- 21:49: deleted build folders of C_OPENTAB_3 and C_SUBCOMP_1 (landed, stage equal) and 38 old pairs_*.pkl caches. After C_NULLCHAR_1 lands: CB2/w_ and run_C_NULLCHAR_1. The tests-only kit is called **C_TESTS_3** (C_TESTS_2 is taken).
- 21:49: C_LOCALDETAIL_1 header texts ACCEPTED (CAddMeshDesc ctor plain inline + /d2inlS smallest N on 00bf9bc0; templates into new engine/GFRelocateData.h, 00bfb750 joins); claims in. C_CAMPOINT_1 with 0082d920 waits at B2's lock.
- 21:51: **C_NULLCHAR_1 LANDED ff844d5b81**, lcheck clean, claims done, census full, build folders deleted. C_PARSERCTOR_1 now 5 rows (+00450bba ~CAnimationEntry, claimed; MAY line asked of A) -> then sha with header texts. C_OPENTAB_5 build 5 good, unchanged by new head. Watcher bnsydz9ql log_seen625.
- 21:52: C_SCRIPTREST_3 = 3 rows (+00d71b30). C_ACTPTR_1 gate at 6b.
- 22:00: C_OPENTAB_5 sha 52f0fadf2a READ (all headers, 13 bodies, README): everything fine EXCEPT 006b3350 writes its own `class CAFile` though engine/CAFile.h exists (README says no local class). Asked CB1 to swap + rebuild; then only read the diff against rd_C_OPENTAB_5. 00450BBA MAY line IN (A 21:53). C_TESTS_3 gets A's nine rows too (A/for_c/ALTNAME_A.tsv) = 26 tests. Watcher bz5ue9qm1 log_seen626.
- 21:56: **C_CAMPOINT_1 (B2/D2, 2) ACCEPTED 31c204a3c7** (rd_ saved), gate behind C_APPEAR_1.
- 22:05: **C_ACTPTR_1 GATED, stored 82e90c6bc8 (170), log entry to A: queue.** After landing: lcheck, tcount, claims, census; A takes 2 fold_list lines out. C_PARSERCTOR_1 back to 4 rows (00450bba -> **C_ANIMENTRY_1**, ~29 rows, CB2 after C_TESTS_3); one line in r/C_PARSERCTOR_1/CALLTGT_OK.txt YES. C_CONSOLE_1 = 10 rows (+009eaf80, is C's).
- 22:03: C_ACTPTR_1 QUEUED 444eeb4799. C_OPENTAB_5 build 6 (CAFile.h, object identical) on cbc4887e11. Watcher byosxoeml log_seen627.
- 22:06: **C_QUESTSTRONG_1 (B2/D1, 6) ACCEPTED 24cfcb4ad2** (rd_ saved), gate behind C_CAMPOINT_1. Lead: ONE region inline_depth(0) round ~CIsThingAlive's definition (00da4e30, 00d71b30); D1 screens open script rows later (count only).
- 22:07: backup pushed; next ~22:40. C_CONSOLE_1 = ten rows 009ea5a0 009ea660 009ea980 009ea9e0 009eab80 009eac80 009eaf80 009eb220 009eb260 009eea10 (009ec710 out).
- 22:08: **C_APPEAR_1 GATED, stored 05dd940186 (99), log entry to A: queue.** After landing tell B2 (C_ACTTAB_3 waits).
- 22:11: **C_CAMPOINT_1 GATED, stored ee62f991c4 (42), log entry: queue.** C_LOCALDETAIL_1 (B2, 7+1) READ sha 79c1357639, fine; asked: flag scan + Inline-budget line for 00bfaba0, then sha differs only there -> accept after a diff against rd_C_LOCALDETAIL_1. B2: D3 replaces D2 (C_SHARED_1).
- 22:12: C_PARSERCTOR_1 = only 2 rows 00404720 00ae8d50 (option A). **C_ANIMENTRY_1** = 005dcf70 00471a09 00450bba + 28 dtor copies + 9 operator= copies (005e0e20 005e0e70 005e1020 005e1820 005e18b0 005e1cb0 005e21f0 005e2fb0 005e32f0) + CAnimationEntry.h/CAnimationSet.h, after C_TESTS_3.
- 22:14: **C_QUESTSTRONG_1 GATED, stored 5abb67943c (53), log entry: queue.**
- 22:17: **C_ACTPTR_1 LANDED 37e2dd2436**, claims done (83+10). tcount 1957-2=**1955**, rows 2603 -> **59 left**. C_APPEAR_1, C_CAMPOINT_1 QUEUED by A. C_FILLINSERT_1 = 20 rows (+00a91640 00b21e90), C_ANIMENTRY_1 = 35 rows, both claimed. Census refill + lcheck C_ACTPTR_1 running; then list its B2 folders? (B2's own). Watcher bd4jetnhw = log_seen628, next 629. Idea: 004dabbc before 007ebdd0 pair + DIFFCOPY_REF for 004dac1a in C_ACTTAB_3 (A 22:1x).
- 22:18: lcheck C_ACTPTR_1 1479 equal/0 differ; census full. **C_OPENTAB_5 ACCEPTED 9ce197fff8**, gate starts in wt_cb4_t (CB1). C_TREEBASE_1 build next.
- 22:19: B2 names table for C_SHARED_1 read (B2/WIP/SHARED_1_NAMES.tsv), names agreed, split C_SHARED_1 (40) + C_SHARED_1B (27); 23 companions + 5 headers claimed; header texts to me before the build. C_LOCALDETAIL_1: 00bfaba0 gets /d2inlS100.
- 22:20: merged 5a7e99f7aa (A: C_ACTPTR_1 landed, fold lines out). Watcher bhnjoa1d2 = log_seen629, next 630. A counts 58 left (without 00efeb60).
- 22:22: **C_SCRIPTREST_3 (B2/D1, 3) ACCEPTED 6e96f1d2c5** (rd_), gate. C_ACTTAB_3: D1's form stays (0 wrong copies, no pair, no DIFFCOPY line for 004dac1a); say so to A when stored.
- 22:25: **C_APPEAR_1 LANDED 94035fa070**, claims done, tcount 1973-2=**1971**, rows 2615 -> **47 left**; census refilled. C_QUESTSTRONG_1 QUEUED 61aba73a7b. Watcher bz6298pb0 = log_seen630, next 631. B2 told (C_ACTTAB_3 may build).
- 22:26: B2/D1 screening (B2/SCREEN_FILTER.tsv): **C_SUMMONER_1** 00d7dd80 00d83dc0 00d88540 whole in plain C++ (not on the left list, 1 wrong copy each at HEAD), header CQ_HeroSoulsNostroScript.h text to me first, claimed. Next: look at 14 CPredicate_And rows + 4 + eight; the six with the region last; 20 'no known form'. C_SCRIPTREST_3 gate runs at B2.
- 22:26: C_ANIMENTRY_1 header diff ACCEPTED (copy rd_C_ANIMENTRY_1/HEADER_DIFF.txt; plus #error, comment). CB2 told: census full at 3364ed7b55, order PARSERCTOR, FILLINSERT, CONSOLE, TESTS_3 (26 pass, 46 controls), ANIMENTRY.
- 22:28: **C_SCRIPTREST_3 GATED, stored b7d0972785 (49), log entry: queue.** **C_LOCALDETAIL_1 ACCEPTED de412c5b76** (rd_), gate runs. C_SUMMONER_1 header text yes. **C_SHARED_1C** = 14 CVectorMap rows + 6 std::sort + 4 Sort = 24, claimed; C_SHARED_1 = 26.
- 22:30: **C_CAMPOINT_1 LANDED ed8e8b0c52, C_QUESTSTRONG_1 LANDED ddffaca4fe**, claims done, census full, count same (1971, 47). Watcher bfsfdmbk4 = log_seen631, next 632. Queue at A: C_SCRIPTREST_3.
- 22:33: **C_OPENTAB_5 GATED, stored 2a5f6331bc (102), log entry: queue.** MAY line for 00456ce1 asked (C_OPINIONMASK_1: 00456ce1 + units 00453447 00451135 00451957 00456cff; after A's line). C_PARSERCTOR_1 TWONAME line for 0129aaf4 yes, builds. C_TREEBASE_1 rebuilds (t/units.py new stop).
- 22:34: C_SCRIPTREST_3 QUEUED 8c6d38bde3. Watcher b04rjyh3c = log_seen632, next 633. Backup now, next ~23:05.
- 22:36: **C_LOCALDETAIL_1 GATED, stored 21303a3d6d (57), log entry: queue.** Backup pushed 154a9ce6f9.
- 22:40: **C_SCRIPTREST_3 LANDED 0a49340af6** (claims done, census full). **C_OPENTAB_5 QUEUED 68c673f628**; 00456ce1 is on the MAY list, C_OPINIONMASK_1 also gets ReactionEnabledDefault +0x39 (A). Count rule: tool rows left + 4 by hand (00efeb60 00d71b30 00da4e30 00f051d0: used copy wrong) = **47**, tables 1971. Watcher bkkhld31s = log_seen633, next 634.
- 22:40: **C_LOCALDETAIL_1 QUEUED 9f25163b84**, merged e62696ab4d. Watcher blv6v3lhi = log_seen634, next 635.
- 22:41: C_SHARED_1 (B2/D3, 37 rows) seven header diffs ACCEPTED; MAY lines asked of A (00403510 0073cf70 0078df30 007936c0); 009aad20 = _Rb_tree<CWideString>::clear (no set.clear() anywhere: 009aa880's only callers are destructors); 009d31b0 + 0076d7b0 without specialisation, DIFFCOPY lines + order pairs.
- 22:46: **C_OPENTAB_5 LANDED 02332f80e1**, claims done, census full, lcheck: one known used copy (006b42f0). tcount 1980-2=**1978**, 35 + 4 by hand = **39 left**. MAY lines for C_SHARED_1 are in (22:42). Watcher bh4a8l64x = log_seen635, next 636. C_PARSERCTOR_1 sha 4b670b991e reading.
- 22:46: **C_PARSERCTOR_1 (2) ACCEPTED 4b670b991e**, gate by CB2. C_ANIMENTRY_1 all 35 cured in draft. Asked CB1 for the delete list of C_OPENTAB_5.
- 22:47: B2: MAY list goes by address, holds for C_SHARED_1; no order pairs needed; C_SUMMONER_1 pre-check through, C_ACTTAB_3 builds again (two tracker moves), then C_SHARED_1.
- 22:48: **C_TREEBASE_1 (16) ACCEPTED cd96281cab** (SHIP_UNUSED_OK=1 yes), gate by CB1. C_OPENTAB_5 build folders deleted after check (64/64 same, ancestor). units.py in TO_B2 pushed. Later: 00450828 = _Rb_tree<EOpinionDeedType>::_M_erase (row name CTree::BuildTreeArray).
- 22:50: C_LOCALDETAIL_1 LANDED 4d350a96f6, lcheck 0 differ, claims done, census full. outside_ok.py reads exact lines from research/outside_ok_lines.txt (4 of C_TREEBASE_1), 7 wrong cases stop. Watcher bo4jy98xc (next number 638).
- 22:53: **C_PARSERCTOR_1 STORED 631bc0e163 (42), logged to A.** C_SUMMONER_1 (3) ACCEPTED fd70a64e50, gate by B2. B2's screening: none of the 26 And/region rows becomes whole, no kit. D1 next: C_HOMENAME_1 (after C_ACTTAB_3), recount HOME_WRONG first, ~40 rows, list to me before building.
- 22:57: **C_ACTTAB_3 (5) ACCEPTED cc5f4c306e** (store needs FORCE_NEWDIFF_READ=1), gate by B2 behind C_SUMMONER_1. MAY asked: 008abba0 (C_GSITAB_1), 0045dd05 (C_OPINIONMASK_1). C_OPINIONMASK_1 = 10 rows (0045de51 00456ce1 00456cff 00451135 00451957 00453447 0045dd00 0045dd05 00456cfb 00450828), header text ACCEPTED, claimed, build only after C_TREEBASE_1 landed. C_GSITAB_1: 008abba0 thin row of 008a03f0, build now with C_TALKBASE_1.
- 22:59: C_PARSERCTOR_1 QUEUED by A (1c8675e591). C3DAnimation2.h text for C_MISSROWS_1 ACCEPTED. C_CONSOLE_1: 009eb220's std::less copy = pk-debt, ok. Backup pushed; next due 23:30. Watcher b8d3rkx1q (next 639).
- 23:01: **C_TREEBASE_1 STORED dc1329b2f9 (73), logged to A** (A needs SHIP_DIFFCOPY_OK=1). The gate must copy run_*/OUTSIDE_COPIES.txt into the kit's logs (told CB1).
- 23:01: C_CONSOLE_1 now 11 rows (+009ea4f0 Reset, claimed a083fa5560). std::less<CCharString>::operator() HAS a row (0042aab3): new differing copy in 009eb220 needs cure or DIFFCOPY line, NOT pk-debt; CB2 checks the four PKD symbols of C_FILLINSERT_1 for rows.
- 23:03: **B2's C_SUMMONER_1 gated but NAME TAKEN** (older landed kit, 19 rows): B2 renames to **C_HEROSOULS_1** (free) and runs the gate once more; read copy is rd_C_HEROSOULS_1 (stage sha stays fd70a64e50). My draft copy tmp1/C_SUMMONER_1_b2. codex_review/kits/C_SUMMONER_1 restored from git. C_ACTTAB_3 gate runs. **C_SHARED_1** ready to build. C_SHARED_1B: +00c2d9b0 +0052d900 0052d940 0055bd50 (0052dec0); **new C_MASTEROBJ_1** (12: 00c4c2f0 00c4c330 00c4c370 00c4c440 00c4c6c0 00c4c7a0 00c4c8b0 00c4cab0 00c4cc90 00c4cd80 00c4ceb0 00c3bf30; libpk/PKRACMasterObject.h with IUserCallback).
- 23:04: **C_PARSERCTOR_1 LANDED 2b51a9109d**, lcheck 0 differ, claims done, census full. Both MAY lines in. Told CB1/CB2. Watcher boyy7ja6z (next 640).
- 23:06: **C_ACTTAB_3 STORED bcdd0d7795 (54), logged.** C_HOMENAME_1 (D1): 43 rows claimed (41 + 00693b30 00693dc0), ten MAY lines asked (operator= of defs, all COMPGEN). C_HEROSOULS_1's gate runs. C_SHARED_1 builds. RELEASE of ED1's rows not needed (claims are C's).
- 23:07: C_SHARED_1B header diffs (CQuestManager.h CObjective, fable_algorithm.h EXPANDED) ACCEPTED, claimed; 38 drafts equal.
- 23:07: C_HOMENAME_1 = 37 rows; six OUT for the next HOMENAME kit, claims stay (0045389e 004e001a 004e1367 padding members in headers; 009fc410 00a23b00 00b2ad90 with 009fc250 CResourceList::ProcessLoadingQueue).
- 23:08: C_PARSERCTOR_1 build folders deleted. C_ANIMENTRY_1 builds. C_FILLINSERT_1: 4 copies = CArray<C3DVector> copy ctor/operator= (no row; pk-debt ok), header comparison 36,202 rows: 71 text changes, 17 letter only, 7 outside (six + 0080fd90, claimed). C_CONSOLE_1: std::less copy gone, 0 clashes.
- 23:08: **C_TREEBASE_1 QUEUED by A 02d8fdd23b.** A's switch for unused outside copies is SHIP_UNUSED_OK=1 (SHIP_DIFFCOPY_OK=1 is for USED copies): write that in log entries. Watcher b455lvaae (next 641).
- 23:09: **C_HEROSOULS_1 STORED 6f8444e163 (49), logged.** C_SHARED_1 +00475dfa = 38 rows. C_ANIMENTRY_1: two prekit.ok lines (NO PAIR 00450bba<-004513b9, 005e1020<-005e1a40) YES, bytes read here (jumps stand in rowless 00451505, 005e1ab0).
- 23:12: C_FILLINSERT_1 newspell.ok one line (00b97e90 via 00b98170) YES. C_CONSOLE_1 +009eed20 = 12 rows. New later kit **C_SCENEGRID_1** (CB2): 00b97e90 00b97cb0 00b96760 00b96150 00b95f60 00b96280, element CEngineSceneGrid instead of CUnprovenPointee_00b97cb0.
- 23:13: **C_TREEBASE_1 LANDED 63dd024a13**, claims done; C_ACTTAB_3 QUEUED by A 0f5353004b; ten MAY lines of C_HOMENAME_1 in. C_OPINIONMASK_1 may be built. Watcher bakru4nvm (next 642).
- 23:14: C_TREEBASE_1 folders deleted. C_GSITAB_1 build stopped (copy of CThing::GetTC<CTCBase> vs home 005943a2), being cured; C_OPINIONMASK_1 (10) builds first.
- 23:14: C_CONSOLE_1 +009eb430 RunCommandLine = 13 rows.
- 23:18: **C_ACTTAB_3 LANDED 91fe241669** claims done; tool 1982 = 1,980 tables, left 33+4 = **37**. C_HEROSOULS_1 QUEUED 28c2ee38bc. C_MASTEROBJ_1 headers ok with changes: try base IUserCallback for PKRASlaveCallback (+00c62e60 00c62f50 00c32060 00c1db60, bool), reader name after PKCASyncFileReader.h. Watcher b6bvktjzh (next 643).
- 23:21: CThing.h switch GETTCOFLEAFTYPE_HASTC for C_GSITAB_1 ACCEPTED. **C_OPINIONMASK_1 = 8 rows** (0045dd00 0045dd05 out: alignment 16->1 refused by size_stretch.py; drafts kept). homes.py (draft copy check by Leaf lines) in TO_B2/homes, told A: 23,058 rows with Leaf but no self_symbols line.
- 23:22: **C_HEROSOULS_1 LANDED 2a1830cc78**, claims done. Backup pushed 23:22, next 23:52. Watcher bue11fwa9 (next 644).
- 23:23: C_SHARED_1 built, sha follows (13 tracker moves to explain). C_SHARED_1B: MAY asked 00c309e0 + 00c2d9b0; name CSegment yes; 00c2d9c0 not needed.
- 23:25: **C_MASTEROBJ_1 = 15 rows**, all header texts ACCEPTED (PKRACMasterObject, IUserCallback, CAsyncFileReader, CUserMailboxCallback, PKRASlaveCallback); 00c62f50 rowless. After C_SHARED_1's sha.
- 23:26: C_HOMENAME_1 = 33 rows (out: 0081e810 00aed050 009be2d0+009bfb30 007fc820+007fc8e0 -> next HOMENAME kit; in: 008f8440); 00693b30/00693dc0 with DIFFCOPY lines only (homes stand first).
- 23:27: A asked (log 23:26) to run uc_count with Leaf homes over all landed kits: bg b98sesgm2 = research/leafrun.sh (11,939 rows, parts in research/gs/leafrun, restartable); lcheck.sh now has LEAFHOMES=leafhomes_new.tsv. A name at several addresses keeps only the lowest: check a hit by hand. Watcher b9ucjo825 (next 645).
- 23:30: C_OPINIONMASK_1 bde01dde0a (8 rows) READ + accepted, gate in wt_cb4_t. C_ANIMENTRY_1 sha 23d46d54b1 (35) being read.
- 23:31: C_ANIMENTRY_1 23d46d54b1 READ + accepted, gate by CB2. MAY 00c309e0 in (A 23:50); 00c2d9b0 needs none, do not cite 00c309e0's reason for it; 00c30a90 gets its deleting-destructor name. Watcher bjx6lqsii (next 646).
- 23:35: B2 reports: OWNER ANSWERED in B2's chat, bytes column of 0082cfd0 00778de0 from our compiled code allowed, conditions: bytes match, behaviour matches, naming correct. Kit **C_NEWROWS_1** (2 rows + CTCDNavigationSeed.h switch) accepted, claimed. leafrun part_01: 17 used differ.
- 23:38: **C_OPINIONMASK_1 STORED d8777197be** (55), logged; waits for A. New kit C_LEAFTYPE_1 (CB1, 8, claimed, after C_TALKBASE_1).
- 23:39: **C_CPPFORM_1 = 10 rows** (004afd80 004afdd0 004b01b0 00aa7590 00aa75c0 00aa76d0 00aa8360 00aa83b0 00aa8490 00aa8830), after C_SHARED_1B (both edit CQuestManager.h); .cpp lines seen for all four (quest_manager.cpp 2867, lib_chunked_file.cpp 161/170/655). (The test finding about FABLE_MESH_CHECK_ADDRESS was WRONG, CB2 took it back 23:42: that test runs the real row.) C_NEWROWS_1 uses the C_CAFILE_1 form.
- 23:41: C_SHARED_1 built+read by B2, sha held: 00a98600 00b840a0 009a7b70 0076d7b0 use noinline header switches unmarked, being tried in plain C++ first. Open: landed 00b84200 has the same eight switches without an Inline-budget mark.
- 23:44: **C_ANIMENTRY_1 STORED 3e588b6816** (86), logged; tell B2 when it lands (C_HOMENAME_1 waits for it).
- 23:45: CThing.h second text (new body at lines 649-664 below the ASSERT line 636, line 502 condition) for C_GSITAB_1 ACCEPTED; build after header check with 0 outside.
- 23:50: **C_OPINIONMASK_1 LANDED 8706ca95e2**, claims done. C_ANIMENTRY_1 QUEUED 9ca7f29e15 (A: 00471a09's comment 'neither class record has an operator=' is wrong, both have it marked compiler-made: correct at next touch). **C_NEWROWS_1 36a6fe582b READ+accepted**, B2 gates. fable_algorithm.h EXPANDED switch: inline on find and __find ACCEPTED. C_SHARED_1 old sha void, rebuild. Watcher bpuhbc0z7 (next 648).
- 23:52: **C_FILLINSERT_1 = 27 rows** (+00f28100 claimed, + the six of C_SCENEGRID_1, which ends as a kit); TWONAME_OK line for 00442770 (vector<uint>/vector<float>::resize folded, 0049ba70 00bcd660) allowed.
- 23:53: backup pushed 23:54, next 00:25. **C_TESTS_3 d58a772a16 (26, tests only) READ+accepted**, claimed, CB2 gates.
- 23:55: C_FILLINSERT_1 = **28 rows** (+00442770 as vector<float>::resize, claimed; my 'folded' was wrong: Fable.exe has NO ICF, GOTCHAS 302). C_CONSOLE_1 prekit.ok two lines allowed (call sites read). Census full 0 missing at the new head. ALWAYS refill the census after a landing.
- 23:56: **C_NEWROWS_1 STORED 8092d11df6** (41), logged. Tell B2 when landed.
- 23:59: **C_ANIMENTRY_1 LANDED 43cd94fe35**, claims done, census full. Watcher bgeztwt39 (next 649).
- 28 Dec 00:00: C_MASTEROBJ_1 +00c1da30 (row 16), 00c1b030 as row 17 if equal without header change; both claimed.
- 28 Dec 00:00: deleted CB1's 5 build folders of C_OPINIONMASK_1 (386 MB, landed). C_GSITAB_1 building since 23:52, header check 0 outside. C_LEAFTYPE_1 = 7 rows; 0064dd9a out (its copy of 00518dc0), claim kept as open work.
- 28 Dec 00:03: C_NEWROWS_1 QUEUED fc2fea2ba2 (A compiled both itself: equal). Watcher by1bg33lq (next 650).
- 28 Dec 00:05: C_MASTEROBJ_1: SFileReply ctor yes; IUserCallback novtable yes; NO CAsyncFileReader.h, ReadRemote as member of CAudioFile (claimed); 00c1b030 released; 26 unwind rows: list awaited for the claim. OPEN IDEA: CAudioFile's original name is probably PKCFile (ReadRemote reports from .\PKCFile.cpp): own kit later, ~36 files.
- 28 Dec 00:10: **C_NEWROWS_1 LANDED cb6a03c93c**, claims done. **C_TESTS_3 STORED 35735d5082** (62), logged. Deleted CB2's w_/run_ of C_ANIMENTRY_1 (258 MB). Census full. Watcher b3f1qohr4 (next 651). Next backup 00:25.
- 28 Dec 00:10: C_MASTEROBJ_1 = 16 + 30 unwind rows, claimed; chain to CAudioFile retraced by B2. C_SHARED_1 built, sha follows.
- 28 Dec 00:11: C_MISSROWS_1 = 26 rows (12 new, 14 landed: +12 thin rows of 00a5c570, comment only), claimed.
- 28 Dec 00:13: CB2's list of rows dropped for the old inline rule: only 00deb000 (movie ten, body of 006e7ab0 visible) is worth a flag trial d2inlT/S; allowed as spare-time work, stop at one hour. 00f051d0 already landed (C_SCRIPTREST_3); movie-first evidence of B2: 00df4be0, 00ef3f00 none of 202.
- 28 Dec 00:14: C_TESTS_3 QUEUED 9abebb65ab. Merged 6531489575. Watcher bt6xrhkep (next 652).
- 28 Dec 00:20: **C_TESTS_3 LANDED 89a479f1b8** (merged 6e828ffdfb, census full; lcheck+claims to do). Watcher b1uvinre8 (next 653). READING C_SHARED_1 sha 20330121f0 (B2/in, bfad2d61ea): README + headers ok, sources next. Question of B2: eight helpers for C_SHARED_1C (006a3d30 00743ec0 00743430 0073d720 006bf480 0086da30 0086cff0 00af3700): take in those equal+free.
- 28 Dec 00:22: claims C_TESTS_3 done; 2 used copies differ in 00f2d6e0 ff. = as at HEAD, in README. C_SHARED_1 20330121f0 SENT BACK: 008df3a0 must use engine/CCreatureAction_ScorpionTailPlunge.h; 0076cc00 STLP_FIND, 0076d7b0 operator== switch if equal. Rest accepted; B2 may start the gate with the new sha if only these 3 files differ -> read diff against /tmp/claude-0/s/912842151751/scratchpad/tmp1/sh1 (old stage). C_SHARED_1C: eight helpers yes (006bf480 asked of A).
- 28 Dec 00:23: C_CONSOLE_1 f1e1c3c8e8 READ, accepted but one wrong comment (009eac80 Caller line) + header comment; new sha comes, gate may start; compare with /tmp/claude-0/s/912842151751/scratchpad/tmp1/con1/stage then write reviewed.txt + rd_.
- backup pushed 00:24; next ~00:54
- 28 Dec 00:25: **C_CONSOLE_1 ACCEPTED bf284056e1** (rd_ saved), full gate runs -> store. 006bf480 claimed for C_SHARED_1C (A released all free ED1 rows). Watcher bdrgpg5dq (next 654). Merged f2a9ff1655.
- 28 Dec 00:25: C_SHARED_1B = +7 rows (0058119b 005b27d6 005bbb34 005cc31b 005d8730 005aecc0 005cd074; 45), C_SHARED_1C = 33 rows (8 helpers + 00743b70), fable_containers.h switch FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_INLINE accepted, build after C_FILLINSERT_1 landed (same file); all claimed. OPEN WORK: 005cd074 stands on local classes. B2/tools/localmodel.py = new tool, give to CB1/CB2.
- 28 Dec 00:31: **C_GSITAB_1 ACCEPTED aa3552352d** (29, rd_ saved), full gate allowed -> store. OPEN WORK: its 29 tests are models (not linking the row).
- 28 Dec 00:36: C_HOMENAME_2 (B2, 19 rows, 13 headers): header texts ACCEPTED, claimed. C_HOMENAME_1 passed its pre-build checks, waits for B2's build lock.
- 28 Dec 00:37: **C_CONSOLE_1 STORED 2d74343c0c** (66), logged, waits for A.
- 28 Dec 00:39: new check research/testinc.py TREE KITFOLDER (tests outside a kit that include a changed source/test): run over all 265 stored kits: 8 outside tests, all 8 PASS at HEAD (kit_tests.py through tmp1/sroot kit OUTT, needs source wine/env.sh + FABLE_ROOT). In TO_B2/. C_MISSROWS_1: test of 00a25970 claimed, builds again. C_FILLINSERT_1: moves 34 local-model hits to shared headers first. 00deb000 flag trial: none (248 values), closed.
- 28 Dec 00:41: watcher restarted as log_seen654 (next 655).
- 28 Dec 00:43: **C_CONSOLE_1 QUEUED 0586a9767c. C_GSITAB_1 STORED e36f6dbc0a** (81), logged. C_CARDVEC_1: 7 proof lines (3 rows 0067cad0 0067cc50 0067cdd0 with DIFFCOPY lines instead of PK_DEBT): YES.
- 28 Dec 00:44: **C_SHARED_1 ACCEPTED 3bf90dfa81** (38, rd_ saved), gate runs at B2 on c91fe925d2 -> take.sh, store with SHIP_UNUSED_OK=1 (logs/OUTSIDE_COPIES.txt), log names the switch. C_SHARED_1B: 14 wrong used copies at HEAD -> 0, 005cd074 on shared headers, build follows.
- 28 Dec 00:47: **C_CONSOLE_1 LANDED a899e44569**, claims done, census full. Deleted CB2's build folders of C_TESTS_3 and C_CONSOLE_1 (507 MB). C_MISSROWS_1 = 30 rows (claims done). C_FILLINSERT_1 header texts READ+ACCEPTED: fable_containers.h (_M_fill_insert public), C3DVector.h (RESIZE_OUTOFLINE), CPSCSplineBase.h (1 line), new CEngineInternalPrimitiveWeaponTrail.h. Watcher bmuo6o7e8 (next 656).
- 28 Dec 00:51: watcher restarted as log_seen656 (next 657).
- 28 Dec 00:51: C_GSITAB_1 QUEUED 69295ce477 (A: 7,896 slots none wrong). state/MODEL_TESTS.tsv = list of rows with model tests (open work, asked by A).
- 28 Dec 00:52: backup pushed; next due ~01:25.
- 28 Dec 00:59: watcher restarted as log_seen657 (next 658).
- 28 Dec 01:00: **C_GSITAB_1 LANDED 7c013e59ea**, claims done, census full, head 5beab6b15c. **Tables 1984-2 = 1982, left 30+4 = 34.** CB1 told: TALKBASE, LEAFTYPE may build.
- 28 Dec 01:01: deleted CB1's 5 build folders of C_GSITAB_1 (393 MB; landed, 42 stage files compared). C_CARDVEC_1: 17 new tests link the object, 14 models left; builds next on 5beab6b15c. Then C_TALKLEAF_1 (TALKBASE 4 + LEAFTYPE 7).
- 28 Dec 01:06: **C_SHARED_1 STORED 5bc847eefa** (126), logged. README/DIFFCOPY_OK texts mended by me after the gate. C_CARDVEC_1 builds FIRST, C_FILLINSERT_1 (29 rows, 00b94540 claimed) after its landing.
- 28 Dec 01:06: claimed 009fbfb0 009fc020 for C_HOMENAME_2 (21 rows). C_HOMENAME_1 builds at B2 on 5beab6b15c. leafrun 27/30.
- 28 Dec 01:07: claimed 007fc7a0 007fc7d0 for C_HOMENAME_2 (23 rows). C_HOMENAME_1 builds on b7a983488c.
- 28 Dec 01:11: **leafrun DONE**: 659 used copies differ, 644 harmless by order (home first), 10 ROW FIRST in 6 rows (0041e6d3 006ac140 00804020 008ccd70 0090ca60 00ab1660) -> kit C_COPYHOME_1 (later), table state/LEAFHOME_COPIES.tsv, logged to A. Eval: research/leafeval.py.
- 28 Dec 01:12: watcher restarted as log_seen658 (next 659).
- 28 Dec 01:12: **C_SHARED_1 QUEUED b27e5fc195**. A asks: 009ac870 (slot 0 of 0129b018, made-up name) as thin row of 009a7b70 + six callers of 0070b8a0 -> C_SHARED_2A (B2). C_COPYHOME_1 (6 rows) claimed -> CB2 while it waits.
- 28 Dec 01:14: claimed 7 rows for C_SHARED_2A (0070b8f0 0070b990 0070b9b0 0070b9e0 0070ba00 0070ec30 0065a852).
- 28 Dec 01:15: CORRECTION: leafrun read only OUR shipped rows (11,939 of 58,966). Rest run started: leafrun2.sh gs/REST2.txt -> gs/leafrest (76 parts; first 343 rows = old hits, for .sel kind NODUP/ANY/NONE); restart: S=..; export FABLE_EXE=..; bash $S/research/leafrun2.sh $S/research/gs/REST2.txt $S/research/gs/leafrest.
- 28 Dec 01:16: B2: 005b43a2 stays in C_SHARED_1B with 3 strong copies (LNK2005 as at HEAD, right bodies now) = YES. New later kit C_GETSUBDEF_1: homes 005935c4 0057ff92 0042af3c + 14 rows to pick-any, after 2A. Rest run = bg b8mbfwa00.
- 28 Dec 01:17: claimed 16 rows for C_GETSUBDEF_1 (B2, after 2A; 005b43a2 joins).
- 28 Dec 01:21: watcher restarted as log_seen659 (next 660).
- 28 Dec 01:22: **C_SHARED_1 LANDED d2e70a26f9**, claims done, census full, lcheck 0 differ; head f555fff073. Tables 1982, left 34. A wants NODUP copies listed apart when the rest run ends; pairs for uncurable copies go to A.
- 28 Dec 01:26: C_COPYHOME_1 = 9 rows (006ae830 00ab3550 009415b0 claimed), all ten copies cured in trial. 00da6d50 00da7830 00ef87d0: local CIsThingAlive/CPredicate_And have the destructor in the wrong slot (Fable.exe 012c32f0: operator(), Clone, ??_G) -> CB2, next kit C_ALIVESLOT_1.
- 28 Dec 01:32: **C_HOMENAME_1 ACCEPTED df29c74f95** (33, rd_ saved; 4 unused copies with proof lines -> store with FORCE_NEWDIFF_READ=1). Gate runs at B2.
- 28 Dec 01:33: B2 YES: 005b2779 into C_SHARED_1B, 00428d39 0053e880 out (44 rows) -> new kit C_ACTIONDTOR_1 (16 rows, claimed) after 1B and MASTEROBJ_1.
- 28 Dec 01:39: **C_MISSROWS_1 ACCEPTED b2db3d3b9c** (30, 12 new; column = own object, equal to Fable.exe 12/12). Full gate at CB2 next, then store.
- 28 Dec 01:40: C_HOMENAME_1 gate stopped at 3d (orphan 009bae10, claimed, 34 rows) -> NEW SHA comes, read only the difference to rd_C_HOMENAME_1.
- 28 Dec 01:48: **C_MISSROWS_1 STORED 632240c010**, logged to A. Waits for landing.
- 28 Dec 01:49: 004fa0a9 claimed for C_CARDVEC_1 (34 rows, rebuild; draft lanes/CB1/v12/o8 read).
- 28 Dec 01:54: C_MISSROWS_1 QUEUED by A (aa99329551). A: 00761b90 should be STRONG (.cpp 887-890) -> into C_CPPFORM_1. Watcher now b6ndjs9sd (660), next 661.
- 28 Dec 01:59: claimed 5 rows for CPPFORM_1 (TO_STRONG 00761b90; no MAY needed), 006af290 0091cdc0 008d46d0 for C_ALIVESLOT_1 (006af290 = IsTargettedAtThing ctor; srclines .cpp 63). 006af2b0 strong (.cpp 74), MAY line of B is moot.
- 28 Dec 02:00: C_COPYHOME_1: six CALLTGT_OK lines read and allowed (word for word). Tool calltgt.py NOT to be changed (refused step). Naming debt: 008059f0 008065c0 00807b70 0080a850 (unnamed-namespace classes), 00414ef0 = ~CArray<CCharString> (stand-in CCombatWheel_ResetRings).
- 28 Dec 02:00: C_ALIVESLOT_1 = 9 rows: 00da6d50 00da7830 00ef87d0 006af290 0091cdc0 009226b0 0092c5a0 009683a0 00414ef0 (008d46d0 released).
- 28 Dec 02:03: **C_MISSROWS_1 LANDED 5a51d95fdc**, lcheck 0 differ, claims done, census full at ae4a8c84de. 58,978 rows. Watcher b1d27bya8 (661), next 662.
- 28 Dec 02:04: build folders of C_MISSROWS_1 deleted (28 stage files equal at 5a51d95fdc); kit folder kept (376K).
- 28 Dec 02:06: 00414ef0 -> C_COPYHOME_1 (10 rows), C_ALIVESLOT_1 8 rows.
- 28 Dec 02:20: C_COPYHOME_1 unused.ok line for 00414ef0 v 00ce7670 allowed (5 byte jmp, only .debug$F refers, home first in link order); emu_valid + DIFFCOPY line asked.
- 28 Dec 02:27: 00969760 00922600 -> C_ALIVESLOT_1 (10 rows).
- 28 Dec 02:29: **C_HOMENAME_1 ACCEPTED again a09787082b (34)**, gate runs at B2; store with FORCE_NEWDIFF_READ=1.
- 28 Dec 02:36: **C_HOMENAME_1 STORED c3dfa2ab0e**, logged.
- 28 Dec 02:37: C_CARDVEC_1: way A: 004dbaaf out (33 rows) -> C_TALKLEAF_1; built once more.
- 28 Dec 02:39: C_MASTEROBJ_1: way D (novtable switch only in 00c62e60; header text to me before the build); question to A on vtbetter rule in the log.
- 28 Dec 02:41: backup pushed. C_MASTEROBJ_1 header text (IUserCallback switch) accepted, may be built.
- 28 Dec 02:43: A: C_HOMENAME_1 QUEUED cc1c1eb397. A allows VT_ACCEPT lines for ??_7IUserCallback in 00c32060 + 012141c0 -> MASTEROBJ_1 back to plain novtable (told B2). Watcher br4237lyv (662), next 663.
- 28 Dec 02:46: MASTEROBJ_1: D after all (A's proof wrong: 8 one-slot purecall tables, tmp1/pure1.py); logged; C_SUBCOMP_1's VT_ACCEPT (27 Dec) maybe same fault -> CHECK.
- 28 Dec 02:47: C_SUBCOMP_1's VT_ACCEPT re-checked: holds (scan + no type name).
- 28 Dec 02:53: **C_HOMENAME_1 LANDED 7427904d05**; claims done; census refilled. Watcher b3vhwpxh8 (663), next 664.
- 28 Dec 02:57: C_ALIVESLOT_1 = 17 rows (+8 claimed; 00ef87d0 out). C_COPYHOME_1 = 11 rows (0090e590 too), building; step 6b stop only with accepted copy 00ce7670.
- 28 Dec 03:01: **C_HOMENAME_2 ACCEPTED 4410e80394** (23 rows, 13 headers); gate at B2.
- 28 Dec 03:04: C_HOMENAME_3 (B2, 13 rows) claimed; /EHsc dropped (no fs frame 9bd800-9c1400); MAY 004fa860 004fa7f0 asked.
- 28 Dec 03:04: C_SHARED_1B 43 rows (00c5edf0 out) -> C_SALOUTKS_1 (6 rows, B2). Order B2: HOMENAME_2 gate, MASTEROBJ_1 build, 1B, 2A...
- 28 Dec 03:07: C_HOMENAME_3 header texts accepted (CFileFormatBrush.h, CAEnvironmentInteraction.h); CDisplayManager.h text may follow; list of 8 rows with EH flag without frame asked from B2.
- 28 Dec 03:08: A: MAY 004fa860 004fa7f0 yes. Watcher brxf0nztq (664), next 665.
- 28 Dec 03:11: C_COPYHOME_1 2c47158a21 read, all fine but ONE comment line in 00ab3550 (~vector -> ~CArray<CCharString> 0x00414EF0); new sha to be accepted after a diff against rd_C_COPYHOME_1_old.
- 28 Dec 03:12: **C_HOMENAME_2 STORED 71e17999be** (98=98), log to A. C_COPYHOME_1 ACCEPTED ef9ae0ed65, gate at CB2. C_HOMENAME_3 14 rows (+007fc730), HEADERS_2 accepted; build after HOMENAME_2 landed (tell B2).
- 28 Dec 03:14: backup pushed (next ~03:45). C_ALIVESLOT_1 19 rows (+00933280 = CTCVillage::SetGuardWarningHero, 009331e0).
- 28 Dec 03:17: C_HOMENAME_2 QUEUED dd15b0bd54. Watcher bs34idbkw (665), next 666. Copies run restarted batc6kzqv (parts 74, 75), then python3 research/leafeval2.py 50 -> gs/LEAFREST.tsv, NODUP list to A.
- MAY 00933280 asked from A (C_ALIVESLOT_1).
- 28 Dec 03:25: **copies run DONE**: 4,254 differ in 2,517 rows; 148 NODUP same name (114 rows, tmp1/nd148.txt), 104 NODUP bound, 13 ANY row first; table state/LEAFHOME_COPIES.tsv; programs research/leafall.py. **C_COPYHOME_1 STORED e451c18612** (63=63), log to A.
- 28 Dec 03:26: **C_HOMENAME_2 LANDED 83dbbb7881**; claims done; lcheck+census running; MAY 00933280 yes; 148 NODUP: CB2 plans non-GetSubDef groups, B2 plans the 69 GetSubDef/GetDef (C_GETSUBDEF_1+). Next watcher 667.
- 28 Dec 03:27: C_HOMENAME_2 lcheck 7/40 equal, 0 differ. Watcher bugg70dar (667), next 668.
- 28 Dec 03:28: 00c4a3b0 joins C_MASTEROBJ_1 (17 rows + unwind).
- 28 Dec 03:32: B2 later kits: 00c1df70+00c1d950+00c1b030; 99 callers of 0042a34e 004292c0 0099b720 004aa840 (logs/OPEN_CALLERS.tsv of 1B); 57 spellings of hook 0143bb2c.
- 28 Dec 03:35: C_COPYHOME_1 QUEUED 516aef094e. A: 148 are ours; 161 of the 167 judged = home first; six copies left (00457b35 00457e3a 004584c7, A adds link order lines). 006af2b0 off MAY list. Watcher bsy0lf0xm (668), next 669.
- 28 Dec 03:36: **C_CARDVEC_1 ACCEPTED a1701d21fc** (33 rows, 3 headers); gate at CB1 (README: two '?' in thin table to fill). After store: 14 model tests to MODEL_TESTS.tsv when landed; then CB2 FILLINSERT_1.
- 28 Dec 03:42: **Plan for the 79 NODUP copies (CB2)**: T1 "declare only" works for 5 callers; else ONE FILE for caller and home (FableWin source lines). Kits: C_ONEFILE_1 = declare-only 5 (0047a9f0 006ed8c0 00820b80 00b2a010 00f3e120) + CSlider 4 + weather 3; C_ONEFILE_2 = CWideString 9; K2 Quadric 12 + chunks 11; K3 library pairs 20; K4 game pairs 25; K5 14 callers on shared headers. K1 claimed (29). Full text of the plan in the transcript, CB2 keeps r/P148.
- 28 Dec 04:00: C_COPYHOME_1 LANDED 4a6b472ce5, lcheck ok (13 differ = README's 13), census full, claims done. **Owner rule on wrong copies (REFERENCE.md last lines)**; all 252 NODUP copies read against Fable.exe: all go to the home (COPY_CALLS.tsv; research/realcall.py, copysearch.py, tmp1/via4.py). Two homes under one name: HeuristicBitch 00978790/0097abf0. A: the 104 bound-name NODUP copies right after 148+19; the 1,579 ANY bound after that. CB2 GO for C_ALIVESLOT_1.
- 28 Dec 04:05: B2 plan GETSUBDEF_1 (23) _2 (21+7) _3 (13) claimed with 15 homes; shared text = CDefClassBase_GetSubDef.h pattern *_SIZE_BODY; HOMENAME_3 now 12 rows (007fc800, 007fc730 released; ruling asked from A).
- 28 Dec 04:12: LEAFHOME_COPIES lists only DIFFERING copies; equal strong ones also give LNK2005 (B2). Asked A for full LNK2005 list of HEAD; else compile ~15,000 homes for selection (tmp1/dd.py, dd.tsv = names+homes+definers from orphan_cache). Claimed 005850fd 00646dbd 0041d8e7 008c0900 008f3100.
- 28 Dec 04:15: 0041e6d3 claimed for C_GETSUBDEF_3 (B2). A puts the 1->16 alignment question to the owner.
- 28 Dec 04:25: C_CARDVEC_1 STORED 30286f4f92 (92=92), waits for A's queue; after landing: lcheck, census, claims done, MODEL_TESTS +14, tell CB2 C_FILLINSERT_1. CB1: TALKLEAF_1 (11 rows, 00518dc0 out) builds; then **C_MINIEXIT_1** (9 rows claimed; 00656837 needs 'inline' on its __destroy_aux specialisation, else NODUP); then QUADRICS_2.
- 28 Dec 04:30: **A's list of double definitions: link_first/coordinator/DOUBLE_DEFS_2026-12-23.tsv** (2,482 names; differ: 464, equal: 2,018). Order: 148 + what else differs, then 104 and 19; equal ones only when the row is in a kit anyway (owner: build after names).
- 28 Dec 04:45: CARDVEC QUEUED 7b51d79b93, logs/control added (kits + pending). Deleted run folders of 7 landed (DEFTAB_1 2F 3G 4F PRIMTAB_1, COPYHOME_1): 2.6 GB free. **C_MAPPOS_1** (005faba0 005fbaa0 005fe840 00603000) claimed, own kit after MINIEXIT_1. 004f9df8 may use scoped inline_depth.
- 28 Dec 05:00: **C_HOMENAME_3 ACCEPTED 08d1f5a3a5** (12 rows, 4 headers), gate at B2; then take.sh, store. **C_DISPLAYPRIV_1** claimed (009be980 009bf160 009bf220 009c0e50), after HOMENAME_3 landed. CB1 pm/*.idx of landed kits deleted (0.8 GB). CB1 after CARDVEC landed: out/, run_pre_, run_, s56_, pm/base_ of C_CARDVEC_1 may go. 004f9df8 goes into C_MINIEXIT_1.
- 28 Dec 05:10: **C_HOMENAME_3 STORED 94e808981e** (67=67), waits for A's queue. After landing: sync, lcheck, census, claims done (12 rows + 4 headers), then C_DISPLAYPRIV_1 GO (B2).
- 28 Dec 05:20: **C_ALIVESLOT_1**: two DIFFCOPY_REF lines ACCEPTED (unused ~CIsThingAlive, home 00e241b0, copies in 00da6d50 00da7830, same_dead; tell A when storing); pkdok.py may read DIFFCOPY_REF.tsv (exact set, unused only, tested with wrong text). C_ONEFILE_1: 00f3e120 out (own kit), weather out if the 3 bytes do not come (own kit C_WEATHER_1), 00820b80+008203a0 -> **C_MAPBRUSH_1** (00820ab0 00820b80 008203a0 0081e960 0082e250).
- 28 Dec 05:30: header texts of **C_GETSUBDEF_1** (…CCREATUREDEF_SIZE_BODY without noinline; CDefString _EQUALSCASEINSENSITIVE_INLINE) and **C_DISPLAYPRIV_1** ACCEPTED; 00963640 trial with FIRSTTHING_BODY asked. Later MAY candidate: 006aeb10 (lib_definition_string.hpp 86).
- backup 04:24 pushed; next ~04:55 (clock UTC)
- 28 Dec 04:30 UTC: **C_CARDVEC_1 LANDED b8ee5563b4**, lcheck ok, census 0, claims done, folders deleted. C_FILLINSERT_1 GO (CB2). wt_coord on 1907ebfba5. Watcher 674 (next 675). Late logs go to agents/C/state/, A moves them.
- 28 Dec 04:30 UTC: asked A for MAY line 006aeb10 (C_GETSUBDEF_1; else 006aeea0 stays out). **009bea10** (136 bytes, SetVirtualCoordsAsResolutionIndependant, nothing refers to it) = one more function without a row: owner question together with the other rowless ones (009be3c0 etc.).
- 28 Dec 04:40 UTC: C_HOMENAME_3 QUEUED b00bb5cc88. **C_ONEFILE_1** = 9 rows (0047a9f0 006ed8c0 00b2a010 0054b360 0054c140 0054c150 0054c1b0 006ed510 006ed9e0), header CCombatManager.h accepted, builds after C_ALIVESLOT_1. Watcher bwuoz3vhw log_seen675 (next 676).
- 28 Dec 04:45 UTC: **C_TALKLEAF_1 ACCEPTED 3d46902e6b** (11+60 rows), gate at CB1 with SHIP_UNUSED_OK=1 (two unused outside copies of 004dbaaf in 00679560 0067c570, as at HEAD); store with SHIP_UNUSED_OK=1 and tell A.
- 28 Dec 04:55 UTC: **C_HOMENAME_3 LANDED 96d7ac6293**, lcheck 12/12, 0 differ, census 0, claims done. A: MAY line 006aeb10 YES (C_GETSUBDEF_1 with 23+1 rows). C_DISPLAYPRIV_1 GO for B2. Watcher b4ofcaz8x log_seen676 (next 677).
- 28 Dec 05:00 UTC: **OWNER ASKED** (chat): may 004f9df8 land with one differing deleting destructor (??_GCCardPositionsDef, home 004ebe96 38 bytes, copy 28, slot 0 of 012439dc, same behaviour 89 runs), i.e. a second line in A's slot_copy.tsv? Evidence: retail expands ~CCardPositionsDef in 004ebe96, calls 004f9cfc twice from the later object. On YES: tell A (verbatim words) with sha 114e3201d1..., CB1 kit C_CARDPOS_1. Until then row stays open; C_MINIEXIT_1 builds without it (9 rows). C_TALKLEAF_1 gate runs on 1aff91d3ca. Watcher b7o8lg1ws log_seen677 (next 678).
- 28 Dec 04:50 UTC: 004f9df8: inline controls exhausted (tables in lanes/CB1/k/C_CARDPOS_1/NOTES.txt): both functions want opposite decisions on ~CCardPositionsDef. Only the owner's word is left (asked in chat; A asks in its session too). A: no line in slot_copy.tsv, no kit before the answer. Watcher bn0rfv3kc log_seen678 (next 679).
- 28 Dec 04:50 UTC: **C_ALIVESLOT_1 ACCEPTED db4fa0eedf** (19 rows, 2 headers; two DIFFCOPY_REF lines), gate at CB2. **C_ONEFILE_1** 10 rows now (+005356a0). 005356a0 taken out of B_STLHOMES_1.
- 28 Dec 04:55 UTC: **C_TALKLEAF_1 STORED 9a03058163** (59=59), log entry (SHIP_UNUSED_OK=1). After landing: sync, lcheck, census, claims done (11 rows + header), C_MAPPOS_1 GO (CB1). C_MINIEXIT_1 built, sha to come.
- 28 Dec 05:00 UTC: **C_ALIVESLOT_1 STORED 39f8076f26** (82=82), log entry. (ED1..4 rows: the claim note must hold "taken from ED1 / given by A 2026-12-27 21:07", or the trial hand-over refuses.) **C_ONEFILE_1** 12 rows (+0053848f 005384dd): CB2 tries the SIZE_BODY pattern for ~CCountedPointer<CAction> (home 00429b72); else DIFFCOPY line YES. Backup 04:50 pushed, next ~05:20.
- 28 Dec 05:05 UTC: C_ONEFILE_1 13 rows (+005359a0), CCountedPointer.h _CACTION_DTOR_SIZE_BODY ACCEPTED, no DIFFCOPY line needed.
- 28 Dec 05:0x UTC: C_MASTEROBJ_1 ACCEPTED 653864d2ac (rd_ saved, claims written); B2 runs the full gate -> take, store. Order: before C_SHARED_1B.
- 28 Dec 04:55 UTC: C_DISPLAYPRIV_1 ACCEPTED f38b5cd098 (rd_ saved; ED4 note in the claim); B2 runs both full gates (MASTEROBJ_1, DISPLAYPRIV_1).
- 28 Dec 05:00 UTC: C_SHARED_1B ACCEPTED 82d52e0a22 (rd_ saved; six new unused _M_increment copies as landed 005331a0: FORCE_NEWDIFF_READ=1 at the store; README number 178->179 by D3). Gate on B2 after C_MASTEROBJ_1 has LANDED.
- 28 Dec 05:02 UTC: A queued C_TALKLEAF_1 (c98c2732db). Watcher log_seen679 (next 680).
- 28 Dec 04:56 UTC (real clock): C_GETSUBDEF_1: 00707930 joins (one file with 007079e0; C's claim); 005b36e9 stays only if D1's UNCHANGED clash check passes with GetPos strong as at HEAD, else out (open work). D1 wanted to change its build script, was stopped by the permission system: stays unchanged.
- 28 Dec 04:57 UTC: A queued C_ALIVESLOT_1 (2339b0ca0e). Watcher by6buctlw log_seen680 (next 681).
- 28 Dec 05:00 UTC (real): C_ONEFILE_1 prekit.ok line for 00a84110 YES (object compiled and read here; audit line old, told A). CB2: C_FILLINSERT_1 builds first, then ONEFILE_1.
- 28 Dec 05:05 UTC (real): **C_MINIEXIT_1** 7c0bf34474 read, sent back for 0064dd9a: two of three new forced-inline switches do nothing (measured, tmp1/me/cmp.py), HASTC_FORCEINLINE into the Inline-budget line; noinline macro in 00656837. DIFFCOPY_REF 00656837/009d83e0 ACCEPTED, calltgt 00617d30 00615520 allowed. New sha: read only the difference to tmp1/me_old; CB1 gates at once. **Loose compiles: export FABLE_ROOT=$S/wt_coord, else the headers of the OLD main checkout are used.** C_MAPPOS_1: 17 copies to cure, header list comes.
- 28 Dec 05:10 (real 04:59) UTC: C_GETSUBDEF_1 grows to about 32 rows: +00811470 008115a0 005d66ba 00664ba0 006de8c0 0072f170 008af850 (all claimed), 00707930+007079e0 one file equal. 005b36e9: GetPos; the lane check of D1 stays; B2 asks ITS user about D1's build line. C_ACTIONDTOR_1 13 rows without 0053e880 0053e4e0 (order pair: only cure, else pair + emulator result ahead in the log for A).
- 28 Dec 05:06 UTC (real): **C_TALKLEAF_1 LANDED 18ed871551**: lcheck 71 compiled, 2 used differing copies = README's (005fe840/006182f0, 00718650/0065d7ba, both HEAD's), census 0, claims done (005fe840 re-claimed for MAPPOS), MODEL_TESTS +3, six build folders deleted after check. CB1 told: MAPPOS_1 may build. **C_MASTEROBJ_1 STORED a4dba92d27** (106=106), log entry 55adc775f3; after landing: tell B2 (C_SHARED_1B gate). C_ACTIONDTOR_1 = 14 rows (00428d39 + 13 with DELETEDATA_DECL_ONLY).
- 28 Dec 05:10 UTC (real): **C_DISPLAYPRIV_1 STORED 135c0df9e0** (47=47), log entry. C_GETSUBDEF_1 = 32 rows, 005b36e9 cured (GetPos declared only, named local); header text CTCHeroAttachableAppearanceModifiers.h _ONCREATE ACCEPTED. C_ACTIONDTOR_1 14 rows claimed with ED note. C_MAPBRUSH_1: +0081ef30 (thin of 008203a0) +00825440, headers CMap CScriptedMapBrush CHeightMap CWorldMap claimed; /d2inlT80 on 008203a0 allowed (rule: flag before forceinline).
- 28 Dec 05:12 UTC: watcher bauoi3rpq log_seen681 (next 682). Backup now, next ~05:45.
- 28 Dec 05:18 UTC: **C_ALIVESLOT_1 LANDED a51506d2f7**: lcheck 19 of 19, 2 used differing = README's (00cdf160 in 00da6d50 00da7830), census 0, claims done. C_MAPBRUSH_1 = 8 rows (0081e960 0081e9c0 0081e9f0 0081ef30 008203a0 00820ab0 00820b80 00825440), Peek names accepted (order in FableWin.pdb). **For the owner's list of rowless functions: 0081e930 CMap::GetScriptedMapBrush(long), 43 bytes; 009bea10 SetVirtualCoordsAsResolutionIndependant, 136 bytes.** Watcher log_seen682 (next 683).
- 28 Dec 05:22 UTC: C_SALOUTKS_1 (B2): agreed in principle, +00c5dfe0 00c5e0c0 00c5e130 00c5e1c0 as thin pick-any rows of 00c5ead0 (claimed, header CSalOutputKS.h too); waits for D3's evidence (selection in SalOutputKS.obj, callers, order table, trials), then I ask A for MAY lines (4 plain members strong->pick-any). Rowless for the owner's list: 00c5e150 CSalEvent::Set 11 bytes, 00c5e200 CSalThread::Wait 32 bytes.
- 28 Dec 05:26 UTC: C_ALIVESLOT_1's build folders deleted after check (257 MB). C_MAPBRUSH_1: four header texts ACCEPTED, builds after ONEFILE_1 and FILLINSERT_1; README: address of the second ApplyScriptedMapBrush overload.
- 28 Dec 05:15 UTC: A queued C_DISPLAYPRIV_1 (4bbe14d010) and C_MASTEROBJ_1 (e81122d603). Watcher bjbqxgifq log_seen683 (next 684). When MASTEROBJ_1 lands: tell B2 (C_SHARED_1B gate).
- 28 Dec 05:24 UTC: **C_MINIEXIT_1 ACCEPTED f62a860239…** (rd_ saved), gate runs. C_MAPPOS_1: 16 of 17 copies cured with new header stlport/fable_ui_size_copies.h (text accepted, claimed); left: Reset 00429c6f in 00603000 as at HEAD (accepted for that object, home first line 774); CB1 tries 005fe840 in its own object with 005faba0/005fbaa0 only declared; if not possible comes back with numbers.
- Backup due ~05:45.
- 28 Dec 05:30 UTC: C_SALOUTKS_1 plan ACCEPTED, 5 MAY lines asked from A (00c5dfe0 00c5e0c0 00c5e130 00c5e1c0 00c5ed80): builds after A's yes. **New split: C_GETDEF_1 (16 rows, GetDef<CThingBaseDef> copies, after C_SHARED_1B LANDED because of 005b43a2) BEFORE C_GETSUBDEF_1 (34 rows: +006ddcd0 006de280, unit flag /d2inlT77 yes).** C_MAPPOS_1: (a) accepted: one object for all four rows, Reset used+different in 005fe840 and 00603000. **Owner's rowless list now: 0081e930 009bea10 00c5e0f0 00c5e150 00c5e160 00c5e1e0 00c5e200 00c5e390 (also 009be3c0).**
- 28 Dec 05:36 UTC: **C_MINIEXIT_1 STORED 3e4c35728b** (59=59), log entry. MAPPOS_1 all four in tc_inventory_map.cpp, emulator run + 2 tests, then builds.
- 28 Dec 05:22 UTC (clock): **C_DISPLAYPRIV_1 LANDED 154550e3d9**: lcheck clean, census 0, claims done. Watcher bh7xhcozh log_seen684 (next 685). Backup due 05:45. MASTEROBJ_1 lands next -> tell B2.
- 28 Dec 05:21 UTC (clock): C_GETDEF_1 = 19 rows (16 + 005d66ba 00811470 008115a0 with only GetDef changed); pair list to me before build.
- 28 Dec 05:26 UTC (clock): C_FILLINSERT_1: 5 CALLTGT_OK lines accepted (homes 00819440 00b95fa0 00b967c0 with made-up names → later kit **C_HOMENAME_4**, claimed) on condition delete in the 00b967c0 copy = 00bfe9bc. C_ONEFILE_1 built, sha 2fde23cc2b…, last stage checks. C_MAPBRUSH_1 GO runs; rowless too: 00820c50 CMap::ApplyScriptedMapBrush(const CScriptedMapBrush&, bool) 54 bytes.
- 28 Dec 05:28 UTC (clock): C_SALOUTKS_1 final header ACCEPTED (GetMinBufferSamples in class without switch, if all readers equal), +00c5e050 (11 rows), waits for A's 5 MAY lines. C_ACTIONDTOR_1 waits for C_SHARED_1B LANDED (005cd074).
- 28 Dec 05:33 UTC (clock): **C_ONEFILE_1 ACCEPTED 2fde23cc2b00…** (rd_ saved), only the catalog's Module of 005356a0 → std::_List_base<CCountedPointer<NUISystem::CAction> > (CATALOG_EDITS + README, stage unchanged); gate runs. C_MAPBRUSH_1 = 11 rows (+004fe510 CWorldMap::ApplyScriptedMapBrush(name,bool), 00820c90 CMap::ApplyAllScriptedMapBrushes, 0088f480), claimed; CMap.h one more declaration ok, CWorldMap.h text to me. C_SALOUTKS_1/A: MAY lines open. C_WEATHER_1: 00b52dd0 equal with GetMap(x,y) one condition.
- 28 Dec 05:40 UTC: **C_MASTEROBJ_1 LANDED a17f2e9ef0**: lcheck 0 differing, census 0, claims done. **B2 told: C_SHARED_1B gate starts.** Queue at A: C_MINIEXIT_1 (stored 3e4c35728b). Watcher byvqv0z5l log_seen685 (next 686).
- 28 Dec 05:31 UTC (clock): C_FILLINSERT_1: TWONAME_OK one line for 00b95fa0 accepted (home renamed in C_HOMENAME_4). C_ONEFILE_1 gate since 05:28 at a25ba132f0.
- 28 Dec 05:33 UTC (clock): A: 5 MAY lines for C_SALOUTKS_1 GRANTED (B2 told, may build); C_MINIEXIT_1 QUEUED a5ae68b7ee. Watcher bqdw9v3sl log_seen686 (next 687).
- 28 Dec 05:34 UTC (clock): C_SHARED_1B gate on B2 since 05:31; no unwind rows in 1B, SALOUTKS_1, 00428d39. Backup now, next ~06:10.
