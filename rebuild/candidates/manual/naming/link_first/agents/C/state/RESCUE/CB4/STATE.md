# CB4 state 2026-12-24 20:55
- Queue r/queue.txt (queue6.sh): C_SIG_1 rebuild running; next C_CTORS_1 (cured: whole table on _VIRTUAL_MODEL, new row 006f7e40, new switch in CCreatureAction_ScreamerDrainOutOf.h), C_MAPCTOR_1, C_SIG_3. After each: read after.out, pb.log, step6 (no STOP), send main the sha.
- C_DEFTAB_1 (53 rows, 17 headers, inputs in in/C_DEFTAB_1; texts by r/defgen.py + r/defgen_x.py + r/defcom.py, headers by r/defhdr.py, thin homes by r/defthin.py): trial run r/deftab.q.out; claims asked. Left: pt, prep, draft, queue line `d1`.
- C_DEFTAB_2 (trial, 172 thin rows of implicit constructors on the Alloc unit, orders 2 and 3 of DEF): r/dt2.sh -> r/deftab2.q.out; keep the rows with SAME and a full table.
- Later kits as in the older notes below.

## NOW (2026-12-24 ~17:50 UTC)
- C_FOREACH_1: gates passed, stored for A. C_SIG_1 (51) is building (queue5.sh, r/queue.txt); r/after.sh waits for it (r/C_SIG_1.after.out). Then m1 C_MAPCTOR_1 (41, rebuild): start after.sh for it.
- C_R3HDR_0 has 48 rows: 007bed30 + 008c89d0 (SetKnockDown; claimed). README draft from r/h0.readme.py, PAIRS still open.
- NEW-NEQ copies of all C_R2PLAIN kits are cured or their rows are out (R2_BACK.tsv). C_R2PLAIN_2 books one copy by in/C_R2PLAIN_2/PKD.tsv (chain_hdr.sh passes it).
- C_R3HDR_1: put `h1 C_R3HDR_1` back in queue.txt when C_R3PLAIN_1 has LANDED. s2 C_SIG_2 after C_R3HDR_0 landed; s5 C_SIG_5 after C_SIG_3 landed. C_MAPCTOR_2 landed: tell main (DTOR_2).
- r/oldsym.out: early search of removed names, kit by kit; act on ORPHAN lines.
- C_ALLOC_1 begun (in/C_ALLOC_1); r/ALLOC_NOTES.txt.

## Rows out of C_R2PLAIN_1 (24 Dec, not lost)
00c2bc60 00c2bc80 00c362d0 00c36d60 (constructors of CVtable_012b44b8 / 44c0 / 50e4 / 51d0) and 006c5410 (CWitnessesSearchingDeed). No name changes. The draft made each one unit with its caller's row
(00c2bcf0, 00c2bd40, 00c363e0, 00c36e00, 006c6990), because the constructor is defined strongly in both. The callers are built with /EHsc: without that flag the unit writes a differing copy of the caller
(37 bytes against 77); 006c5410's unit writes ~CDefPointer<CDefClassBase> and Release with 27 bytes against 24. Drafts: r/dropped/r2p1/. To do as thin rows with the caller's flags in the catalog.
0082d1d0: CB2, C_HDRDECL_4.

Out of C_R2PLAIN_3 for the same reason (drafts r/dropped/r2p3): 00f28f90 00f29530 00f29d00 00f29da0 00f29dc0 00f2a250; out of C_R2PLAIN_4: 00b1fe80 (r/dropped/r2p4).
Out of C_R2PLAIN_4 too: 008aca50 (`vector<CScriptThing>::_M_clear`; the used 38-byte copy in 00cbfb7d must be cured first), 0088b0c0 out of C_R2PLAIN_2 (goes with 00501d30: 0x004046B0 is ~_List_base).

- main 18:10 UTC: ALLOC_ARG rows 00800380 and 00800ca0 belong to CB2 (C_ALLOCCOPY_1). CB2's C_LIBPK_3 also needs libpk/PKCWideString.h, CSoundEmitter.h, CAllocateVisitor.h of my C_LIBPK_1 (pk): who builds first adds the two new headers, the other uses them; run overlap.py before pk.
- CB2 (18:12): C_LIBPK_3 adds those headers; pk uses none of them, any order.
- main 18:25 UTC: 004de8c2 leaves DTOR_2 (22 rows left): CB3 builds it in C_DEL1_1. ED1's THIN_2 (14 static start-up functions, agents/A/WIP/ED1/THIN_2, not built) is free for C, nobody's yet: possible later work.
- hdrcompact.py KIT (18:50 UTC) joined comment lines in the hdr/ of C_ALLOC_1 C_R3HDR_0 C_R3HDR_1 C_SIG_2 C_SIG_4 C_SIG_5 so that FABLE_STATIC_ASSERT lines keep their numbers (backup r/hbak_KIT); do NOT rerun hdr0.py; overlay for q.sh = cp in/KIT/hdr/*.h q/engine/. hdr.base = sha1 of the HEAD text; aphdr.py stops when HEAD's header moved. eqt.sh KIT checks who sees another text.
- SelectEntryFromData@CGuiControlListBox (QAEXK, Ego_r 0x00BABDF0, FableWin 0x03257DD0): no member of this class is landed; 0x00C3EA60 carries only a catalog label of the class. No home found (18:37 UTC).

## NOW 19:00 UTC (24 Dec)
- queue6.sh pid 30837: m1 C_MAPCTOR_1 builds; next s1 C_SIG_1 (53 rows; three ctor rows moved to in/C_CTORS_1, which waits for A's MAY list; five emitter rows added, claims asked). After k2fin of s1: python3 r/r2.readme.py C_SIG_1 (draft), README has item on the emitters.
- defown.py KIT (tools): outside units that define a new own name. Open hits: C_MAPCTOR_2 0045368c in 006765a0; C_R2PLAIN_2 0073fe70 in 0073fdb0; C_R2PLAIN_4 several ~CAIStateGroup; C_R3HDR_1 008f2ac0 in 008f1cd0; C_R3PLAIN_4 00af40b0 in 00aee560. Check each: strong home + outside copy = stop at 6b.
- C_ALLOC_1: 005f4b30 push_back specialization, 004ebdf1 done; left: pre_tables (pt.sh), eqt.sh, prep, draft, queue tag a1. C_ALLOC_2: 6 rows drafted (004b8c00 004aff80 004b49e0 004ba590 004b9af0 005e4430), not compiled.
- Load rule of main: later kits only nice 19, one at a time (r/later.sh pt:KIT eqt:KIT).
- pre_tables.sh takes engine/_quarantine/CMap.h: pt.sh puts headers into hdr/engine/.
**19:10 UTC**: C_CTORS_1 = 3 rows (008b9150 008c5b30 0090a760, inline ctor + helper; A's MAY yes in 529d37679e; 008c5b70 is CB2's C_R4NAMES_08); README must carry A's evidence (COORDINATION_LOG "2026-12-24 19:00 UTC A"), "one PDB"; build behind C_SIG_1. C_ALLOC_2 draft = rest of ALLOC_ARG (qa.sh runs, r/al4.tsv plan, al4/al5/al6.py done; 7 rows moved to r/al_later, shared with kits of CB1/CB2). Pinned asserts (_AT) are fine: hdrcompact corrected.
19:35 UTC: C_KEYCAM_1 (new, small, in/C_KEYCAM_1): element class of the spline key vectors is CTCCameraPointScriptedSpline::CKeyCamera (FableWin/Ego_r). Homes with the wrong un-nested name: 0075ef00 0075f0e0 0075f130 0075f180 0075f1f0 0075f3e0 0075f860 0075faa0 0075fae0; caller 0075e460 = ?EditUpdateInsert@CTCCameraPointScriptedSpline@@QAEXABVCCamera@@@Z (needs add-only declarations in engine/CTCCameraPointScriptedSpline.h: CKeyCamera ctor, EditUpdateInsert). 0075e4c0 has the right names already. All FREE in take_ed. Claim to ask.
C_ALLOC_2 = persist rows (28 + 8 callers), C_ALLOC_3 = the other containers (+ callers rewritten on shared headers: 0043fe40 00440650 00440d40 004c3760 004bfe20 004eaad0 004eae1e 004eabe5 004eaf33 009e99c0 005ed940 005ec7c0).
19:45 UTC: CB2's C_CWADFILE_1 lands engine/CDateAndTime.h first (INITIALISE_FILETIME). For C_R3HDR_1 then: cp r/h1_CDateAndTime.h in/C_R3HDR_1/hdr/CDateAndTime.h (CB2's text + my FIELDS_CTOR block after it), and check HEAD equals CB2's text apart from my block. C_R3HDR_1 waits for C_R3PLAIN_1 AND C_CWADFILE_1.
- 0x008DE650 (table 0x0127851C): when taken, comment line in row and test: `// slots 13/14 are the landed GetParticleEffectIndex/GetModeDurationSeconds).` (CB2, C_MODETAB_2)
- main: table 0x012673CC (CModeBase) rows 00739ee0 007420e0 0084b840 -> CB2 C_MODETAB_2. 008db460 008e1670 -> CB2 C_R4NAMES_08, not in my R2PLAIN kits.
- CB2 (filter tables, group OTHER), rows that stay mine: 0x0122FFCC CAnimFilterBase: 0041cce4 0041e6d3 00429a2f 00739df0 0073e0d0 0073e190 0073e9d0 00740540 00742930 00743120 00752640 00830dd0 008350d0 008619c0 008c36d0 008cc280 008e37c0 008e7040 0090f830 00970610; 0x01267568: 0073e8f0 007409c0 008d7c20 0090f830; 0x01267578: 0073e9d0 0073ea70. CAnimFilterOf2Groups.h from HEAD after C_MODETAB_2.
- When C_SIG_1 has LANDED tell CB2 (C_MODETAB_2 takes 008d8620 and 00741b60 from HEAD then).
- 21:25: C_SIG_1 step 6 had 4 STOP GONE -> 007026a0/007710d0 on shared headers with whole tables, thin rows 00702a30 00771120, VT_GONE.tsv, header CTCDegradableBase.h (claim asked); 55 rows, queued again (s1) after ct. ??_H copies cured in 00456f71 00457178 00457776 (scaffold before the size pragma). d1 enabled. ALWAYS look at KIT.step6.txt: PRECHECK_PASS does not contain it.
- C_CALLERNAMES_5: 00b33b50 00b38cc0 00b38d10 left to CB3 C_ENGCOMP_1 (also 00b33ae0 00b98b10). 00b33520 + hdr CEnginePrimitiveRenderer.h: cut again from HEAD after C_ENGCOMP_1 landed; readme_items mentions them -> edit.
- main 21:3x (owner): wrong class tables FIRST: CTORS_1, SIG_1, MAPCTOR_1, DEFTAB_1, rest of DEF, then OTHER (012944d4 first), AISTATE with CB3's tool. Name kits (SIG_3, CALLERNAMES_5 ..) wait (#w).

## 2026-12-24 22:00 (after the second compaction)
- queue7.sh reads r/queue.txt (C_SIG_1 build runs, then pre C_CTORS_1, pt+build C_MAPCTOR_1, pt+build C_DEFTAB_1, table tool run 1). tools/chain_hdr.sh books existing headers as `replace`.
- r/DEF_RENAMES.tsv = 180 wrong home names of DEF; r/defask.txt = 52 rows claimed by main; 0047200d needs copies_before.py on the new name (else C_COPYHOMES_1).
- in/C_DEFTAB_3 (hand rows done), C_DEFTAB_4, C_DEFTAB_5 (dt5hdr.py), C_DEFTAB_6 (r/dt6.py; trials with r/qk.sh KIT ROW, own folder qk/KIT, headers and changed units of the kit included).
- 0x006F5C10 and the tables 01261f7c 012625e4 01262874 belong to CB2. 012944d4 with 009551a0 009566c0 009568e0 00956960 are mine. 0x004EBE96 is a proven name (no descriptive line). Search the PDB files with strings before writing "in none".

## 22:25 UTC 24.12.
- main: finish C_SIG_1, C_CTORS_1, C_MAPCTOR_1, C_DEFTAB_1 first; NO new kits written until two of them are in their gate. All C_DEFTAB_6 claims granted (48 rows, 9 headers).
- C_SIG_1: step 6 stopped on 008e31a0 (table 0x01285900 lost). Cure: 008d8620 + 00741b60 = CB2's text of C_MODETAB_2 with new NCreatureMode_CModeDragonFireBeam.h and a switch in NCreatureMode_CModeDragonHover.h (hdr/, NEW, VT_GONE line). queue: `pt x`, `s1`. After LANDING tell CB2 (both rows and both headers from HEAD) and CB3.
- queue now: pre ct C_CTORS_1, C_SIG_1, C_MAPCTOR_1, C_DEFTAB_1, table tool run 1 (tt/run1.sh).
- C_DEFTAB_6: all trials SAME (00630350 cured with a local object as scaffold); comments cleaned (r/dt6c.py). ED2's texts for its rows are at HEAD already (E2_HOME_1, _4). No landed row names the old UAE spelling of the 20 wrapper slots (census cache, 22:21). CPersistContext.h (554 rows) with 00455f3c/fa0/fa8/fb4 and CSubDefClassBase.h (284 rows; its switch COPY_FORCEINLINE serves 16 rows, so it stays in C_DEFTAB_6): CPersistContext goes into a small kit of its own; measure equiv time first and tell main.
- 22:35: 00705fe0 00706e00 00709970 (C_CALLERNAMES_5) and 007ece60 (C_R2PLAIN_5) given to CB3 C_CTCTAB_3; texts r/out_cb3. C_CTORS_1 accepted, full gate running in wt_cb4_t (r/gate_ct.out). 0x01265BB0 row 0071e130 goes to CB3.
- 22:46: C_CTORS_1 GATES_PASS at e1b1e6835d (sha b630a77f), landing by main.
- 22:41: queue8.sh now; line type 'test x KIT' = r/pretest.sh. dt4.sh stopped, rerun later. C_CTORS_1 gate restarted, header assert pinned, new sha b630a77f.
- 22:50: C_CTORS_1 HELD (6b listed one outside copy that differs, 0x008B9190); that row joined (5 rows, header switch _TARGET_CTOR); queue: test, pt, ct before MAPCTOR. New sha to main after pre-check + eqt (r/ct.inc), then gate. NEVER git fetch (only main fetches). Before every sha: read "OUTSIDE COPIES THAT DIFFER" (first line of r/KIT.after.out), othernames.py KIT, eqt with incusers.py.
- 22:55 main: go on with the queue; order SIG_1 + CTORS_1, MAPCTOR_1, DEFTAB_1, table tool. Sha only with step 6 0 stopped, outside copies 0, header comparison clean (python3 $S/research/hdreq.py KIT = gate step 4b alone). SIG_1: tell main what 006ddae0 and 0077c3e0 show in the real step 6 (a wrong slot named by the kit is no pass). 00aee560 claimed. 004e06c3: C_DEL1_1 first, C_MAPCTOR_2 after it from HEAD. main tells CB2/CB3 when C_SIG_1 has landed.
- 22:58 main: 006ddae0 and 0077c3e0 stay open work in C_SIG_1 (README names tables + CB3's kit; real step 6 must say BETTER). pt.sh corrected (no '-' names). No interim reports.
- 23:0x: 00731bf0 (R2PLAIN_4), 00771030 007dd1c0 (R2PLAIN_3) given to CB3; texts r/out_cb3.
- 23:14: C_DEFTAB_6 header comparison: 5756 rows, 13.5 min at nice 19, 0 differ after pinning asserts of CPrizeScoreDef.h (24) and CCardPositionsDef.h (36).

Note from main, 23:2x UTC: the three UI definition tables in the last line of lanes/TABLES_BRIEF.md belong to C_DEFTAB_6.

## 23:33 UTC
- C_SIG_1: sha 84ae9654a59dd42a52c82e392d01af229ef05040 sent to main 23:31. Wait for main's word, then `(nohup setsid flock $L/G.lock bash $L/tools/gates_t.sh C_SIG_1 > $L/r/gate_X.out 2>&1 &)`. README edited after that sha (outside stage, sha unchanged). When LANDED: write to CB2 (C_MODETAB_2 waits for it; CB2 takes 008D8620 and the two DragonFireBeam/Hover headers out of that kit); main tells CB2/CB3 too.
- C_MODETAB_1 (CB2) is on origin/FullDecomp-C: C_SIG_5 waits now only for C_SIG_3 landed (header NCreatureMode_CModeSitFloor.h from HEAD).
- queue8 builds C_CTORS_1 (5 rows) since 23:27; then C_MAPCTOR_1, C_DEFTAB_1, tt/run1.sh.
0125871c is 25 slots, slot 25 = L"Prerequisites" at 01258780 (one reference by code): 006250b0 00625160 are whole at HEAD.
- 23:35 gate C_SIG_1 started (r/gate_X.out); queue holds at r/waitg.sh; after pass: GATED_AT + README, tell main (main stores and tells CB2/CB3).
- C_DEFTAB_6 also: 00431be0 00431dd0 00432e00 (new hdr NUISystem_CUIIconsDef.h, claims asked 23:40), 006301a0 (CUIDef.h, no header edit); drafts in in/C_DEFTAB_6/src, trial `r/qk.sh C_DEFTAB_6 00431be0 00431dd0 00432e00 006301a0` after the gate.
- table tool: tt/run1s.sh = sample of 5 (in queue), tt/run1.sh on hold.
- order: C_CTORS_1 (usedcopies on 008b9190 before its sha), C_MAPCTOR_1, C_DEFTAB_1, C_DEFTAB_6.
- main: claims 00431dd0 00432e00 + engine/NUISystem_CUIIconsDef.h granted (C_DEFTAB_6). README must say: 0x006250B0 and 0x00625160 were on the list by mistake (table 0x0125871C has 25 slots; slot 25 was the text L"Prerequisites" at 0x01258780). If step 6 expects 26 slots for 00630350: stop, send main its output, add no slot.
- main does not get a second hand-back: put news into the next SendMessage.
- 23:47 C_CTORS_1 (5 rows) sha 49a1144d686e8169a1b5dd9ca39229073a625c1b sent to main; gate on main's word. C_SIG_1 in the full gate (step 4, 23:45).
- 23:49 main accepted C_CTORS_1 (49a1144d); its gate waits behind C_SIG_1 on G.lock (gates_t.sh, r/gate_Y.out), same tree wt_cb4_t. No build or trial while both gates run and load > 16.
- C_DEFTAB_6: 55 rows now (dt6b.py writes the homes, names, rows); took 004d405a (from _3) and 00f344c0 (from C_R2PLAIN_2) because they hold its tables; new switch CSUBDEFCLASSBASE_CTOR_FORCEINLINE; C_CPERSIST_1 = the four CPersistContext rows with their headers; 4 CFireHeartPatternDef wrappers left out (no unit writes their table, 00f342b0). Trial: r/qkb.sh (like qk.sh, in wt_cb4), out r/d6t.out
- 00f25cb0 moved from _3 to C_DEFTAB_6 (slot 0 of CArenaWaveDef): 56 rows; second trial r/d6t2.out
- 23:57 C_SIG_1 GATES_PASS at 3f10b4bf42, told main (main stores, tells CB2/CB3). C_CTORS_1 gate running (r/gate_Y.out). C_DEFTAB_6 now 56 rows; C_ALLOC_1 lost 004e9c39 004ebdf1 007d26e0, C_R2PLAIN_5 lost 004e069f, _4 lost 004e069f (old texts in in/moved).
- main 00:0x: C_SIG_1 goes to A; main tells CB2/CB3 on landing. C_DEFTAB_6 closed at 56 rows (all claimed); later finds go on a list. No build while two gates run and load > 16 (CB3's C_CTCTAB_1 waits for the second gate slot).
- Row moves between own kits: 004d405a 00f25cb0 (_3 -> _6), 00f344c0 (C_R2PLAIN_2 -> _6), 004e9c39 004ebdf1 007d26e0 (C_ALLOC_1 -> _6), 004e069f (C_R2PLAIN_5, _4 -> _6), 00455f3c 00455fa0 00455fa8 00455fb4 (_6 -> C_CPERSIST_1).
- Hand-backs can reach CB3 in place of main: gate results and questions ALWAYS by SendMessage to main.
- 00:08 C_CTORS_1 GATES_PASS at 6ad24129ef, told main by SendMessage. Two of four are through; next C_MAPCTOR_1 (pt running, then build).
- C_DEFTAB_6: 55 rows; 00f344c0 left it after three forms (R2_BACK.tsv), all others SAME on trial. Next: prep.sh C_DEFTAB_6 (no build running), header comparison again (CSubDefClassBase.h unchanged since 23:14 text; NUISystem_CUIIconsDef.h new).
- recs2.py corrected 00:09: it left an old CATALOG_EDITS.tsv in in/KIT when the present names need no line (C_SIG_1's line of 17:37). pt.sh corrected: "$G" quoted (kits without VT_GONE.tsv gave false ST6 STOP).
- before each sha also: cd $S/wt_coord && python3 $S/research/catmod.py KIT (main).

## 2026-12-25 00:20
- C_SIG_1 LANDED (ff8506a19f). C_CTORS_1 gate passed, in A's queue.
- C_SIG_4: 008c8c30 008c8f70 008c91e0 gone to CB2's C_ACTION_2 (order of main), with them the homes 008c94d0 008c95b0 008c9620 (names; their only callers are those rows). Texts and names: in/moved/C_SIG_4_to_CB2. 008c94d0 and 008c95b0 stay rows of C_SIG_4 only for their call of 00857f30: cut again from HEAD after C_ACTION_2 landed. 008c9620 is out. Item 3 of the README ("34 constructors", "27 ... 0x008C9620") must be counted again.
- 00:3x C_CPERSIST_1 inputs complete (rows names NEW desc tests readme_items); trial `qk.sh C_CPERSIST_1` + prep.sh open. C_DEFTAB_6: prep.sh clean (55 claimed, headers claimed); notes for README: 007d26e0 calls 0x007D2670 by the form with the value argument (STLport resize(n, x)); 0042d9e0 AAE is right in the new object.
- CB2 took also 008c98e0; confirmed the six rows.
- 00:30 C_DEFTAB_2F: 76 rows now (dt2s0/dt2make rerun; readme_items.py in the kit). C_DEFTAB_4: Copy homes rewritten member by member over CDefClassBase::operator= (all SAME so far, r/d4a.out), Transfer homes from r/dt18gen.py + four by hand (trials r/d4b.out, r/d4c.out). Without a shared header still: 004de891 CSummonableCreatureDef, 004530bb CGuildMasterDef, 004def0f CTeleporterDef, 004dd9dd CSmokeGeneratorDef; header without decl: 004e0f1b CDrunkennessDef, 004d4110 CStockItemDef; 00452bb4 CCombatAbilityUseProjectileWeaponDef (members of CombatAbility).
