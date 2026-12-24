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
