# C_WCURE_13 (lane 2), notes before the kit starts
- 28 Dec: 009e7380 leaves this kit and stands in C_NR402_2 (answer of main in swarm/yes/C_NR402_2.txt, point 2): both rows hold `std::__find_if` 0x009E6A70, and the right name of 009e6a70 lands with C_NR402_2. Taken out of tmp1/ord ORDER.tsv (78 rows now), KIT_ITEMS.tsv and KIT_FILES.tsv; the lists as they were: swarm/state/CURE_NR407_408.work/ord_before/. Its old draft tmp1/ord/ready/rebuild/src/compiled/00/9e/..._009e7380.cpp is not to be used.

# Step PREPARE, started 29 Dec 08:15 (lane 1, by main's order; ORDER.tsv still says lane 2)
- Folder lanes/CB1/v12/wc13 (`. envr.sh` first). Base 7f0cdeac8a, private tree kt/head_7f0cdeac8a (hard links, read only: remove a file before writing it), private tools t/. all.lst = 77 rows.
- Left out: 009e7380 00a99610 00abc080 00abc1b0 00ac1020 00ab37b0 00add920 (texts in dropped/).
- w/ROW.d = difference of the prepared text to HEAD.
- 29 Dec 09:10: 33 rows with local classes ported to shared headers (src/, w/ported.lst, adoptx.py); 12 header diffs in swarm/hdr/C_WCURE_13. chk1.out clean (72 + 3 named + 2 unwind rows by NAMES.tsv marks). Own-object tests: fam1..fam5.py write w/t/ROW.cpp, at1.sh ROW.. makes test/ROW.cpp and runs it; controls ctlx.sh tn.lst (w/ctl).
- 29 Dec 09:28: chk2.out: 77 of 77 rows equal in exe.py and retail.sh (unwind rows 01215d7a 01216410 by NAMES.tsv); copies to cure 0; 7 strong foreign definitions, all at HEAD too. localdefs.tsv: 0 local classes with a shared header, 2 without. pin_asserts: one line of CXMVPlayerBuffers.h pinned (diff written again). Own-object tests for 75 rows (tn.lst; 00a7af60 by fam9.py), 00c5ff50 00c61610 keep HEAD's test (copies only).
- Running: ctlx2.sh tn.lst (controls, w/ctlx1.out, ends CTLXEND), steerrun.sh + steercmp.sh (try/c5, ends cmp.end). Next: at.sh, co.sh, steersum.py, desc.py (write anew: only =flags lines), mkkit, taken, purchk, pairs.sh, pt.sh, hdrpre, README ($L/pm/rd_wc13.src by mkrd.py).
- 29 Dec 10:30: texts, tests, controls, tables and README done. chk3.out 77 of 77 (exe.py, retail.sh); w/at.out 77 tests PASS; controls 7,546 changed, 6,021 fail (controls.tsv); alone.out: 75 tests need their object; hdrpre2.out: 646 readers outside, 0 differ; steer_measured.tsv + try/c5/t0..t2; k/C_WCURE_13 packed by w/pack.sh (MKKITEND, 0 lines to drop, taken 0 stop, purchk 0, pairs 0). The 14 switches without effect were taken out of the texts (w/src_b4 has the texts before).
- README: `source envr.sh; cd wc13; HDRPRE="..." python3 mkrd.py`, then tabchk and rd_m3.py (HOWTO 10); source pm/rd_wc13.src.
- Running: pt.sh (waits for CB1_pretrial.lock; result $L/pm/pt_C_WCURE_13.out, ends PTEND). Open for main: yes to the 12 header diffs in swarm/hdr/C_WCURE_13; the 7 strong foreign definitions (all at HEAD).
- 29 Dec 11:1x: the pretrial of 10:30 (w/pt_1030.out, w/strongdef_1030.txt) had 32 clashes: 30 stand at HEAD (w/clash.py), 2 were new and are cured: 00a9d2c0 is a thin row on 00a9bbe0 (flag /Gr), 00ad83a0 only calls __destroy_aux (FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL, no /Gr). The change of COptimisedSubMesh.h fell away: 11 headers. New test for 00ad83a0; chk5.out, w/at2.out, controls, pack and README are newer than the texts. Old files in w/b1050.
- Running: pt.sh again (expected: 30 clashes, all "new self", all at HEAD) and hdrpre3.out (expected 0 outside).
- 29 Dec 11:2x: PREPARED, needs_main. 77 rows. Pretrial of 11:24 ended (PTEND): 30 clashes, all "new self" and at HEAD; 0 T3; ACCESS 2,211 names 0 wrong; the two new clashes are gone. "tables gone 1 without a line 1": 00a9d2c0 no longer writes ??_7CChunkedFileLoader@@6B@; proposed line in F/w/VT_GONE.proposed.tsv (NOT in kitfiles: main has to say yes, then copy it to k/C_WCURE_13/kitfiles/VT_GONE.tsv). hdrpre3.out: 643 readers, 0 outside.
- Open for main: the 11 header diffs in swarm/hdr/C_WCURE_13; the VT_GONE line; the 30 clashes and the 7 strong foreign copies (all at HEAD or in the landed file of 00a9bbe0); the scaffold helper in 00ab37f0. Not run: build, gate, sha list (HOLD). No process of this kit runs.

# Step CURE, done 29 Dec 11:55: needs_main (one header diff changed)
79 rows. Texts before the cure: v12/wc13/w/b1135. README: lanes/CB1/k/C_WCURE_13.README.md (places @@..@@ are filled after the build).

Faults of the check:
1. 00a69590, 00abfaa0 missing: true. Both are thin rows on 00a695c0 / 00abf7b0 now, with own tests.
2. 00ad9770 `while`: true. The original form stands: `#define for if (0) { } else for`, read in FableWin.exe 0x034F9740 (test of the macro before both loops, size() in both). 280 bytes, 362 with a bare for. Main had accepted the while form at 11:30; this text replaces it.
3. Deque bodies twice: true. __uninitialized_fill, __copy_backward_aux, copy_backward stand once in stlport/fable_deque.h behind two new switches; __copy_backward is the landed one of fable_containers.h. twicebody 0.
4. 00a90900 "40 bytes": true, README says 32 (push 0x20 at 0x00A90907).
5. Reason for the passing controls of 009c0880: true, new reason read from the code (111 of 187 in the arm that is not run, 76 without effect in the arm that is).
6. Comments of 00ad9980, 00a84690, 00a2ca70: true, cured.
7. Body-less specializations of 00a7a7f0 and 00ad28e0: true, removed; their objects hold the bodies now, equal to their homes. 00ae3360: not true for the text, the line stood only in our table (removed).

Results on the final texts: exe.py 79 of 79, retail.sh 79 of 79, tests 79 of 79 PASS, twicebody 0, copies used and different 0 (6 unused in 5 rows, as at HEAD), 77 tests need the object of the row, controls 7,567 objects: 6,045 fail, 1,522 pass (sorted, not proven one by one), header readers outside the kit 643, 0 differ, pack: 0 lines to drop, taken 0 stop, purchk 0, pairs 0.
Pretrial (PTEND 11:53): 29 clashes, all at HEAD (was 30: 00a695c0 v 00a69590 is gone), vtleft 0, access wrong 0, tables bad 0, T3 0. The traceback of descunw.py (no pt_KIT.lst) is the known one of HOWTO step 9.
kitfiles: MODEL_TESTS.tsv, controls.tsv, VT_GONE.tsv (yes of 11:27).

Open: main's yes to the new fable_deque.h.diff (the other 10 diffs are byte for byte the accepted ones). No other hdr diff in swarm/hdr touches fable_deque.h.
Not run: build, gate, link steps, sha list, game.

## KITWORK BUILD step, 29 Dec 20:58: not started (answer not_yet)
- The marker C_MESHCHUNK_1 is there, but the folder v12/wc13 is being worked on now by another agent (tmp1/wc13b.sh runs alltests.sh, and hdrpre.sh started 20:57; objects written 20:56 to 20:57). No CURING file says so.
- main's order of 20:16 (RESUME.md): lane 1 = C_NCURE_8, C_ONE_01, C_NR407_5, C_NHARD_2, then this kit, after C_NCURE_18 has landed. It has not (no marker). The workflow's list is of 12:27.
- all.lst has 75 rows; main read 79 (12:03) and said yes to 80 (20:16). Against the texts of 12:03: out 00a69e20 00a8b6c0 00ac8170 00f3bdd0 00f3d320, in 00c60a00, changed 00a69590 00a695c0 (thin rows of 00a699d0) and 00a699d0 (comment). Diff: swarm/kitwork/C_WCURE_13.textdiff. The claimed 00a69b20 is not in the kit now.
- k/C_WCURE_13 (pack, patch, README) is still the one of 11:44 with 79 rows: pack again before the build.
- v12/wc13/HAND.tsv lines 76 and 77 (01215d7a 01216410) still give the row's own address as target (main 15:05: to be cured before the build).
- Base of the drafts 7f0cdeac8a, head a7fd3c414d: none of the 75 row sources or their tests by address changed; 7 headers that the texts name changed (C3DClothPrimitive CDataOutputStream CDisplayManager CEngineResourceManager CFileInstaller CParticleProgram CPersistTraits). All 10 header diffs of swarm/hdr/C_WCURE_13 go onto the head without a reject and give the text of inc/. Not compiled on the new head by this step.
- Leftover of this step, small, may be removed: swarm/kitwork/C_WCURE_13/ (ten t.* folders, two lists).
- 21:06 29 Dec: 75 rows, READY FOR BUILD (line in swarm/yes/C_WCURE_13.txt with all checks); reader 0 clashes. 00a69e20 and 00a69f70 left with LATER_ROWS line.
