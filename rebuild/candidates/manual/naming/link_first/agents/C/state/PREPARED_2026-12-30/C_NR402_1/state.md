# C_NR402_1 (lane 2), PREPARE started 2026-12-29T04:04:05Z; folders lanes/CB2/n/C_NR402_1, lanes/CB2/r/C_NR402_1
- 7 rows left the kit, done at HEAD by landed kits (prepared texts in R/dropped): 005b167f 005b16e8 005b172e (C_SHARED_3 gave them their real names), 0099af00 0099af10 0099af20 0099af70 (C_ONEFILE_2). 41 rows stay (in.txt).
- First trial of all rows (R/t1): 40 EQUAL + 0099bdb0 (rewritten since). Prepared texts before my edits: R/before.
- 0099b070 and 0099bdb0 written anew on fable_string.h (class CWideString, NullChar), no local class: both EQUAL. 0099bdb0 is the text of FableWin.exe lines 630-635 (by value, SetString of the part); needs the body of AllocStringData in sight, as in lib_wide_string.cpp.
- Next: 0065a28f 0065a686 (model 0065a5bb, new declaration switches in CTCVillage.h on top of C_NCURE_8's diff), 005be62c 005be3b1 (NInventory_CTCInventoryBase.h, CQuestCardDef.h), 005b3d7a (Leaf line is lost in the prepared text; local classes), 006e75c0 (local classes); then copychk, tests.
- 0065a28f, 0065a686 (work/village.py), 005be62c, 005be3b1 (work/prereq.py), 006e75c0: EQUAL on shared headers only, no local class left. 0065a28f needed `GetParentThing().GetPos()`.
  Next: 005b3d7a, comments, header diff on top of C_NCURE_8's, trial of all 41, copychk, tables, tests.
- 05:xx: all 41 EQUAL (tfin); copychk: used differing 0, one new unused copy (004618c9 -> 006da040; 6 forms tried, work/var_004618c9.py). 005b3d7a on shared headers too (two more small header switches). Header diffs in swarm/hdr/C_NR402_1 (3 files; they apply on top of C_NCURE_8's), OVERLAP.tsv lines written. HAND0.tsv written.
  Next: co.sh, tests (t/ -> gent.py -> et/, own objects) with controls, new_names, DESCRIPTIVE, lmod, chain, README.
# 29 Dec 05:10, first chain done, two groups of clashes cured, second chain in the queue
- Rows now 42 (009cc1d0 joined later as a thin row of 009ccef0; that file holds three functions): 00429cfb out (its right name clashes with USED speed copies in 005331a0 005ff190 0060c900 0060eeb0 0061b610 0061e6d0 00622a00; after C_WSCRIPT_1, C_NCURE_17, C_NCURE_18; text and test in R/dropped, line in BACK.tsv), 0099aed0 in as the host file.
- 0099b070 and 0099bdb0 are thin rows of 0099aed0 now (own files clash with five strong homes of that file); CATALOG_EDITS.tsv gives them /Gr. 27 landed rows include 0099aed0 and join at the build (joins.py): main has to claim 0099aed0 + 27. All 27 equal in the new object: R/exe.join.out.
- 009cd140 is a thin row of 009ccef0, which holds both functions.
- Tests: R/t -> gent.py -> R/et (40; 0099aed0 keeps HEAD's own-object test). Errors: mkctl.py -> ctl.txt -> ctl.sh.
- Unused copy 004618c9 -> 006da040: DIFFCOPY_REF.proposed.tsv, DIFFCOPY_OK.proposed.txt, emu/tree.py + tree.txt (291 runs, 0 differ, 104 of 104 mistakes found). Waits for main.
- swarm/state/C_NR402_1.work/again.sh runs: chain, oc.sh (outclash, newdef -> R/oc.out), all controls (R/ctl.out ends LAST_END). Logs before 04:59 are older than the texts of the five rows above.
# 29 Dec 05:31, PREPARE done, NEEDS MAIN (head 3b9c760818 / base 1017891cdf)
- chain.out 05:29:20: trial 42 equal, tests 42 rows 0 not PASS, copies 210 equal, 1 new unused differing (USED 0), header readers 288 rows 0 differ, access wrong 0, SD7 clashes 0. It ends CHAIN_STOP only for the one copy 004618c9 -> 006da040.
- ctl.out 05:27: 41 tests good, 235 errors, 235 caught. 0099aed0 keeps HEAD's own-object test, no controls run for it here.
- oc.out 05:23: outclash 0 (3 unused outside copies of 0059299d: 00626110 006d1e30 006d2bd0), newdef 0. lmod OK. exe.trial.out 42 of 42, retail.trial.out 42 EQUAL, selchange OK (3 to pick-any). calltgt thinflags alignchk flagline cateditdry newnames desccheck newspell clean.
- README text: rd.py, mkreadme.py, readme.txt.
## Main decides
1. Three header diffs in swarm/hdr/C_NR402_1 (declarations only, four switches, off by default).
2. The unused copy: DIFFCOPY_REF.proposed.tsv -> extra/C_NR402_1/DIFFCOPY_REF.tsv, DIFFCOPY_OK.proposed.txt -> DIFFCOPY_OK.txt.
3. Claim of 0099aed0 (C_ONEFILE_2, landed), its 27 thin rows (join at the build) and 009cc1d0.
4. The 3 unused outside copies of 0059299d (unused.ok).
## Not run
Build; pairhome, pairbind, twoname, eclose, prekit (need the pair files of rk1); usedcopies on built objects; gate.
- 06:3x to 07:xx, CURE: main 06:14 (unit of CArmourDef) and 06:27 (CRegion) done, 51 rows; last checks run (work/run5.sh).
# 29 Dec 08:1x, CURE done, NEEDS MAIN (51 rows; everything above this line about 41, 42 or 46 rows and about the unused copy is old)
- Checker's 11 faults: all true, all cured. Main's orders 04:24 to 07:48 done:
  - Four rows in: 00706640 005b406d 005b425b 005b43a2, shared headers only. 005b43a2: the two GetSubDef and the list base constructor are strong as at HEAD, no new strong copy.
  - Unused copy of 004618c9 CURED by the unit: 00458573 is the file, thin rows 004615fb 00461660 00461695 00461894 004618c9. DIFFCOPY proposals moved to R/dropped. In the unit the pragma stands BEFORE engine/CArmourDef.h: behind it Transfer has 8 other bytes (research unit3.cpp has the body in the .cpp, so it did not show there).
  - 004585a1 (landed, includes 00458573) joins at the build; equal to Fable.exe in the new object. Main has to claim it.
  - Strong to pick-any: 004615fb (inline member; HOME_CHANGE.tsv, MAY_WANTED.tsv), 00461660 00461894 004618c9 0059299d 00cd2410 (templates).
  - CRegion: 0057f564 005ba723 005d81b9 use engine/CRegion.h (needs FABLE_RETAIL_DEF_CLASS_BASE before it, without it cl hangs), no local class; equal.
  - 07:48, 005b3d7a: its pick-any copy of GetSubDef<CHeroSuitDef> has 162 bytes and is equal to the home 005935c4 (literal "CHeroSuitDef", calls 0099ebf0 0099eae0 009ada10). At HEAD it differed (24 bytes); machine 2 saw that text.
  - Three unused copies of 0059299d in 00626110 006d1e30 006d2bd0: emulator 291 runs each, 0 differ; mistakes found 126 of 128, 481 of 496, 481 of 496; the others are changes without effect (README on top). R/emu/tree3.py. The older emu/tree.py kept memory between runs, so its "104 of 104" is not to be quoted.
- Checks on the final texts: chain.out CHAIN_DONE 08:0x (51 equal, 51 tests PASS, copies 308 equal, 0 new differing, header readers 329 rows 0 differ, access 0, SD7 0); exe.trial.out 51 of 51, retail.trial.out 51 EQUAL, exe.join.out 28 of 28 (joining rows); ctl.out 50 tests good, 329 errors, 329 caught; outclash 0, newdef 0, calltgt 0 new, lmod OK, localdefs: 24 without a header, 0 with one.
- Header diffs: swarm/hdr/C_NR402_1 (4 files), all four accepted by main (06:11, 07:04). They apply on HEAD 28a18b02d6; the first two also on top of C_NCURE_8's.
- The first chain of 07:34 stopped at "tests has no line": another process had cleaned rebuild/tests out of wt_cb2_h while the tests ran. The repeat is good.
## Main decides
1. Switches whose header text says "scaffolding, not retail": CVECTORMAP_LOWERBOUND_SPEED_OWNER (added to 005b3d7a 005b406d 005b425b 0065a28f 0065a686, at HEAD already in 005b43a2) and STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27 (added to 009ccef0); with them CTHREADEDFILE_ULONG_OVERFLOW_PASS30 and QUICK_MENU_PAIR_ALLOCATE_PASS27 in 009ccef0. They serve copies only, own bytes are the same without them. Measurements in the README table. Proposal: keep.
2. Claim of 004585a1 (0099aed0, its 27 rows and 009cc1d0 are claimed).
## Not run
Build, gate; pairhome, pairbind, twoname, eclose, prekit, usedcopies on built objects; controls for HEAD's own test of 0099aed0.
# 29 Dec 10:3x, ADDITION done: CWideString::NullChar 0x0129A8E0 is defined in the file of 0099aed0 (53 rows now; "51 rows", "27 rows join" and "329 errors" above are old: 25 of the 27 join at the build, 0099af00 0099af10 are rows of the kit)
- e/0099aed0.cpp: definition right after NullString; head comment corrected. Order: FableWin.exe has L"" of NullString at +0 and NullChar at +4 of the object's .rdata; VC7.1 gives that only with NullString first (work/nullchar_pdb.py, work/nc).
- Object: external, .rdata, 2 bytes 00 00, no COMDAT; Fable.exe the same. 97 functions of the object unchanged.
- exe.py 53/53 and 28/28 joining rows, retail.sh the same; chain.out CHAIN_DONE 10:31; ctl.out 52 good, 338/338; newdef 0, outclash 0, selfdef 0 strong beside another definer.
- 0099af00 0099af10: tests compared with their own NullChar and failed; in the kit with unchanged text and corrected tests. t/0099b070 t/0099bdb0: stand-in out.
- New extra/C_NR402_1/DATUM_WITNESSES.tsv: hash of row 0122a550 (its included file changed). Changes with any further edit of e/0099aed0.cpp.
- Left: comment at fable_string.h 675 (header not changed by the kit); unused stand-in in the other landed tests of the file.
- 19:09 (lane 2) Guards: the new `#pragma optimize` lines of 005be3b1 and 005be62c stand between #ifdef _MSC_VER and #endif (main 19:07). Both objects the same (sections and symbols). ahead2.sh: includers and joins stop on 26 rows built from texts of the kit (004585a1 of 00458573, 25 of 0099aed0): they have to be in in.txt before the build. Before: kitwork/guards_before/.

== lane 2, 21:50: 79 rows (26 joined), prepared, WAITS FOR MAIN: prekit.ok (r/C_NR402_1/prekit.ok.proposed.txt, 4 lines)
- Two old header copies cured (CTCVillage.h, CTCInventoryClothing.h). Chain: trial 79 equal, tests 79 PASS, header proof 0 outside, reader 0 clashes. exe.py 79, retail.sh 79. ahead.sh, ahead2.sh 0 stops.
- 004585a1 has a test on its own object now; the other 25 joined rows link the object with the test of HEAD. Controls 339, all caught.
- The four prekit lines: 0047b5c0 005661c0 005f80a1 00493617 (outside, text of HEAD) call the home 0099b720 by stand-in names, bound by the census as at HEAD. 0099b720 joined only because its file is the one of 0099aed0; its name does not change.
