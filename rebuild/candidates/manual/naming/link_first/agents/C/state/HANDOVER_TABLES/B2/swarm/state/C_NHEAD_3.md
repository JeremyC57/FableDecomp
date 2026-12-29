# C_NHEAD_3 (lane 3), 29 December 16:33: BUILT on head 232616bbcf, all closing checks run, ticket given back
L=$S/lanes/CB3
- Stage sha c557f5ab90b9fbf33d35adc3843f388d99ad5b35, 202 files (88 sources, 88 tests, 26 headers), 88 rows. Do not touch until it has landed: codex_review/kits/C_NHEAD_3, $L/b/C_NHEAD_3, $L/runb_C_NHEAD_3, $L/nh3/bo.
- New against the accepted 86 rows: 00c16900 (option C, coordinator 15:41, plus a head comment) and 01211d52 with their tests. The other 86 sources, tests and the 26 headers are letter for letter those accepted; the builder adds a // Flags: line to 01212b26 01213540 01214558 0121456a 01216430, as in build 3.
- Tables: nh3/join169.py (from nh3/in_86); nh3/ns2 = input of C_NSOUND_2 as it stood at 15:33. The accepted form of C_NSOUND_2 for 00c16900 is not in the kit (nh3/v16900/accepted): with it 00c16800 would gain a spelling and the pairs to 00c16800 / 00c16820 break.
- EXPECTED_MOVES.tsv 41 lines = 41 measured (pre-check). Against the 34: 00c20340 is agree_descriptive; new 01211d52 standin -> agree_unverified; the builder's own six 00be5bb0 00bf62e0 00c29b30 00c29c30 013bab40 0143b8e0 (in build 3 too). 00c29af0 taken out by nh3/line6.sh. 00c16900 does not move (second binding of 00c48770).
- README: nh3/rd88.py from nh3/README.86.md; only GATEDSHA open.
- stagecheck.sh (end of fin6) prints COPIES DIFFERENT, NEW 4 for 00c28a80 and 012134d1: it reads CompilerFlags of CATALOG_EDITS but not Compiler, and compiles in wt_coord of 27 December. On the built objects these copies are EQUAL (sh2/ub_C_NHEAD_3.out, 202 of 202).
- fin6's own calltgt line says NEW 24, because it is called without the kit's names; with them NEW 6, all 00c29480 (nh3/calltgt_built.out).
- Logs: sh2/buildnh3.out, C_NHEAD_3.preb.txt, .pb.log, sh2/fin_C_NHEAD_3.log, sh2/close_C_NHEAD_3.out, nh3/finish.log, nh3/kitcheck.out; readaid state/C_NHEAD_3.readaid.txt.
- Next: main reads, gate. C_NSOUND_2 goes directly after this kit.
- Below: the state before.
# C_NHEAD_3 (lane 3), 29 December 15:40, step BUILD on head 232616bbcf: 86 of 86 rows built, STOPPED in the pre-check at step 8 (tracker). Waits for main and the coordinator; ticket given back
L=$S/lanes/CB3
- Refresh: no source, test or header of the kit changed 4c8d6bf941..232616bbcf (111 BASE hashes); the 26 accepted diffs laid on the head give in/hdr letter for letter; tables.py gives the same tables. Trial objects anew: 86 PASS, 6b 0 clashes, calltgt NEW 6 (same callee 00c29480), Fable.exe 86 EQUAL; other readers nh3/off6.log 2,915 rows, 0 differ.
- Build line: sh2/afternh3.sh (nh3/line6.sh). Builds 1 and 2 stopped at names without a map line; cured in in/C_NHEAD_3/hand_fix.py, 9 lines more in HAND.tsv (HAND before: nh3/HAND.old). No source, test, header or README text changed.
- Build 3 (b/C_NHEAD_3, codex_review/kits/C_NHEAD_3): 86 rows proven, 0 left; step 6, pk5 0 findings, kit_tests 86 PASS, 6b / 4c / 4d rc 0. Built objects flat in nh3/bo; exekit.sh: exe.py 86, retail.sh 86 EQUAL, rc 0, stage e9011ecdac87e58324521d736ace2983222e0dae (NOT final; output nh3/exe_built.txt).
- STOP: C_NHEAD_3.preb.txt, step 8. Two causes:
  1. EXPECTED_ADD.tsv was made by tables.py from naming/status/NAMES.tsv, which is older than the head. Right lines: nh3/EXPECTED_ADD.proposed.tsv (34, from the pre-check's own base.json / after.json). Also the builder's own line `00c29af0 agree_descriptive agree_std` in EXPECTED_MOVES.tsv is wrong (stays agree_descriptive, has a descriptive_names line) and must go. Not applied: only the coordinator changes that list.
  2. `addresses that gain a spelling outside EXPECTED_MOVES: 1 00c16900` (2 -> 3 spellings, status split_unknown both). land_check.sh fails on it, and NO EXPECTED_MOVES line can pass it (equal statuses are only for 0 -> 1 spellings). With cause 1 mended this is the only line left (recomputed from base.json / after.json).
- Proposal for 2: 00c16900 and its unwind row 01211d52 join this kit with the name ??0PKCWideString@@QAE@ABV0@@Z. The prepared text of C_NSOUND_2 for 00c16900 (lanes/CD2/in/C_NSOUND_2) needs its libpk/PKCWideString.h; not tried. Or 00c47f10 keeps HEAD's name for this callee until C_NSOUND_2.
- Not run (they come after the pre-check): preb steps 3d, 4, 6b, 7b; fin6.sh; close.sh; readaid.py. README is the accepted text, still with trial figures; to change at the end: 39 addresses move -> 40, the built objects, @ACCESS@.
- namepairs.py: FITTED_AT_HEAD 00c16900 (README names it), other_at_HEAD 00c48860; twicebody.py 0; volat.py 0 and 0. Selection: 00c2aab0 strong -> pick-any (deleting destructor, NOT STATED in post.log): say it in the README.
- Next: answer of the coordinator; then tables (rm nothing), ticket lane3, sh2/afternh3.sh again (build about 25 minutes), fin6, close.sh, readaid, exekit.
- Below: the state before.
# C_NHEAD_3 (lane 3): last open point settled, 86 rows. Waits for main's look at two header diffs, then for the order to build. Head 4c8d6bf941. 29 December 08:25
S=SCRATCH ; L=$S/lanes/CB3
- Input `$L/in/C_NHEAD_3`: 86 src, 86 tests (all on the row's own object), 26 headers (25 changed, 1 new; HDRPATH.tsv), all tables, SELF_ADD.tsv (Unwind@ marks of 01214558 0121456a), hand_fix.py. README `$L/sh2/README_C_NHEAD_3.md`; open marks BASESHA, GATEDSHA, @ACCESS@ and the figures of the built objects.
- New since 07:04: rows 00c47f10 01215910 01215918 01215920 0121592b. 00c628a0 is CPKDecompressedStream::GetLength (home, header, its one caller). m_distanceRange of CResourceWorld behind FABLE_RETAIL_CRESOURCEWORLD_DISTANCE_RANGE, used by 00c36210.
- How the input is made: as before (`nh3/pkc.py`, `nh3/hdr2.py`, `nh3/cure.py`), then `nh3/names7.py` ONCE, `nh3/mkrun.py` (tests of the five new rows); `nh3/mkin.py; nh3/tables.py`; `nh3/all8.sh` (objects, HAND.tsv with hand_fix.py, tests, all checks, retail and exe). README: `bash nh3/rd.sh`. `nh3/old7` = everything as it stood at 07:04.
- Header diffs: `$S/swarm/hdr/C_NHEAD_3/` (26). To read: CResourceLists.h (new), CPKDecompressedStream.h (one line: GetLength). The other 24 are unchanged since the coordinator's yes of 07:04.
- For the build: nh3/line6.sh in place of sh2/line6.sh; it calls nh3/chain_hdr.sh, nh3/aphdr.py, nh3/catcommit.py. None of them has run. After the build the kit's SELF_SYMBOLS.tsv must hold the two Unwind@ lines.
## Results (trial objects of 07:42 to 08:23)
- Fable.exe alone: nh3/retail.tsv 86 of 86 EQUAL (copiesonly.py --retail --self), nh3/exe.txt 86 of 86 equal (swarm/tool/exe.py with names_exe.tsv, hand_exe.tsv, SELF_ADD.tsv).
- Copies: nh3/ut_n.out 200 of 200 EQUAL, 162 used. ??0SOpenArgs in 00c47f10 has no home by name (as at HEAD); its 59 bytes and its call are those of 00c48770.
- sh2/n3/*.out: vtpre 86 OK; uckpre no NEWDIFF; d1/pt_C_NHEAD_3.log 86 PASS, all need the own object; clash 0 new, 1 HEAD pair; lm 0 new; hdrpol 0; sel 0 change of 259; 6b 0 clashes, 1 HEAD debt; calltgt NEW 6 = one callee 00c29480 (C_NTEXT_5), as before.
- Headers: nh3/off5.log: 2,915 rows outside the kit, 0 with another text (sources and tests).
- Errors: ctl.log rtD.log ctl2.log ctl3.log rtE.log rtE2.log rtF.log rtG.log rtH.log (the last run of a row counts): 901 in 86 rows, 873 noticed, no row with 0. rtU.log: one error in each unwind function of 00c47f10, all noticed.
- Pool: nh3/pool2.txt, unchanged. Local classes: 198 at HEAD, 14 now (11 of them in 00c47f10; nh3/locals_head.txt, locals_new.txt).
## LATER_ROWS
- libpk/PKCHandleBasedMemoryPool.h: 1,048 readers without the switch.
- libpk/IAudioStream.h, GetState to GetChannels: nh3/audio_rows.tsv (row, why, kit), nh3/audio.log. Not done: C_NSOUND_2, C_NSOUND_3 and C_NMIX_17 hold rows of it.
- libpk/CResourceLists.h m_44: 00c364a0 and 00c361f0 still use the old name; then the switch goes.
## Order with other kits (OVERLAPS.tsv)
- CLandscapeBackgroundTreeNode.h: this kit, then C_NHEAD_1. 00c37840 and its test: this kit, then C_NMIX_21 (left there: CSoundEventManager). CSalPlatform.h stands on C_NMIX_1's text, which is in the head.
- 00c47f10 with its test and four unwind rows: this kit, then C_NSOUND_2 (OVERLAPS.tsv, a line in yes/C_NSOUND_2.txt).
## Left out
- 00c2d0c0 (BACK.tsv).
## Next
1. main and the coordinator read the two diffs. 2. Order to build: line with nh3/line6.sh, then the figures of the built objects, retail.tsv + exe.txt into the kit's logs (all logs the README names stand in nh3 and sh2/n3). Deleted: nv/vtp/C_NHEAD_3/t, nv/off_NHEAD3, nv/audio_NHEAD3.
