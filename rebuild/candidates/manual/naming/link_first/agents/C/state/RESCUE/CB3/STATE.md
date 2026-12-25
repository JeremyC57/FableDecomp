# CB3 hand-over (2026-12-25 03:30 UTC). The dated log up to here is STATE_LOG.md; details of a kit: search its name there.
Paths: S=/tmp/claude-0/s/912842151751/scratchpad, L=$S/lanes/CB3, KITS=$S/codex_review/kits, worktrees $S/wt_cb3 (builds, pre-checks) and $S/wt_cb3_t (gates). Rules: $S/lanes/TABLES_BRIEF.md and research/BUILDER_BRIEF_2.md first.
CB3 is paused by the owner's decision (three builders) after C_CTCTAB_5. Nothing of CB3 runs then.

## 1. Kits
| Kit | State |
|---|---|
| C_CTCTAB_1, C_CTCTAB_3 | landed |
| C_CTCBASE_1 | landed 817d65951a |
| C_CTCTAB_5 | gate PASS at a5a606fdc8, waits for landing (section 6) |
| C_CTCTAB_4 | 49 rows, 25 headers, inputs complete in in/C_CTCTAB_4, NOT built. Before the build: `tools/rebase_in.sh C_CTCTAB_4 e7c607e0da <head>` (headers changed by _3, _5, CTCBASE_1), pretest_ht.sh, vtpre.sh, uckpre.sh, research/overlap.py. README draft readme_ctab4.md. HOME_CHANGE 0x004C6FB0 (COMPGEN in both PDBs, on the MAY list). Row 0x0079D110 keeps its own class (reason in the draft). 0x0071E130, 0x004C6FB0, 0x0071EE50 are in it and close table 0x01265BB0. |
| C_CTCTAB_2 | 28 rows nv/ct2.rows, tables tt/T2.tsv, sources from run tt/t2 (out/src) and tt/t2/handsrc, headers tt/t2/hand. Homes to rename: 007306c0 ?OnInitialActivate@CTCDoor@@UAEXXZ, 007311f0 ?FrameUpdate@CTCDoor@@UAEXXZ, 007f59c0 ?OnInitialActivate@CTCTargetingBase@@UAEXXZ. Hand drafts nv/del1/d. in/ not filled yet (tools/tokit.py). |
| C_CTCLIST_1 | 0x004B8920 (_List_base<CIntelligentPointer<CThing>> constructor, pick-any, no HOME_CHANGE line) and its callers 004dda37 004ddaed 004ded6f 004defa7 004df2d4 004e748a 0065b400. Drafts tt/h5/ (0065b400 missing), header tt/t2/hand/stlport/fable_thing_pointer_list.h. NOT compiled: 004dda37 004ddaed 004ded6f 004df2d4. The first three have short class tables of their own (CTCTargetingAI 012411fc, CTCThingOwner 012412a4, CTCParticleAttachmentTracker 01241ab4): give them the whole virtual list in the same kit. Take 004defa7 004df2d4 004e748a 0065b400 from the head. |

## 2. What is left of the CTC and SCRIPT tables
LEFT_TABLES.tsv has every table of the two groups: state, group, order, address, name, fault, the list in tt/ that holds it, and each row that has not landed with the kit it belongs to (made from GROUPS2.tsv and the kits' row lists; not measured again on the head).
- CTC: 315 tables. 106 done, 28 closed by C_CTCTAB_5, 22 by C_CTCTAB_4, 26 by C_CTCTAB_2 (these need _4 or _2 to land), 133 open (05:58: five that only a signature kit had touched, 01266314 0126cb60 0126cb7c 0126ffb4 0126ffcc, stood under done by mistake; measured, still short; HANDOVER_TABLES/ROWS.tsv has them right). The others: 76 in tt/M2.tsv (run m2), 22 in tt/M3.tsv, 30 in no list yet.
- SCRIPT: 130 tables, all open: tt/S1.tsv (31 tables, 84 rows; order 1), tt/S3.tsv (96 tables, 120 rows; order 3), 3 in no list.
- Next runs in this order: m2 (the folder has no vt/ any more, the tool makes it again), s1, then M3 and S3. Command: `r2s/tabtool.sh tt/m2 tt/M2.tsv` (takes trial.lock itself; about 30-60 minutes, hand sources in tt/m2/handsrc and tt/m2/hand/engine are used).
- Table 0x0126AE78/94 (CTCGraphicAppearanceSprite: 0077c3e0 0077c440 0077c7e0) and 0x0125FC54 (006ddae0 006ddb80 006dfb40) are free now.
- Ten rows still hold a short 0x0125A170 (CAGraphicAppearanceComponent): 0077be40 0077c2a0 (C_CTCTAB_4), 00727b40 00728000 00753170 00753290 0077c3e0 0077c7e0 007a66a0 007e14c0 (open).
- Order 4 and STUB tables (abstract bases) last; do not cure one alone.
- Not ours: 0126a6a4, 01264c44 (CB4), CB1's UI, CB2's IPTR and ACTION rows; rows of A's editors: see STATE_LOG.md "Lent to A's ED1".
- 0x00987D10 (~CShaderBase, two landed spellings, 81 objects: nv/shb.out) and 0x00451182 (real name: _Rb_tree_base constructor of the EOpinionDeedType tree) wait for a kit.

## 3. Resting name kits (after the tables; owner's order). Inputs in in/KIT, rebuild on the newest head
C_NONAME_3 (33 rows, readme_nn3.md) before C_NONAME_2 (readme_nn2.md; 00eed280 00efc4c0 00efc8a0 also in C_SCRIPTTAB_09); C_NONAME_1 (128+2, readme_nn1.md); C_NONAME_4 (13, readme_nn4.md, two lines say 14); C_BLOCKDEF_1 (18, readme_bd.md); C_DEL1_1 (37 rows, after C_R3PLAIN_3 and C_MODETAB_2; eleven rows went to CB4, texts nv/given_cb4); C_DEL1_2 (006b0150 006b1450 006afbf0 006b0730 00723400 and thin 006b14d0 006b14f0 00723450; after C_SIG_2); C_OPINMAP_1 (004df92a 004dd3c4 004dbaaf + 00679560; scratch nv/c679, three attempts described in STATE_LOG.md); TABDTOR_2 rest (nv/tab2: 004e5c2f 008b8190 008f5740 00925d90 00925e40 004e4082 004dd487 004dbb6d); C_TABFN_3 (after C_SIG_4); C_TABFN_4 (after C_R3PLAIN_1, C_R3HDR_1; 0041a8d0 0054a5d0 005540f0 0055c560 went to CB1, texts nv/given_cb1); C_SPAWNEDHDR_2/_3/_4 (125/126/124); C_LEFTOVER_1/_2 (tools/chain_lo.sh); C_SCRIPTDTOR_2; C_BASEDTOR_3 (17 rows, list in STATE_LOG.md). Build line list before the tables: nv/line2.before_tables.txt.

## 4. Tools (all in $L/tools unless a path is given; run with `env -i HOME=$HOME PATH=$PATH bash ...`)
- r2s/tabtool.sh FOLDER TABLES.tsv: corrects class tables by program; result FOLDER/out (REPORT.txt, src, hdr). Hand sources go into FOLDER/handsrc/ROW.cpp, hand headers into FOLDER/hand/engine.
- tokit.py FOLDER KIT TABLES.tsv [ROWS to leave out]: puts a run into in/KIT. It clears src, hdr, tests; add HOME_CHANGE.tsv, VT_GONE.tsv, tests afterwards.
- nv/patch5.py ROW..: takes a hand source checked after the run into the run's report (tt/t5 only; needs nv/x9_all.tsv).
- vtpre.sh KIT (tables of the inputs against HEAD), uckpre.sh KIT (used copies that become wrong), pretest_ht.sh KIT (behaviour tests on the inputs), rebase_in.sh KIT OLD NEW (merges header and row changes of a newer head into in/KIT).
- nv/line4.sh: the build line; reads line2.txt (`KIT <tab> title`), stop file line2.stop, marker line2.done; runs chain_hdr.sh (build, 6b) and preb.sh (pre-check).
- finkit.sh KIT /abs/DRAFT.md: README and record checks, after PREBDONE. Then nonamefix.py KIT, research/hdreq.py KIT, research/catmod.py KIT (cwd wt_coord).
- newdiff.sh KIT (every copy of the kit's objects against Fable.exe, NEW = not at HEAD; HEAD side is $L/ht), ownlink.sh KIT (gate step 7b before the sha), research/stagecheck.sh KIT N, shas.sh KIT (stage sha).
- gqt.sh: gate loop; gates a kit of gqt.txt when ready/KIT exists; log gates_t.log. gates_b.sh KIT: second gate place in wt_cb3.
- vtreadme.py, effect.py, outrows.py KIT: parts of the README. stagesub.py KIT ROW EDITS.py: a text edit in in/, b/ and the stage at once (then all checks again).
- htup.sh: brings the clean tree $L/ht to origin/FullDecomp-C (ht/BASE must hold a plain sha).
- nv/od.py OBJ NAME (`. nv/env.sh` first), exedis.py ADDR LEN, nv/cpt.sh OBJ ROW (all copies of one object against their homes).

## 5. Findings that are not in TABLES_BRIEF.md
- `#pragma optimize("s", on)` alone gives the constructors of the size files their frame pointer. `optimize("y", off)` is not needed and is wrong: the deleting destructor beside it then gets a frame pointer that Fable.exe does not have (0x0065B400).
- A deleting destructor takes the setting of the function that stores the class table. Template copies take the setting at the END of the file. `#pragma optimize("", on)` as last line cures size/speed errors of template copies when nothing used changes.
- A thin row of the DESTRUCTOR's file is often cleaner than one of the constructor's file: fewer copies come along (0x007CD810, 0x00798310, 0x007CBD80).
- When Fable.exe has the destructor in line in ??_G, constructor and destructor must stand in one file; the other row becomes thin.
- An equal pick-any copy of a STRONG home still stops gate step 7b. Run ownlink.sh before the sha.
- Used ??_G of CIntelligentPointer<CThingCreatureBase>/<CThingAICreature> with 30 instead of 28 bytes: landed switches FABLE_RETAIL_TARGET_/TRESPASSER_CREATURE_POINTER_OWNER_PASS32, before any optimize pragma. CDefPointer<CDefClassBase> 27 instead of 24: FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY.
- CTCBase cannot be copied (C2558): no `new X(other)` trick. An implicit destructor alone: anonymous-namespace DestroyOne.
- dircheck.py and names_chk.sh find spellings that a kit makes worse (0x00731DB0: class key of CSpotLightInfo). dircheck reads the build's objects in b/, so it still shows the old state after stagesub.py.
- cl under Wine hangs on `#error` and on a missing source file until its time limit.

- kit_tests.py / pretest_ht.sh with single rows: name the PARENT of a thin row too, else the thin row is compiled with HEAD's text of the parent and the test ends in LINK_FAIL.
- A test links the row's whole object: when the object holds a class table, the test has to define every virtual function of the class (examples: tests of 0x0071A730, 0x007E2760).
- vtbetter.py with a removed table name that stands for several addresses at HEAD needs VTB_HEAD_OBJ (the gate sets it; tools/st6fix.sh does now).
- A row outside the kit with a differing copy of a home that goes pick-any stops step 6b ("outside copies listed"): make it a thin row, or cure it (0x0072A730).
- Tables whose rows landed only with a signature or name kit are NOT done: measure them (five such tables were wrongly "done" in LEFT_TABLES.tsv, corrected 06:00).

## 6. C_CTCTAB_5 (last kit of CB3)
63 rows, 23 headers, closes 28 tables. ACCEPTED by main at stage sha 2cadc8f649a55e30e9fae898237f4a7339068652. FULL GATE PASS 06:34 UTC at a5a606fdc8 (gates_t.log); handed to main for the landing queue. If it has to be redone: the build folder b/C_CTCTAB_5 is kept until the kit has landed, then it can go. Inputs in/C_CTCTAB_5, build b/C_CTCTAB_5, README draft readme_ctab5.md (same text as the kit's README).
Left out, for later:
- 0x0066126B (??_G of CTCVillage, made-up landed name; the only slot 0 of the kit's tables that slot0.py names). As a thin row of 0x0065B400 it brings a new unused differing copy of ~set<long> (source nv/keep_t5/0066126b.cpp). Not tried: thin row of the DESTRUCTOR's file 0x0065B598, which stores the table too; that way helped in three other rows.
- 0x004E74F8 (~CTCCarrying) and 0x004E74DC. Two tries on the unused copies (tt/t5/handsrc/004e74f8.cpp): (1) size setting to the end of the file: ~vector<pair<long,CIntelligentPointer<CThing>>> has 30 bytes and ~CVectorMap<...> is a 5-byte jump, Fable.exe 0x004E34EC has 35; (2) `#pragma optimize("", on)` as last line: ~vector right, ~CVectorMap still 5, and ??_G of the pair (0x004DA6A9) gets 33 instead of 31. Not tried: the two switches of the home's own file 0x004E34EC (FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE, FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL).
- 0x007C7720: real name ??$GetDef@VCSpecialAbilitiesTurncoatSpellDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCSpecialAbilitiesTurncoatSpellDef@@@@@Z (its caller 0x007C6760 uses it now); the landed row keeps ?GetDef_007c7720@... : name kit.
- Unused copies wrong at HEAD: ~set<long> in 0x0065B400 (home 0x004AC8A0), CCountedPointer<C3DSkeletalMorph>::ReleaseData in 0x007865E0 (0x005BA0F8), PeekTC<CTCCarrying> in 0x007CD390 (0x0059422B).

## 7. What the next builder reads first
1. This file, then $S/lanes/TABLES_BRIEF.md (all of it; its last entries are checks to run before a sha: newdef.py, slot0.py, newhdr.py) and research/BUILDER_BRIEF_2.md.
2. The CTC and SCRIPT groups belong to the second machine (branch FullDecomp-B; agents/C/state/HANDOVER_TABLES, ROWS.tsv is the list that counts). Nobody here takes C_CTCTAB_4, C_CTCTAB_2, C_CTCLIST_1 or SCRIPT rows without main's word.
3. For the resting name kits (section 3): rebase the inputs on the head, then newdef.py, build, checks as in section 4.
4. No loop of CB3 runs any more (stop files line2.stop and gqt.stop are set: delete them first): start nv/line4.sh (build line) and tools/gqt.sh (gate loop, argument = any dead pid) again when a kit is built.

## 8. Disk clean-up (25.12. 06:3x UTC, main's order)
- Removed: b/ and runb_ folders of landed kits, nv/vtp trees (vtpre.sh makes them again; their .txt results stay), nv/nn/union, tt/*/research (caches of the table tool), tt/t5/vt.
- The rows and headers that the table tool wrote in those runs are saved in keep_tt/RUN/cl and keep_tt/RUN/ov; the row lists of uckpre.sh in keep_tt/uk. Hand sources, headers and results stay in tt/RUN/handsrc, hand, out.
- env.sh is gone from the tt/ folders on purpose: r2s/tabtool.sh then sets the folder up again at the next run (hand/ and handsrc/ are kept).
- ht/ and r2s/ must STAY: folders of CB1 (v12/tt3) and CB2 (tt/act1-3) link to them. `du` shows ht and copies of it as large, but they are hard links: tools/freed.py DIR.. shows what a removal really frees; tools/uniqtext.py DIR.. shows source texts that exist nowhere else.
- After the PASS also removed: cs/census/cache (pcache.sh links it again from the shared cache; line4.sh calls it), runb_C_CTCTAB_5, nv/vtp/C_CTCTAB_5.
