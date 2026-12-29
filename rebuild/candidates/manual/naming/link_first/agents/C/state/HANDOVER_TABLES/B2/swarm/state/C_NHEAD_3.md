# C_NHEAD_3 (lane 3): PREPARED, waits for main's look at the header diffs, then for the build. Head 4c8d6bf941. 29 December 06:10
S=SCRATCH ; L=$S/lanes/CB3
- Input `$L/in/C_NHEAD_3`: 76 src, 76 tests, 17 headers (HDRPATH.tsv = their paths; 16 changed, 1 new), all tables, hand_fix.py. README `$L/sh2/README_C_NHEAD_3.md`; open marks BASESHA, GATEDSHA, @ACCESS@ and the figures of the built objects.
- The input is MADE: edit `$L/nh3/src`, `nh3/inc`, `nh3/tests.py`, `nh3/handtests`, then `python3 nh3/mkin.py; nh3/tables.py; nh3/mkt.py` (tables, tests), README from `nh3/README.in` by `nh3/readme.py`.
- Header diffs: `$S/swarm/hdr/C_NHEAD_3/` (17). Only libpk/PKCHandleBasedMemoryPool.h changes outside switches.
- KIT COPIES of lane tools, because lane 3's scripts know only headers in engine/ and no `Compiler` edit of the catalog: nh3/vtpre.sh, nh3/pt2.sh, nh3/chkkit.sh, nh3/catcommit.py, nh3/hdrcmp.py + off2.sh + objcmp2.py. For the build: nh3/line6.sh, nh3/chain_hdr.sh, nh3/aphdr.py (headers in libpk/ and candidates/, Compiler lines), NEVER RUN yet; the build script must call nh3/line6.sh in place of sh2/line6.sh.
## Results (all at the head above, on trial objects)
- nh3/chkkit.sh C_NHEAD_3 sh2/n3 nohdr: vtpre 76 OK; uckpre no NEWDIFF; tests d1/pt_C_NHEAD_3.log 76 PASS, all need the own object; newdef 0 clashes, testinc 0, lm 0 new, hdrpol 0, sel 0 change, 6b 0 clashes / 1 HEAD debt; calltgt NEW 6 = one callee, 0x00C29480 (home named by C_NTEXT_5), bytes equal; callers "to look at 6": 4 lines read, names right (00c20cb0, 00c21a50 get it through the shared header; the two "00c3f5a0" calls stand behind that function in code without a row), 00c2a460 waits for C_NMIX_21.
- Fable.exe alone: nh3/retail.tsv 74 EQUAL; 01214558 0121456a say DIFFERS only because self_symbols.tsv does not mark them as Unwind@ (nh3/funclet.py, nh3/retail_funclets.txt: equal).
- copiesonly: nh3/copiesonly.tsv (42 NAME_ONLY, 34 TEST_NEEDED; every row has an own-object test, so no MODEL_TESTS.tsv).
- hp.log: headpairs rc 0 (1 pair). Errors: nh3/ctl.log, rtD.log, ctl2.log, ctl3.log (the last run of a row counts; 808, noticed 782). Readers of the headers: nh3/off3.log (off2.log: the same without CPtrArray.h).
- Copies: nh3/ut_n.out, ut_h.out.
## Order with other kits (OVERLAPS.tsv)
- CLandscapeBackgroundTreeNode.h: this kit, then C_NHEAD_1. Source and test of 00c37840: this kit, then C_NMIX_21. CSalPlatform.h stands on C_NMIX_1's text, which is in the head.
## Left out
- 00c2d0c0 (BACK.tsv).
## Next
1. main (and the coordinator) read the diffs; answer into swarm/yes/C_NHEAD_3.txt. 2. The order to build: line with nh3/line6.sh, then the figures of the built objects, retail.tsv + retail_funclets.txt + exe.txt into the kit's logs. Deleted: nv/vtp/C_NHEAD_3/t (nh3/vtpre.sh makes it again), nv/off_NHEAD3.
