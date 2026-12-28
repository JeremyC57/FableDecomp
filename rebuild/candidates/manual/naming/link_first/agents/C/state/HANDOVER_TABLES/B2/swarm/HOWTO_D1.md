# HOWTO of builder D1 (lane CB3): from a prepared text to the stage sha. Written 28 December 2026
Read lanes/BRIEF_ORDER.md, cr/tmp1/ord/BUILDERS.md and STATE_KITS_D1.md with it. Times are file times of real runs, processor shared with another builder. **"never run by me"** means exactly that.

## 0. Environment
```
S=SCRATCH ; L=$S/lanes/CB3 ; O=$S/cr/tmp1/ord
source $S/wine/env.sh          # needed before cl/link by hand; CHANGES nothing in the folder, but use absolute paths everywhere
```
`$S/lanes/CB3.env` sets W L KITS KEEP LANDVERIFY_WORK CENSUS_CACHE. Shells on top of it: `cb.sh` = tree wt_cb3, `ht.sh` = tree wt_cb3_t, `n.sh` = wt_cb3_t, `e.sh` = wt_cb3. The scripts source them themselves. The paths with /NNN/ in the scripts are the same folder as /NNN/.

| Folder | What |
|---|---|
| `$L/in/KIT/` | the INPUT of a kit: `src/ROW.cpp`, `tests/ROW.cpp` (names = address only), `hdr/*.h` whole headers, `rows.txt`, tables below. Everything is made from it |
| `$S/wt_cb3` | build tree. line6.sh / chain / preb check it out at PIN, edit it, clean it (`git clean -fdq rebuild tools ghidra_out`) |
| `$S/wt_cb3_t` = `$L/ht` | reading tree: trials, tests, 6b trial, README tools, post step. Must be clean and stand at the head of the kit |
| `$L/nv/vtp/KIT/{h,n}` | trial objects: h = HEAD, n = the kit |
| `$L/b/KIT` | the build (`_work/obj/ROW.new.obj`, `ROW.head.obj`); needed until the kit has landed |
| `$S/codex_review/kits/KIT` | the finished kit with `stage/`; do not touch once the sha is sent |
| `$L/sh2` | build line, README drafts, closing checks, logs. `$L/sh2/PIN` = commit the builds start from (one file for ALL kits of the lane) |
| `$L/hn`, `$L/tools`, `$L/d1` | tools |

Tables in `in/KIT` (header lines as in in/C_GETSUBDEF_1; a file with nothing to say has its header line only): `KIT.tsv`, `EDITS.tsv`, `MODEL.tsv` (first line `row`, then all rows), `BASE.tsv` (`/rebuild/include/engine/X.h<TAB>sha1` of HEAD's header, `ROW<TAB>sha1` of HEAD's source; sha1 of the file, not git's), `HAND.tsv` (made by hand.py), `hand_fix.py` (optional, corrects HAND.tsv after hand.py), `CATALOG_EDITS.tsv` (flags), `HOME_CHANGE.tsv` (selection changes), `VT_GONE.tsv`, `PK_DEBT.tsv` (only UNUSED copies), `NEW` (list of new header paths, for headers HEAD does not have), `DESCRIPTIVE.tsv`, `TO_STRONG.tsv`.

## 1. Prepared text -> input
```
git -C $S/wt_cb3_t checkout -q --detach <head of FullDecomp-B>         # tree must be clean
bash $O/stage.sh KIT $L/ord/KIT $S/wt_cb3_t
```
Writes `$L/ord/KIT/rebuild/...`; prints HOW lines (hand work), LOOK lines (no text). Seconds. Reads only, so different kits can run together. Look first into `$O/read/FAULTS.tsv`, `SAME.tsv`, `HOW_KIT.tsv` (search by FILE name), `CATALOG.tsv`. Read each diff against HEAD yourself. Then copy sources and tests to `in/KIT/src|tests/ROW.cpp`, headers to `in/KIT/hdr/`, write the tables.
Good: every HOW line done, or the address in `$O/BACK.tsv` (append one line).

Trial compile of ONE row against Fable.exe (seconds):
```
python3 -B $L/gs/g3/mv.py /abs/FILE.cpp ROW [/Ob1 /EHsc /GS ...] [pk] [show]
```
Good: `size N of N EQUAL`; with `pk` no NEQ line that HEAD lacks and `GATE2 OK`. The flags of the catalog are NOT taken by itself: give them. Trial headers: `$L/gs/g3/inc/engine/` is found first. It writes `gs/g3/FILENAME.obj`: two kits with a file of the same name overwrite each other, so copy mv.py to a folder of your own and change the two `gs/g3` paths (as `$L/nm1/mv.py`).
Helpers: `$L/gs/g3/trim.py ROW FILE OUT` (drops switches that change nothing), `$L/gs/g3/odump.py OBJ LEAF`, `$S/research/refs.py ADDR` (every reference in Fable.exe), `$L/gs/g3/calls.py NAME` (calls in FableWin.exe), `$L/hn/und3.py KIT ROW` (undefined symbols).

## 2. trycheck, owncheck
```
python3 $O/trycheck.py KIT [--rows a,b]          # result ord/tc/KIT.tsv; works on the text of ord/ready, NOT on in/KIT
python3 $S/cr/tmp1/cp/owncheck.py X.jsonl [--drafts DIR]
```
**Never run by me**: my kits so far were own drafts, checked with steps 1, 3 and 4 below, which compile in/KIT itself. By their own text: trycheck deletes and remakes `ord/tc/KIT/` (one run per kit), starts itself with nice and its own environment; owncheck asks for BAD 0, no new `COPY-NEW "(home"`, NOHOME explained. No time known.

## 3. Headers (before anything is built; the text goes to the coordinator first)
```
python3 $S/wt_cb3_t/tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/pin_asserts.py OLDINC NEWINC engine/X.h      # OLDINC, NEWINC: include trees; rewrites NEWINC
diff -u --label a/rebuild/include/engine/X.h --label b/rebuild/include/engine/X.h $L/ht/rebuild/include/engine/X.h $L/in/KIT/hdr/X.h > $L/sh2/DIR/X.h.diff
flock $S/lanes/trial.lock nice -n 19 bash $L/tools/offcheck_ht.sh $L/sh2/DIR/X.h.diff engine/X.h
```
Good: first number = readers, then `equiv rc 0` and `rows that differ: 0`. Time: two headers with 153 and 171 readers in 20 seconds (C_GETSUBDEF_3); a header with thousands of readers takes minutes. Writes `nv/off_X` (removed first): the same header name in two kits needs a lock. Delete `nv/off_X/new` after use.

`python3 $L/hn/includers.py KIT`: good `outside 0`; else each row named joins the kit (or its test). Reads HEAD of wt_cb3_t and in/KIT/rows.txt. Seconds.

## 4. All trial checks in one command
```
mkdir -p $L/d1/run_KIT; for f in slots leaf; do sed 's/C_GETSUBDEF_1/KIT/g' $L/d1/run_C_GETSUBDEF_1/$f.py > $L/d1/run_KIT/$f.py; done
nohup bash $L/sh2/chkkit.sh KIT sh2/DIR [nohdr] > $L/sh2/DIR.log 2>&1 &          # ends with sh2/DIR/done, then done3 (headers)
```
It takes trial.lock itself for the parts that compile. What it runs, in order, and what is good:

| Part, output | Good | Tree / cache it uses |
|---|---|---|
| vtpre (twice): objects, class tables; `nv/vtp/KIT.txt` | every row OK or BETTER, no NOOBJ, no GONE | reads ht; own folder nv/vtp/KIT, 260 MB |
| hand.py -> `in/KIT/HAND.tsv`, `names.tsv` | no `NOT FOUND`, no `?` or `a\|b` as target | reads ht |
| mkt.py: tests from `hn/testsN.py` | `N tests` | KIT must stand in its list (line 5); without that it ends in KeyError and the tests in in/KIT/tests stay as they are |
| uckpre | no NEWDIFF line | nv/vtp/KIT |
| pt2.sh -> `d1/pt_KIT.log` | `0 not PASS` | ktroot/codex_review/kits/KIT, lv_ht |
| chk.sh -> `d1/chk_KIT.out` | `== KIT .. 0 pairs`; testinc 0 | d1/orphan_cache, qk/KIT |
| lm / slots / leaf / slot0 / census / hdrpol / sel | `0 new models, OK`; HDRPOL 0; no selection change without a line in HOME_CHANGE.tsv | ht |
| sd6b, sd6b_t: step 6b on trial objects | clashes 0 | homeobj3 (home objects, valid for ONE head), census cache |
| calltgt | `NEW 0` | hn/gs_calltgt, has its own lock |
| callers | `to look at 0` | ht |
| off.out | 0 rows differ, for each `*.h.diff` in the folder | nv/off_X |

Real minutes: C_GETSUBDEF_1, 53 rows (11:32:34 HAND.tsv to 11:47:38 done): 15, of these second vtpre 2.6, uckpre 0.9, tests and chk 1.3, first 6b 4.5, second 6b 5.6. C_GETSUBDEF_3, 16 rows (20:26:11 to 20:36:14): 10, of these two times 6b 7.6. C_KRAKENBEAM_1, 7 rows: 2. C_LASTTABLES_1, 2 rows: 1. The first vtpre before HAND.tsv comes on top, about as long as the second.
C_NMIX_1: its first vtpre wrote 37 of 57 objects in 2 minutes (20:59:22 to 21:01:22) and was stopped by order; no check result exists.
One part alone: `flock $S/lanes/trial.lock nice -n 19 bash $L/tools/vtpre.sh KIT` and so on.

**6b trial.** It is `$L/hn/sd6b_t.py` and `$L/hn/clash_t.py` above. If pairs are left: `python3 -B $L/hn/headpairs.py run KIT` compiles HEAD's rows and compares; exit 0 only if HEAD has every pair ("Let old ones through"). Then the kit carries `logs/HEAD_PAIRS.tsv` and `logs/HEAD_PAIRS_CONTROL.txt`: a run in which one artificial pair that HEAD does NOT have is added and must stop.

Used copies by number: `$L/sh2/ut.sh` with KIT in place of C_THINGDTOR_1 (fin6.sh shows the sed line). The message to the coordinator needs "used: N total / N new; unused: N new" and the same for HEAD (point it at nv/vtp/KIT/h).

## 5. Tests and error control
Write bodies in `hn/testsN.py` (dictionary `T[ROW]=((what,how),bytes of parameters,body)`, stand-ins with `ALT` = fastcall, `ALTS` = stdcall, `ALTD` = data / cdecl), put KIT into the list in mkt.py, then
```
python3 $L/hn/mkt.py KIT                              # needs nv/vtp/KIT/n; writes in/KIT/tests; seconds
bash $L/d1/pt2.sh KIT [rows]                          # tests as the gate runs them, before the build. good: 0 not PASS
flock $S/lanes/trial.lock nice -n 19 python3 -B $L/hn/rt2.py KIT $L/nv/vtp/KIT/n [rows]
```
rt2 = error control: each jump, store, field or number of the own function is made wrong once; prints `errors N noticed M [the ones not noticed]`, and the test must not link without the object. Good: `bad 0`, and every one not noticed explained in the README or cured. Time: C_GETSUBDEF_3, 14 tests: 4.6 minutes. rt2 deletes and uses ONE folder `hn/tt2`: never two at a time (or give the copy its own folder).
A name-only row may keep its respelled test, line in MODEL_TESTS.tsv (BUILDERS.md, 20:05).

## 6. README draft
`$L/sh2/README_KIT.md`, by hand; pattern: README_C_GETSUBDEF_1.md. Marks filled by the line: `BASESHA`, `@ACCESS@`, `@LEAF@`; `GATEDSHA` stays (the gate fills it). Every other `@MARK@` you fill. Tables on NONAME and old differing copies are added by the tools behind your text.

## 7. Build line
```
echo <full commit> > $L/sh2/PIN
rm -f $L/sh2/finX.done; nohup setsid bash $L/sh2/afterX.sh > /dev/null 2>&1 &       # afterX.sh: copy sh2/afterg1.sh, change K, title, the names of buildX.out and finX.done
```
It waits for `lanes/build.lock` (one build a machine), repeats every 90 s while the census is not complete or the disk is below 2 GB, then: line6.sh = both trees to PIN, census, BASE.tsv, clashes, chain_hdr.sh (mk.sh/respell_batch build, step 6, post_cb: pk5, tests, README tables; sd_cb: 6b, 4c, 4d), preb.sh (gate pre-check, orphans, regrade, 6b, tests); then fin6.sh (OUTSIDE the lock but on both trees).
Good: `sh2/buildX.out` ends in LINEDONE without STOP; `sh2/fin_KIT.log` ends in FINDONE; `KIT.pk5.txt` has only NEQ-GAINED lines you have booked (NEQ-CHANGED is a stop: read this file BEFORE you send a sha).

Real minutes of the line, from the logs (build.log written, step 6, pk5, post, 6b/4c/4d and pre-check, README end):

| Kit | Rows | from | to | Minutes |
|---|---|---|---|---|
| C_GETSUBDEF_1 | 53 | 20:04 head pairs | 20:30 | 26: build 8, step 6 2, pk5 2, tests 1, 6b/4c/4d 2, pre-check 6.5, fin 4 |
| C_HOMENAME_1 | 34 | 01:58:52 build.log | 02:24:40 | 26 after the build itself, of these pre-check and orphans about 20 (cold orphan_cache) |
| C_HOMENAME_3 | 12 | 03:55:14 build.log | 04:00:28 | 5 after the build |
| C_KRAKENBEAM_1 | 7 | 10:10:20 | 10:13:19 | 3 after the build |
| C_MOVIE_3 | 7 | 09:15:52 | 09:19:18 | 3.5 after the build |
| C_LASTTABLES_1 | 2 | 11:58:58 | 12:02:13 | 3 after the build |
| C_THINGCONSCIOUS_1 | 1 | 10:50:33 | 10:52:40 | 2 after the build |

The build before build.log was timed only for C_GETSUBDEF_1. Its second build (21:17:20 to 21:48:49, another build running beside it) took 31.5 minutes.
A second build at the same time in ANOTHER tree: `build6_l2.sh` / `afterg1_l2.sh` are the same scripts with `lanes/build2.lock` (coordinator's order, only while no gate runs).

## 8. Closing
```
bash $L/sh2/close.sh KIT
```
Good: census missing 0 (in fin log), `testinc` 0, home_change exit 0, altstage 0, pragmas 0, `outside 0`, no line with a private path, no mark left but GATEDSHA; last line = stage sha (40 digits) and number of files. A few minutes. Reads both trees and `lanes/GATE`.
Order differences: compare `stage` with `KIT_FILES.tsv` of the order and name what is missing. Tests swapped after the build: `$L/hn/swaptests.py KIT`, then pt2 and kit_tests.log anew.
Message: kit, sha, rows, used/unused numbers, HEAD pairs, changes against the prepared text, BACK.tsv lines, what was not checked, later kits that hold the same rows.

## 9. What may run together
**In the lane as it is (one wt_cb3, one wt_cb3_t): one kit from step 7 to 8, nothing else that reads or moves these trees.** line6.sh stops if either tree is not clean and moves BOTH to PIN, so a trial of another kit then runs on another head in the middle.
For a swarm give every agent its own: two work trees, lane folder (tools copied, paths replaced), PIN, hn/tt2, homeobj3, lv*, st4b.

| Shared thing | Used by | Rule |
|---|---|---|
| wt_cb3 | line6, chain, preb, fin6 | one build |
| wt_cb3_t | steps 1 to 5, post, close, README tools | many READERS at one head; never move it while anything runs |
| `lanes/build.lock` | build6.sh | one build a machine |
| `lanes/trial.lock` | chkkit parts, rt2, offcheck | one long trial a machine (load, not data) |
| `sh2/PIN` | line6, chain, preb | one file a lane |
| `d1/orphan_cache` | chk.sh, preb.sh | shared on purpose; I never ran two writers at once |
| `homeobj3` | clash_t, sd6b_t, headpairs | valid for one head only; headpairs moves it away when the head changes |
| `hn/tt2`, `st4b`, `lv_ht`, `nv/off_X` | rt2, preb, pt2, offcheck | no lock and deleted at the start: not twice at a time |
| `$S/research/gs` | stagecheck, ut.sh | names carry the kit; leafhomes per kit |
| `$S/wt_coord`, `$S/wt_census`, `$S/wt_gen`, `$S/census/cache` | stagecheck, access check, old tools | READ ONLY for us |
| `b/KIT`, `runb_KIT`, `sd_KIT`, `keep_KIT`, `nv/vtp/KIT`, `ktroot/.../KIT`, `KIT.*.txt` | their kit | safe between different kits |

May run beside another kit's build, IF they have their own reading tree: stage.sh, mv.py (own folder), mkt.py, README, header diff. Processor: 4; long things with `nice -n 19`.

## 10. Traps
- stagecheck.sh (end of fin6.sh) compiles in wt_coord, which can stand far behind: "not compiled" for a row that needs a newly landed header switch is a fault of that tree; look before you believe it.
- close.sh prints `16 @J@` and the like: parts of mangled names, not open marks. Only GATEDSHA may be left.
- The PIN is not moved by anybody: after a landing write it, else BASE.tsv fails or the kit gets an old head_sha1 in FILES.tsv and the gate says STALE.
- A header in in/KIT/hdr that is equal to HEAD stops aphdr.py (assert): take it out of hdr and BASE.tsv. The same for a source or test equal to HEAD (apsrc.py).
- The kit folder is deleted and made new by the build: hand-made logs (HEAD_PAIRS*) go in again afterwards; they do not change the stage sha.
- chkkit without `d1/run_KIT/slots.py` and `leaf.py` goes on and only slots.out / leaf.out say "can't open file" (happened to C_GETSUBDEF_3).
- vtpre deletes nothing in h/: after a new head delete nv/vtp/KIT, else HEAD's objects are old.
- mkt.py stops in the middle with an AssertionError when an ALT name no longer stands in the object; the later tests are then old.
- A test with a function or variable of an unnamed namespace links in one tree only (its name holds the path of the source): keep the landed test (00667d30, 00783380).
- /alternatename does not bind long template names: define the specialisation in the test, `#include` with a leading space after the #define.
- Rows look different until the catalog's flag is given (/GS, /Ob1, /EHsc).
- A line above FABLE_STATIC_ASSERT changes every reader (`__LINE__`): pin_asserts.py last.
- `Leaf:` must be right: hand.py, rt2, mkt and mv find the function by it.
- A bodiless `template<>` declaration of GetSubDef in 00659164 = C1001 in cl.
- A file path that does not exist can make cl.exe spin: check the PID and stop only your own.
- Do not name a script like a Python module (`dis.py` hid capstone's / the standard one).
- A control pair for HEAD_PAIRS must be one that HEAD lacks, else it passes rightly and proves nothing.
- Selection strong -> pick-any needs a line in HOME_CHANGE.tsv; names that start with `??$` are "template" and need no MAY line.
- Comment figures go stale at a rebuild (rows, readers, headers): search the README for each number.
- Stop only PIDs you started. `ps -o args` before each kill.
