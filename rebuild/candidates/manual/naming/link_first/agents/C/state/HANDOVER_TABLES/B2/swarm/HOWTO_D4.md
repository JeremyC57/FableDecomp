# From a prepared text of the order to a stage sha, as builder D4 did it in lanes/CD2
Written 28 Dec 2026, 21:10, brought up to 22:35. `$S/swarm/RULES.md` goes before this page (ticket for steps 11 to 15, head4.lock, load). Times come from the logs of the named kits. "Guess" stands where nothing was measured.

## 1. Environment
```
export S=SCRATCH          # SCRATCH is a link to the same folder
export L=$S/lanes/CD2 T=$S/cr/tmp1                         # T/ord = the order
source $L/ht.sh                                            # sets FABLE_EXE, W, LT, N ... and does cd to $L/ht
export S=SCRATCH; export L=$S/lanes/CD2; export S L FABLE_EXE; cd $L    # again after EVERY ht.sh: it changes S, L, N and the folder
```
| Folder | What |
|---|---|
| `/home/user/FableDecomp` | read only (branch FullDecomp-B) |
| `$S/wt_cd2` | work tree of the lane: 6b trial, build, pre-check. ONE for all kits |
| `$L/tree` = `$L/ht` | frozen tree without git, commit in `tree/BASE`; compiles read it. Moved only by `tools/htup.sh` (build1.sh does it) |
| `$L/LANE/` (n1, n2, n3) | one folder a kit: `st.orig` prepared texts, `st` with the hand work, `src`, `tests`, `hdr`, `obj/n`, `obj/h` (HEAD), `names6.py`, `gent.py`, scripts |
| `$L/in/KIT` | input lists of the build, written by `LANE/fill.sh` |
| `$L/b/KIT` and `$S/codex_review/kits/KIT` | the built kit (b/ has `_work` too) |
| `$L/runb_KIT`, `orph_KIT`, `keep_KIT`, `st4b_KIT` | output of the pre-check |

Rules that stand: never write into /home/user/FableDecomp, wt_census, wt_coord, lanes/CB3; never start a full gate; no commit, no push. No new build below 2 GB free. Stop only your own processes, by PID.

## 2. The steps
Before a kit: read its lines in `$T/ord/LANE*.tsv`, `HOW_KIT.tsv` (hand edits), `KIT_FILES.tsv`, `HDR_CONFLICTS.tsv`, `read/FAULTS.tsv`, `read/TESTREST.tsv`, `read/SAME.tsv`. Reasons of the names: `grep '"a": "ADDRESS"' $T/ws/out/B*.jsonl`.

1. **Stage.** `bash $T/ord/stage.sh KIT $L/LANE/st.orig $L/tree > $L/LANE/stage.log` ; seconds. The HOW lines it prints are the hand work. Writes to its target only.
2. **Hand work.** Never edit `st` by hand: write `LANE/edit1.py` (text replacements with an assert on the count) and apply it to a fresh copy of st.orig, then `LANE/hdr` holds the headers. Models: `n3/edit1.py`, `n3/edit2.py`. C_NSOUND_3, 54 rows: about 60 min over all (guess).
3. **Own trial.** `python3 d4/trymy.py KIT $L/LANE/st --thin [--rows a,b] [--keep]`. Good: `DIFFERENT or own name gone 0`, `no object 0`, `names that do not fit 0`, `more than today: -`. C_NSOUND_1, 201 rows: 2.1 min; C_NSOUND_3, 126 rows with thin ones: 32 s of compiling. Own object beside Fable.exe: `python3 d4/besides.py LANE ROW n`. One row alone: `python3 d4/one.py LANE ROW` (thin rows take HEAD's host there).
   Kits that yours stands on: add them to `MINE` in trymy.py.
4. **owncheck.** `python3 $T/cp/owncheck.py ROWS.jsonl --drafts DIR`: BAD 0. I did NOT run it for the NSOUND kits; the call names came from trymy.py and from step 9.
5. **Lane.** `bash d4/mklane.sh LANE KIT "TITLE" README_DRAFT_NAME` then `bash tools/refresh.sh LANE`. Seconds. It OVERWRITES names6.py, fill.*, fin.sh, flags.tsv, tests: use a `LANE/remake.sh` (n3 is the model) that saves them. In `build1.sh` replace BASEHEAD by the full base sha. A new compiler flag goes into `LANE/flags.tsv` and into `in/KIT/CATALOG_EDITS.tsv`.
6. **Objects.** `bash tools/ovsrc.sh $L/LANE; cd LANE; python3 all.py; bash hobj.sh`. Good: `EQUAL` in every line. 54 rows: under 1 min.
7. **Names only?** `bash LANE/fill.sh; python3 d4/nameonly.py LANE KIT`. Prints the rows whose object differs in more than names. Those need a real test; the others keep the respelled test (rule of 28 Dec 20:05) and go to `MODEL_TESTS.tsv` when the test neither links nor includes the source (`n1/rdm.py`).
8. **Tests.** Written by `LANE/gent.py` (n2: 56 tests, n3: 5) to `LANE/tests`. `bash LANE/run7.sh ROW..` links the row's object; good: `ROW PASS`. A landed test that holds a copy of the function cannot link the object (LINK_FAIL): that is no fault, it is a model test.
   Error control: `NPL=6 python3 LANE/objmut.py ROW..`; good: `N of M errors caught`, every miss explained in the README. C_NSOUND_2, 205 errors: about 4 min; C_LASTTABLES_2: 5.3 min.
9. **All copy checks.** `bash LANE/chkall.sh > LANE/chkall.log`; look at `== gained` (0), `== access` (0 wrong). C_NSOUND_1 14.6 min, C_NSOUND_2 4.2 min, C_LASTTABLES_2 5.9 min.
10. **Headers.** After EVERY header edit: `python3 $S/wt_cd2/tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/pin_asserts.py OLDINC NEWINC HDR..` (`total pinned 0`, or take the new text; it writes into NEWINC). Readers: `bash d4/readers2.sh KIT LANE` (`READERSDONE`), then `python3 d4/rdcmp.py LANE LISTFILE` for the rows whose text differs. C_NSOUND_2, 1,573 readers: about 1 min. New header text goes to main BEFORE the first build.
    Against the newest head: `bash d4/headtry.sh LANE FullDecomp-B` (all rows equal; a thin row whose host is in the kit shows up, it takes HEAD's host there). 201 rows: under 2 min.
11. **6b trial.** Without headers `bash LANE/kitchk0.sh`, with headers `bash tools/kitchk.sh KIT LANE`, output to `LANE/kitchk.log`. Good: `6B VERDICT KIT PASS rc 0, 0 clashes`. 3.8 min (C_NSOUND_1), 11.3 min (C_SHARED_3), 0.7 min (C_LASTTABLES_2), waiting for the locks included.
12. **Class tables.** `bash tools/vt6.sh KIT LANE`. Good: `VT6 KIT PASS`. 6.9 min (201 rows), 0.7 min (14 rows).
13. **Build line.** `bash LANE/build1.sh > LANE/build1.log`. It brings `$L/tree` to the base, fills the lists, then `line.sh` (takes build.lock): chain_hdr.sh -> respell_batch.py prep/build -> step 6 -> pre-check preb.sh, then ct2.sh. Good: `CHAINDONE`, `PRECHECK_PASS`, `PREBDONE`, `LINEDONE`, no `STOP`, `NEW 0`. C_LASTTABLES_2 (3 rows) 10.9 min; C_SHARED_3 (14 rows) 29.4 min with waiting: 5.4 chain, 7.7 pre-check, 6.3 ct2. C_NSOUND_1 (201 rows and 12 thin rows that join): 37 min to the end of the pre-check, 35 of them compiling, build.lock held all the time.
    All of 11 to 13 in one go: `LANE/run.sh` (n1 is the model), in the background.
14. **Tracker moves.** `CHAIN_STOP tracker` = names moved and nobody announced it. `python3 LANE/expect.py` derives the moves from the kit's own lists and compares them with the measured ones; good: `equal, written N`. Only then `bash LANE/pre2.sh` (pre-check, ct2, closing checks; 6.4 min for C_SHARED_3). A line marked `<<<` is a finding: explain it from the tables, never copy the measured list. A new global name needs its line too: a move to `agree_unverified` says that the name stands in no PDB and has NO descriptive line. Cure: `ADD` in names6.py, fill.sh, copy in/KIT/DESCRIPTIVE.tsv into b/KIT and codex_review/kits/KIT, then the pre-check again (`n1/meas.sh`, 2 min); no new build, because the chain copies the table files after the compile. Then expect.py, then pre2.sh.
15. **Closing checks.** `bash LANE/fin.sh > LANE/fin.log` (pre2.sh runs it). Good: `FINKITDONE`, `FINDONE`, pk5 all PASS, `home_change rc 0`, no `STOP`. 3.6 min (C_SHARED_3), 3.3 min (C_LASTTABLES_2). Fills the README from `readme_NAME.md`: tokens in capitals (USEDLINE, STEPS, TESTLINE ..) must all be gone. `tools/fill.py` is the filler, `tools/shas.sh KIT` prints the stage sha.
16. **Hand-in.** Kit, stage sha, base, rows, used copies, pk5, clashes, HEAD pairs, changes against the prepared text, BACK.tsv, what was not checked, comparison with KIT_FILES.tsv. Then compare the kit's files with the newest head: a file changed since the base makes the gate refuse the kit as STALE.

## 3. What may run together for DIFFERENT kits
| Free, each in its own LANE folder | Shared, one at a time |
|---|---|
| stage.sh, hand work, mklane.sh, refresh.sh, all.py, hobj.sh, run7.sh, objmut.py, gent.py, nameonly.py, readers2.sh | `$S/wt_cd2`: kitchk*.sh, build line, preb.sh, pre2.sh -> `$S/lanes/build.lock` (the scripts take it) |
| trymy.py writes d4/tc/KIT, one folder a kit | clash.py, sd6b.py, stagecheck_kit.sh -> `$S/lanes/trial4.lock` (taken) |

**Shared and NOT protected by a lock. Two agents in one lane folder would break each other here:**
- `$L/tree` = `$L/ht`: build1.sh moves it to another base (htup.sh) while others compile from it. Everybody in the lane must have the same base, or an own tree.
- `$L/st4b_KIT`: the built objects, one folder a kit since 21:46. preb.sh makes it only after PRECHECK_PASS.
- `$L/d4/ovlk` and `$L/d4/sc.sh` (stagecheck_kit.sh; it takes trial4.lock first now), `$L/acc` (chkall.sh), `$L/tools/home_change.py` (homechk.sh writes it new each time), `$L/ht.diff`, `$L/ht.add`.
- `$L/orphan_cache`: a cache, read and written by the pre-check under build.lock; keep it, without it step 3d is slower.
- Named by kit, so free between kits: `in/KIT`, `b/KIT`, `runb_KIT`, `orph_KIT`, `keep_KIT`, `qk/KIT`, `nv/vtp/KIT`, `KIT.*.log`, `codex_review/kits/KIT`.
- `$S/wt_gen`: read only here (git show); others own it.

**Advice for one agent a kit:** steps 1 to 10 side by side; steps 11 to 15 for one kit at a time in this lane, from the start of build1.sh to the end of fin.sh. Or give each agent its own lane folder with its own work tree, tree and st4b; the scripts hold absolute paths to lanes/CD2, so a copy needs them replaced. Load: 4 processors, at most two builds or one build and one gate.

## 4. Traps
- **Before the build: a row with a compiler-made name (`_$E1`) needs its `// Leaf: _$E1` line by hand.** The gate wants the whole symbol in the Leaf line of EVERY row of the kit. In C_NSOUND_1 the 12 other rows without a line passed (the staged texts have one), 01224b20 did not: the pre-check stopped after the long compile (`LEAF_MISMATCH`, HDR_GATE STOP) and a whole build was lost. Neither chkall.sh, 6b nor vt6 sees it. Look: `for r in $(cat LANE/rows.txt); do grep -q '^// Leaf:' LANE/src/$r.cpp || grep $r LANE/names.tsv; done`.
- **Before the build: every landed test that INCLUDES a source and defines a name the kit takes away.** A row outside the kit whose test (often of an unwind row) includes a source of the kit stops linking: `STOP4 regrade .. LINK_FAIL`, again after the whole build (C_NSOUND_1, 012115ba). Look: grep the old names in tree/rebuild/tests, keep the files with `#include "../src`. Cure: the respelled test in in/KIT/tests, the row in `LANE/unwind.txt` (goes to MODEL.tsv) and its parent's line in HAND.tsv; the source stays out. Model: the end of `n1/fill.sh`.
- PRECHECK_PASS is not the end: preb.sh goes on with steps 4, 6b, 7b, tests and 3d; every `STOP` in KIT.pb.log counts.
- After a stop of the pre-check ct2.log says "without object" and "NEW 0": that is no result, nothing was compared.
- `OPTION_S differs` in line.log: the build has added the thin rows whose hosts change (12 in C_NSOUND_1); look at the list, it is no fault.
- ht.sh changes the folder and S, L, N: a relative path after it writes into the frozen tree.
- `mklane.sh` overwrites names6.py, tests and flags of a lane.
- A name for a Python script like dis.py hides a library; capstone then fails.
- The first compile after a restart can hang on an inherited pipe: start long jobs with `</dev/null` and output to a file.
- trymy.py compiles with the catalog's flags. A row that gets a new flag shows false differing copies (00c0a6b0: 3 with the old flag, none for its host with /EHsc).
- A member function hides a free function of the same name: the prepared 00c10dd0 called itself.
- The order's script respelled only the first of two uses in a line of a test (`if (hook) old(..)`).
- Under /EHsc a function with C linkage counts as nothrow: declare it `throw(...)`, else the exception states go.
- An explicit destructor call in a test goes through `??_G`; hold the object in a member, or call it with the class name in front.
- After a destructor the object has the base's class table: a virtual call then ends in _purecall.
- The order of the member initialisers decides the order of the stores (00c267e0).
- `tools/fill.py` writes into STEPS that the calls with a stand-in name are "listed at the top". Nobody lists them: take them from `KIT.4c.txt`, or mend the sentence in the README of both kit folders.
- The new README draft must not be called README.md; fin.sh copies it into the kit.
- stagecheck of a thin row needs the host of the base under the overlay, else it reports false new copies (stagecheck_kit.sh is mended).
- A leaf that starts with `??$` needs no line in the MAY list.
- `grep` on `STOP` and on the good word: a script that dies early prints neither.
- Never point rm, kill or cp at a computed path without `${VAR:?}`.
