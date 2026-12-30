# C_NCURE_14 (with the 46 rows of C_NCURE_15)
folder: /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1/v12/nc14 (envr.sh first; private tree kt/, tools t/). 132 rows in all.lst; 00be3110 and 00f36a30 are out (landed).
1. Trial of the staged texts (go0.out, chk0.out): own bytes 132 equal. No shared header changed.
2. Own-object tests: fam1.py, fam2.py, .. write the short forms w/t/ROW.cpp; at1.sh ROW.. makes test/ROW.cpp (mkt.py) and runs it against obj/ROW.obj. names.tsv = own decorated names. tn.lst = the 105 rows that need one.
   27 rows are copies only (co.tsv) and keep HEAD's test (MODEL_TESTS.tsv).
3. hdrtry.py (w/hdrtry.out, end word HTEND): tries of the shared headers for the local classes; good texts in var/h/ROW.cpp.
OPEN: unused copies 00c754a0 and 00d347b0; NAMES lines for CrimeText; names of 00c94490, 01215220 in exe.py; tests; controls; steering; pretrial; README.
- New (own-object tests): generators fam1..fam10.py (w/t/ROW.cpp -> mkt.py -> test/ROW.cpp), scr.py = harness for script rows (//@ script ...). All TEST_NEEDED rows have a passing own-object test but 00b21a50 00b2d330 00caf230(+012171e0/e8/f3) 00f2d6e0. Run: python3 famN.py; ./at1.sh ROW.. . Controls: bash ctlw.sh (w/ctl, ends CTLWEND).
- hdrtry finished: w/hdrtry.out; texts var/h/ROW.cpp to be taken into src/.
- All own-object tests done (fam1..fam12); 00f2d6e0 keeps HEAD's test (links the object already). src/ now holds the hdrtry texts (adopt.py; before: src_mine/); needs go.sh all + chk.sh when ctlw.sh has ended.

## 07:20 round of tries with shared headers: more rows adopted (all EQUAL, no new wrong copy)
00bef2b0 00befa20 (CEngineTextureDecal_STLHelpers.h) 00b48d80 0121a7ca 01228ed8 (fable_string.h) 00af28c0 00bace50 00de3f90 00d67270 00f0ef60 (engine/CTimer.h)
00af90c0 00b00db0 (CParticleSystem.h, CPSCRenderSprite.h / CPSCRenderMesh.h) 00bbc130 (particle group headers, CEngineVideoOptions.h) 00cb8170 00e0c4c0 00f09cd0.
Next: go.sh over the rows of w/chg.lst, then chk.sh, w/cmpold.py, tests (at.sh), co.sh, ctlw.sh, LOCAL_KEPT, steer, packing.

## 07:34
Header diff accepted by main (07:04). 15 script rows went back to HEAD's local enums (texts with the shared enums: var/enum; same bytes, but they would need a test of the whole cutscene). 0121f86f takes 19 state groups, 00bbc130 the pass enum, 00f386d0 the page manager from shared headers.
LOCAL_KEPT.tsv + local_all.tsv (README table) come from mklk.py; localkept.py: 94 of 94 listed.
Running: ctlx.sh (controls, w/ctl, ends CTLXEND in w/ctlx.log), steerrun.sh (try/c5, ends m.end), then steercmp.sh + steersum.py.
Next: chk.sh, tests, co.sh, desc.py (ready), mkctl, mkrd.py + pm/rd_nc14.src (still nc8's text), pack.sh, pt.sh.

## 08:08
RULES 07:42 followed: 00af6550 00b21a50 00b935c0 00b93660 00b94060 00b942a0 00b943f0 00bbc130 00bc9c30 take their classes from shared headers now (own bytes equal, tests pass). 7 more header diffs in swarm/hdr/C_NCURE_14 (CEngineSceneRenderStats.h was accepted 07:04; the 7 new ones need main's yes). Overlay inc/engine (8 files). hdrpre.out = readers of the 8 headers (ends HDRPREEND).
Of order C_NCURE_14 only 00caf230 (DirectShow group) and the enum rows keep local classes; C_NCURE_15 rows 00f36f40 00f37520 00d67270 0121f86f would need header switches: left as at HEAD (task text).
0121a7ca 01228ed8 0121f86f: size mode back (packleft 0). mkkit ran to MKKITEND; run again after the last edit.
Next: chk5, controls (w/ctlx.log), pt.sh (waits for CB1_pretrial.lock; run it again after mkkit), swlist/steer for the 9 rows, tables, README.

## 08:42
All texts done. mkkit.sh ran at 08:33 on the last texts (packleft 0). chk7.out: 132 of 132 equal (exe.py, retail.sh). Two class tables cured after the first pretrial (00c3d7b0, 00f28ba0). kitfiles/: controls.tsv, MODEL_TESTS.tsv, VT_GONE.tsv.
Two more rows took the shared class: 00bbdad0 (stlport/fable_containers.h, new switch) and 00bc9b80 (engine/CEngineTreeFiler.h, new switch). Now 10 header diffs in swarm/hdr/C_NCURE_14. Main said yes to CEngineSceneRenderStats.h (07:04; one assert got its line pinned by pin_asserts.py since) and to five more (08:05). OPEN for a yes: CEngineSubPrimitiveSpriteTrail.h, CEnginePrimitiveManagerParticleSpriteTrailGroup.h, CEngineTreeFiler.h, stlport/fable_containers.h.
README: pm/rd_nc14.src -> `source envr.sh; cd nc14; python3 mkrd14.py; python3 $L/pm/rd_m3.py C_NCURE_14 rd_nc14.txt nc14`.
Running: pt.sh ($L/pm/pt_C_NCURE_14.out, ends PTEND), hdrpre (hdrpre.out, ends HDRPREEND, waits for reader.lock), controls of the rows whose list was cut (w/ctlx5aa.log, w/ctlx5ab.log, end CTLXEND), then ctlsum.py, mkctl.py, copy controls.tsv to kitfiles, README again.

## 09:03
Main also accepted fable_containers.h (08:23) and CEngineTreeFiler.h (08:39). OPEN for a yes: CEngineSubPrimitiveSpriteTrail.h, CEnginePrimitiveManagerParticleSpriteTrailGroup.h (both 08:02), and the one pinned assert line in CEngineSceneRenderStats.h. Controls, tables and README are done (k/C_NCURE_14/kitfiles, k/C_NCURE_14.README.md). w/unif.py: with the new switches off the 10 headers have HEAD's text.
Left: read $L/pm/pt_C_NCURE_14.out at PTEND (step 6 and vtleft are 0 already) and hdrpre.out at HDRPREEND (0 may differ outside; waits for swarm/reader.lock).

## 09:42
00b48be0 00b48cb0 00b48d80 left (account A's A_HEAP_1, main 09:14): files moved to nc14/out3, all.lst 129 rows; chk7, mkkit, tables, README made again for 129 rows.
pt.sh is the run of 08:34; its trial6b still reads the old list (three lines for those rows can be ignored); its last part (pretrial.sh) reads the new list and kit.

## 10:00
Pretrial of 08:34 (kept: nc14/w/pt_0834.out, w/strongdef_0944.txt): 100 clashes. 6 were new (a destructor written out beside a strong home: 00caf230 + 012171e0 012171e8 012171f3 v 00cacd60, 00b3eca0 v 00b59730, 00c754a0 v 00c75400): taken back to HEAD's declaration; tests and controls of these rows made again. The other 94 stand at HEAD (nc14/w/clash.py shows the selection of each copy at HEAD and now); named in the README.
mkkit, tables, README, controls made again after that. pt.sh runs again since 09:54 on the final texts -> pm/pt_C_NCURE_14.out, ends PTEND. hdrpre runs -> nc14/hdrpre.out, ends HDRPREEND. All ten header diffs are accepted (08:05, 08:21, 08:23, 08:39); the pinned assert line in CEngineSceneRenderStats.h (08:23) came after its yes.

## 10:05
hdrpre done: 36,737 rows, 0 outside. On the final objects without the pretrial lock: selscan 0 ASK, anontab 0, access 4,050 names 0 wrong; the six new clashes have no copy left in the objects.
OPEN: (1) main's yes for the one pinned assert line in CEngineSceneRenderStats.h (made 08:23, after the yes of 08:21); (2) pt.sh of 09:54 waits as the last of five on CB1_pretrial.lock -> read pm/pt_C_NCURE_14.out at PTEND: 94 clashes expected, all in the README; any other is a fault. Then the build.

## 11:08 cure round after the check: ready to build
130 rows (00af6b90 is new, a thin row of 00af6550). All faults of the check were true and are worked in; none refused.
- Texts: 00f36f40 00f37520 00f386d0 00d67270 00d643a0 00de3f90 have no local copy of a shared class any more; the TransferVector<long> body of 00f2d6e0 stands once, in engine/CPersistContext.h behind a switch; the clear specialization of 00af5090 is gone. The constructor specialization of 00d17a80 stays (without it 00d13110 has 28 bytes instead of 30; in the README).
- Own bytes: chk7.out, exe.py 130 of 130, retail.sh 130 of 130. Used differing copies 23, all at HEAD.
- Tests: alltests.out 130 pass. 48 tests lost /alternatename lines for functions that the row's object now holds itself; mkt.py leaves them out by itself. Controls 6,238 objects, 5,382 fail, 856 pass (controls.tsv, made after the last run). alone.out: 102 of 102 need the row's object.
- Headers: 14 diffs, all accepted (last yes 10:22, no diff changed since). hdrpre.out: 36,737 rows, 0 differ.
- Pretrial pm/pt_C_NCURE_14.out (ended 11:05) on the final pack. Three lines in it are out of date or no fault:
  1. vtleft 1 (00c754a0, ??_7CFloatAllpassSection): line added to VT_GONE.tsv (emitter 00c74f60, slot 0 = 00c75470); run again: w/cu/trial6_fin.out, step 6 exit 0, vtleft 0. mkkit.sh was not run after that; if it runs again, look that kitfiles/VT_GONE.tsv still has both lines.
  2. clash 00b59730 in 00b3eca0: old trial object. t/ktrial.py skips a row whose object is younger than its source; a row that went back to HEAD's text keeps an older draft's object (4 rows here). Compiled again with -f: gone (w/cu/clash_fin.out, 34 pairs, all at HEAD). Other kits can meet the same trap.
  3. gain 1 (CrimeText in 0121a7ca, 01228ed8): only the hash of the unnamed namespace, as in other kits.
- Step 6b: 94 clashes, exactly those of HEAD (w/clash_head.tsv); 0 new.
- README made from pm/rd_nc14.src (source w/cu/edrd.py) on the final numbers.
- Test runs of mine beside the kit: k/C_NCURE_14_HEADOBJ, k/C_NCURE_14_NOWOBJ, t6b_ of the same names. Not a kit; can go.
Next: build.
- 17:58 (lane 2, vt6.sh / g1.py) PROPOSAL kitwork/C_NCURE_14.vt6/: 00bb1760, 00f388d0, 00f39d10 join as thin rows (texts, tests, HAND.add.tsv); 00bb1760 needs the switch in engine/CEngineSubPrimitive2DSprite.h (diff there). v12/nc14 unchanged, no build.
- 18:23 (lane 2) INSTALLED, main yes 18:0x: 133 rows with 00bb1760 00f388d0 00f39d10; all.lst order.tsv names.tsv tn.lst src test inc HAND CATALOG tests co controls alone localdefs chk7.out alltests.out, w/readers.txt w/ld_head.tsv w/used_head.out, pm/rd_nc14.src and .txt, k/C_NCURE_14 (mkkit.sh run again: only the 14 new lines, VT_GONE.tsv has both). exe.py 133 of 133, retail.sh 133 EQUAL, tests 133 PASS, controls of the three 11 of 11, used differing copies 23 as before, step 6 0 stops, readers of the new header 2 rows 0 differ, twicebody NEW 0 (one HEAD line as before), localdefs unchanged. Step 6b and pretrial (pt.sh) were not run again. inlctl.py reads the stage: at the build. Before: C_NCURE_14.vt6/before/.
- 19:09 (lane 2) Guards: the four new `#pragma optimize` lines of 00cd34c5 stand between #ifdef _MSC_VER and #endif (main 19:07). Object the same (sections and symbols); mkkit.sh run again. Before: kitwork/guards_before/.

== lane 2, 22:05: 134 rows, READY FOR BUILD (folder lanes/CB1/v12/nc14, base d5d3f82560, no row or header of the kit changed at HEAD since)
- Reader 0 clashes, 56 lines as at HEAD (README table). Joined: 00e32310 00c739c0 0122adb0 00f28bd0 00f34fb0 00f357b0 00b93f40. Left: 00ba50a0 00ba48f0 00afe6f0 00afe7c0 00f3f960; 00f39d10 keeps HEAD's text.
- exe.py 134, retail.sh 134, tests 134 PASS, 106 own-object tests, 842 passing changes in controls.tsv, header proof 37,097 rows 0 outside.
- mkkit.sh: ehconf.py ends in a traceback (rows 0121a7ca 01228ed8 0122adb0 are functions, not unwind rows; the tool expects an include line). Same in the pack accepted at 11:08. Its question answered from the tables: 7 unwind rows, 0 have a rename, so 0 conflicts.
- After the build: msvcguard.py ends 0; VT_GONE.tsv has both lines in kitfiles. Gate alone (flock -x).
