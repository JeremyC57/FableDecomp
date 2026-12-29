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
