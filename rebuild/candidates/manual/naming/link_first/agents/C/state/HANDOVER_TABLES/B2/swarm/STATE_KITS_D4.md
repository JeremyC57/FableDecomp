# Kits of lane 4 as builder D4 leaves them (28 Dec 2026). How to do the steps: HOWTO_D4.md. L = lanes/CD2
| Kit | Folder of the drafts | Done | Open | Headers and conditions | Next command |
|---|---|---|---|---|---|
| C_SALOUTKS_2, C_SHARED_2A, C_LASTTABLES_2, C_ACTIONDTOR_1 | - | landed | - | - | delete the work folders (see below) |
| C_SHARED_3 | gone (`readme_shared3.md` stays) | stage sha 37de71de02f6289dcfe61d3b07bc0afbd72ee080, landed; main deleted its work folders | - | - | none |
| C_NSOUND_1 | `n1/`, `readme_nsound1.md` | stage sha f775cec635954fbef4ccd219a324f150734ea434, base afc43a4078, 214 rows; pre-check and all closing checks clean; handed to main | reading by main and C, full gate | no header in the kit. Decision a) of C: a names-only row keeps its respelled test; 157 of 201 tests hold a copy, listed in MODEL_TESTS.tsv | none; do not touch the kit folder |
| C_NSOUND_2 | `n2/`, `readme_nsound2.md` | 56 rows EQUAL, also against the head a682da34d1; 56 new tests PASS on their own objects; 181 of 205 deliberate errors caught, the other 24 named in the README; 0 gained copies; 0 new wrong call targets; readers checked: 88 rows outside read another text, 11 change names, none changes code | not built; 6b (`tools/kitchk.sh C_NSOUND_2 n2`: the kit HAS headers, `n2/short.sh` still names kitchk0.sh) and vt6 with the kit's own binding (`W=$L/n2/vw`) not run; README tokens UNWINDLINE, STEP6, STEPS, TESTLINE, PREBASE, NONAMELINE, NEQOLD; `n2/build1.sh` still names the base afc43a4078 | headers accepted by C and main; the six points below | `bash n2/remake.sh; python3 n2/gent.py` then HOWTO steps 6, 10 to 15 |
| C_NSOUND_3 | `n3/` (`edit1.py`, `edit2.py`, `gent.py`, `names6.py`, `remake.sh`, `re.sh ROWS`), diffs of the headers in `d4/hh/diff` | hand work of all rows; 54 rows EQUAL; 48 differ from HEAD in names only; own-object tests for 00c0a6b0 00c10dd0 00c17740 00c2d2d0 00c88870 00c2d7b0 00c2d8e0 PASS, all deliberate errors caught but the start value of the exception state (00c10dd0, 00c17740) | see below | seven header texts go to main with this hand-back, not read yet | `bash n3/remake.sh`, then HOWTO steps 6 to 10 |
| C_NCURE_21 (lane 3) | `lt/w/bf414.cpp`, `lt/v/w_a.cpp` | better texts of 005bf414 and 005c30d3, line in BACK.tsv | to be taken by the builder of that kit | - | - |
| C_WSCRIPT_3 | `lt/w/t4ed.cpp` | 005bf4ed whole on the shared headers, 105 bytes equal | the rest of the kit not begun | - | stage.sh |
| C_GETSUBDEF_2 | `lanes/CB3` (D1) | not begun here | stands on C_GETSUBDEF_1 | - | stage.sh |
| C_NCURE_17, C_WSCRIPT_5 | - | not begun | C_NCURE_17 starts from the texts of C_GETSUBDEF_1 (34 rows). Still wrong there: 006aebf0 calls CRegionDef +0x70 ProtectedTown, right is PreventHeroWeaponUse. Same care in C_WSCRIPT_5 for 00664ba0 006de8c0 0071da70 0072f170 008af850. 0053e880 belongs to C_NCURE_17; 006b1a20 006b1d30 007f53b0 leave C_NCURE_7 | - | stage.sh |

## Order of the three sound kits
- C_NSOUND_2 has 5 rows in common with C_NSOUND_1 (00c169d0 00c16b10 00c48640 00c48860 00c48e00), and 3 more of C_NSOUND_1 run along in it (00c15b90 00c15cd0 00c161a0). C_NSOUND_3 has 23 in common with C_NSOUND_1 and 00c2d5e0 with C_NSOUND_2. The drafts of the later kit already hold the changes of the earlier one.
- Main said to build C_NSOUND_2 on the present head. Its FILES.tsv would then hold the head's sha of those 5 rows from BEFORE C_NSOUND_1 lands, and the gate would call it STALE afterwards. Either build it after C_NSOUND_1 has landed, or let it land first. Main moves the lane to the newest head after C_NSOUND_1; the five rows stay the question until that kit has landed.

## C_NSOUND_2: the points of C and main
1. README proves that the worker is a member of the thread class, not its base: done.
2. The 88 rows that read another text of CFader.h / CInstance.h run along in the kit: table in the README, list `n2/r88.txt`. `--headers` must take them in by itself; if it does not, put the change behind a switch and tell main. 00c3a7d0 also stands in C_NTEXT_10, 29 of them in C_NTEXT_5.
3. `#ifndef` / `#error` for FABLE_RETAIL_PKCBUFFEREDREADERPARAMS_DEFAULT_CTOR: done.
4. The forced copy constructor of 00c48e00 measured: 288 bytes forced (equal), 228 plain inline, 228 without: in the row, the header and the README.
5. README says that the reference of RequestOpen is a reading, not a proof: done.
6. Empty #ifdef pair out, pin_asserts 0, comment column of CInstance.h: done.

## C_NSOUND_3: open
- Tests: 16 stand in `n3/tests`. Seven in `n3/gent.py` link the object of their row (00c0a6b0 00c10dd0 00c17740 00c2d2d0 00c2d7b0 00c2d8e0 00c88870), so do 00c2d900 and 00c2d910; all PASS. 00c12880 includes the source: PASS alone. Six hold a copy of the function (00c094a0 00c1b470 00c1bd80 00c351b0 00c35770 00c88780): they pass alone, cannot link the object, and their rows change in names only: MODEL_TESTS.tsv. For 00c17640 the landed test includes the source; it was not run with the new text. The landed tests of the rows without a prepared one were not run.
- CATALOG_EDITS.tsv: 00c0a6b0 gets `/EHsc`. It is a thin row of 00c094a0 now.
- In `d4/trymy.py` 00c0a6b0 shows 3 differing used copies: compiled with the old flag. Proof still to come from stagecheck_kit.sh after the build.
- 00c120a0 (a row of C_NSOUND_1) calls 00c20840: with the header of this kit the call gets the const name; the row has to join.
- Look at the Leaf lines before the build (HOWTO, first trap).
- 72 thin rows (unwind rows) join unedited because their hosts change; 01211e45 too.
- The kits' other headers in `n3/hdr` (CASyncDecoder, CFader, CInstance, PKC*) are those of C_NSOUND_2, CAudioResources.h is HEAD's: they must leave the folder once C_NSOUND_2 has landed.
- The headers drop CBankDataOwner, CProcessor_00c09110, CSBAgents (that of CSoundSystemOwner.h) and CSBDefaultAgents, and AgentCount becomes FileManager. All sources that use them are in the kit. Not looked at yet: 11 landed tests of unwind rows (01210bae 01210bb6 01210bbe 01210bc9 01210bd4 01210bdc 01210be7 01210bf2 01210bfd 01210c08 01210c13) and the test of 00c09110 still use the old names; run them with the new header, respell what breaks.
- The comment in lines 17 and 18 of 00c09380 still names CProcessor_00c09110 as the class of the loader; it is PKCFileManager now.
- The header diffs stand in `swarm/hdr/C_NSOUND_3`. Three change text without a new switch: CSoundSystemOwner.h, PKCAutoFile.h and one declaration in CSoundEventGroup.h. The readers were not compared yet.
- `ord/read/FAULTS.tsv` and the swarm's checks of 28 Dec (signatures against the PDB sets, SUPPLIER.tsv) were not gone through with the final texts.
- README, chkall, readers, 6b, vt6: nothing done.

## Cleaned at 21:32 (main's word; all three kits landed)
Gone: runb_ and b/KIT/_work of C_SHARED_2A, C_LASTTABLES_2, C_ACTIONDTOR_1, and the lanes s2, ad, lt but for `lt/w` and `lt/v` (paths in BACK.tsv). The script templates of lt stand in `d4/ltpl`; mklane.sh reads them there. `s3/cc2.sh` and `d4/sites.py` name s2 and do not run any more.
