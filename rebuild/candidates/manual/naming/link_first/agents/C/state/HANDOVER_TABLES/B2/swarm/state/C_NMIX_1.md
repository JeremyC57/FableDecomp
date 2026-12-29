# C_NMIX_1 (lane 3): PREPARED, ready to build. Head 6abb1be221954b3a4f2ce29c94e511db3499b611
S=SCRATCH ; L=$S/lanes/CB3
- Input `$L/in/C_NMIX_1`: 57 src, 57 tests, 3 headers (text as accepted; diffs in swarm/hdr/C_NMIX_1), all tables. README `$L/sh2/README_C_NMIX_1.md`; open marks @BUILT@ (figures of the built objects, by hand), @ACCESS@ and BASESHA (the line fills them).
- Do NOT run nm1/gen.py rows.py more.py plat.py four.py com.py again: the sources were edited since. nm1/tables.py (tables, BASE.tsv) and nm1/gtests.py (12 g_pSal tests, 15 of CreateRenderer) may run again; the other 30 tests: hn/tests8.py through hn/mkt.py.
## Results (all at the head above)
- chkkit: sh2/m2 (own bytes 49 EQ in leaf.out; the 8 funclets show DIFF there because leaf.py compares the parent: they are proved in nm1/funct.log). uckpre no NEWDIFF, calltgt NEW 0, lm 0, sel 0 change, 6b 0 clashes / 3 HEAD debt, off.out 119 readers 0 differ, includers 0.
- vtpre says STOP for 00c70120 1d0 a30 b00 bb0 1400: the two tables have no RTTI and are bound only by the kit's own lines. With these lines in the table, as in the gate: nm1/vtk.out, 57 GATE2 OK, stopping 0 (nm1/vtk.sh; needs nothing of nv/.../t).
- slots.out LOOK lines: that script takes neighbouring tables without RTTI as one table; no wrong slot in it.
- Tests d1/pt_C_NMIX_1.log 57 PASS, all need the own object. Errors: nm1/rt_00*.log, rt_z1..z3.log (1102, noticed 1082, the 20 explained in the README), nm1/funct.log. Numbers: nm1/reals.py. Used copies: nm1/uc_h.out, uc_n.out.
- 3 pairs in chk (00c6cc60 v 00c6cc10 cb80 caf0, HEAD has them): headpairs rc 0 (nm1/hp.log).
- Deleted to save room: nv/vtp/C_NMIX_1/t (headers for nm1/rt.sh; vtpre.sh makes it again).
## Next (FINISH)
1. ticket lane3; if PIN is another head: `flock -s $S/lanes/head3.lock bash $L/nm1/again.sh` first (all checks again).
2. `nohup setsid bash $L/sh2/afternm1.sh` (buildnm1.out, fin_C_NMIX_1.log, finnm1.done).
3. After the build copy sh2/hp_C_NMIX_1/HEAD_PAIRS.tsv and CONTROL.txt (as HEAD_PAIRS_CONTROL.txt) into the kit's logs/; fill @BUILT@; read KIT.pk5.txt; close.sh.

## CURE and FINISH (29 December, 00:12)
- Checker's points 1 to 9 cured or named (README; line 10 of 00c6e410 00c6f990 00c6eef0 00c6fe10; line 4 of ten SSE2 class rows; "(no row)" out of six tests 00c6fe10 00c6e410 00c6de60 00c6eef0 00c6dea0 00c6f990: do not run gtests.py again). 14 rows compiled again: EQUAL (C_NMIX_1.chk/go2.log); tests pt14.log, pt6.log PASS.
- Ticket lane3 taken, base 6abb1be221, build by sh2/afternm1.sh running. Then: @BUILT@, HEAD_PAIRS logs, retail.tsv, close, readaid, BUILT.tsv, ticket back.
- Build 1 (00:11 to 00:21) stopped, 12 rows not proven: ten `// Flags:` lines carried words behind the flag (the build tool wants the flags only); 00c70a30 and 00c71400 fell with their parents. Cured in the sources (the reason for /Ob1 stands in the Retail line now), own bytes EQUAL (C_NMIX_1.chk/go3.log). Build 2 started 00:23.
- Build 2: 57 of 57 proven, chain good, pre-check stopped at the tracker (23 moves, 2 forecast). in/C_NMIX_1/EXPECTED_ADD.tsv written from DESCRIPTIVE.tsv, HEAD's status and TABLE_CHANGES.tsv (= the 23 measured); told in the README on top and to be told to main. Build 3 started 00:41.
- **BUILT (build 3, 00:37 to 00:57). Stage sha 21af457225b8071101b3d00ad8b5f973ce0413d1, 117 files, 57 rows, base 6abb1be221.** After the build: two dead stand-in lines and their function out of the tests of 00c54f30 and 00c5c360 (altstage 0 now), swapped with hn/swaptests.py; kit_tests.log made again, 57 PASS. Kit logs: retail.tsv (57 EQUAL), HEAD_PAIRS.tsv, HEAD_PAIRS_CONTROL.txt, COPIES_DELETING_DTOR.txt. close: sh2/close_C_NMIX_1.out. readaid: swarm/state/C_NMIX_1.readaid.txt.
- Do not touch the kit folder, lanes/CB3/b/C_NMIX_1, runb_C_NMIX_1 until it has landed. Next: main reads, gate.
- For a later kit: SDK names MixFadeIn/MixFadeOut/Mix for the gain mixers of 00c6e410 00c6eef0 00c6f990 00c6fe10; 00c6fc80 is the SDK's mmxMixFadeUnaligned and 0x00C6FD60 its mmxMixFade (C_NMIX_1.chk/sdkdis.py).
