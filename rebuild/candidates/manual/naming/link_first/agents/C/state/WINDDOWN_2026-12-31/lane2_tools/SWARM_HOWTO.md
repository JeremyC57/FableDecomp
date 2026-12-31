# How a kit of lane 2 is made with the tools in lanes/CB2 (28 Dec, 21:10, by CB2)
All commands below were run by me today unless a line says "not run by me". One agent = one kit; all drafts of a kit stand in `$L/r/KIT`, so agents do not meet there.
Rules come first: tmp1/ord/BUILDERS.md, ORDER.md, DECISIONS.md, tmp1/cp/COOKBOOK.md 14-19. State per kit: lanes/CB2/SWARM_STATE.tsv.

## a. Environment (start of every command; the shell does not keep it)
    S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2
Most scripts set the rest themselves. For a python tool that needs it, in a subshell:
    . $L/e_g.sh; S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; export S L FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe"
(e.sh and e_g.sh change S, L and the folder: set them again afterwards.) e.sh: W = wt_cb2 (build tree). e_g.sh: W = wt_cb2_g (gate tree).
Name of an address: `bash -c ". $S/tmp1/cps/env.sh; python3 $L/tools/decided.py ADDR"` (last line).
Trees: `wt_cb2_h` = HEAD to read and for trials; `wt_cb2` = build; `wt_cb2_g` = gate and checks. wt_coord: read only, no fetch there. The head in use is the branch origin/FullDecomp-C of these trees.

## b. The steps
1. **Stage** (seconds): `bash $S/tmp1/ord/stage.sh KIT $L/n/KIT $S/wt_cb2_h > $L/n/KIT.stage.txt 2>&1`
   Writes n/KIT in tree layout. Read the block "TO DO BY HAND" (the HOW lines) and "READ". Also look into `ord/tc/FAULTS.tsv`, `ord/read/SAME.tsv`, `ord/EXTRA.tsv`, `ord/drafts_b2` for KIT.
2. **Work folder**: `python3 $L/tools/fromstage.py KIT`
   Writes r/KIT: e/ROW.cpp (source), et/ROW.cpp (test), inc/** (headers), in.txt = all.txt (rows, keep them equal), rdir, and extra/KIT/CATALOG_EDITS.tsv (flags). It never writes over hand work (only with --again).
   Rows marked "nothing to do" in SAME.tsv leave: `mv e/ROW.* dropped/`, take the line out of in.txt and all.txt, count them in the README. A thin row (it only includes another row's file) stays only when that file changes. e/ may hold rows of the kit only.
3. **Hand edits** in r/KIT/e, et, inc. First ask whether HEAD has it already (`bash $L/tools/ediff.sh KIT ROW`: diff against HEAD).
   A changed header: only a new switch, off by default, as a hunk on HEAD's text in inc/<path>; send the hunk to main before the first build.
4. **Trial** (3 to 8 s a row): `bash $L/r/trn.sh KIT OUTNAME ROW ROW ..` -> r/KIT/OUTNAME, per row EQUAL / DIFF / COMPILE, `NEW` = functions the object holds besides, `ref` = names it calls. `X2="/d2inlT60"` in front adds flags. All rows: `trn.sh KIT tfin $(cat in.txt)`.
   DIFF of a thin row means mostly that its parent is wrong or was not compiled first.
5. **Copies**: `bash $L/r/copychk.sh KIT` (all rows need a fresh trial). Last line must end `COPIES DIFFERENT, NEW 0`. `USED` = never allowed. `unused` and new: cure, or main's yes and a line in r/KIT/PKD.tsv (row, symbol, landed row that writes the same bytes) or extra/KIT/DIFFCOPY_REF.tsv (home, row, symbol, reason; only after main's yes to the exact line).
   Usual cures: `extern template` for the member that is only called; a DECL_ONLY switch; `#pragma optimize("s", on)` for a size-optimised home (template functions take the state at the END of the file, ordinary inline functions the state at their definition).
6. **Order's own checks**: `python3 $S/tmp1/ord/trycheck.py KIT` reads the PREPARED texts of ready/, not r/KIT; use it before the hand work. After it, steps 4, 5 and 8 check r/KIT. `cp/owncheck.py JSONL..`: not run by me; its head says what it needs. chain.sh and go.sh hold calltgt.py, which reads the calls of the copies.
7. **Model check**: `TRE=wt_cb2_h bash $L/tools/lmod.sh KIT` -> r/KIT/lmod.txt, last line must say OK. `STOP X has engine/X.h`: use the header. `REVIEW`: main's answer first, then r/KIT/review.ok with exactly this pair (go.sh does not compare the pairs: read lmod.txt yourself). Reads the patches: run `bash $L/tools/rehd.sh KIT` first when texts changed.
8. **Chain** (5 to 30 min): `bash $L/tools/chainq.sh KIT` (in the background, `cd /tmp; nohup setsid ... &`) -> r/KIT/chain.out, end line CHAIN_DONE or `CHAIN_STOP KIT: reason`; also a line in chainq.log. It makes the patches, tries all rows, runs all tests (r/KIT/ktest.out, `KIT_TESTS KIT n rows, 0 not PASS`), copies, readers of changed headers, access letters, strong definitions.
   Usual stops: "new differing copies" -> 5; "thincheck" -> a thin row's parent does not write its name (Leaf line = the whole symbol out of the .obj); tests not PASS -> find out whether test or row is wrong, never fit the test.
9. **Tests**: every changed row has a test that links its own object (et/ROW.cpp; pattern: r/C_NR408_1/et/0045d500.cpp). Controls: a wrong row must make it fail; pattern r/C_PERSISTCTX_2/ctl.py and mkctl.py. No reading of freed memory, no _heapwalk.
10. **README data**: `sed 's/C_NR403_1/KIT/g' $L/r/C_NR403_1/mkreadme.py > r/KIT/mkreadme.py` and write r/KIT/rd.py (TITLE SUBJECT BODY PROBLEM FROM SLOTLINE WHAT TOP ITEMS TESTS COMMENTS OPEN; pattern r/C_NR408_1/rd.py). No numbers of the build by hand, they come from the logs.
11. **Small tables in extra/KIT** when needed: CATALOG_EDITS.tsv (address, field, old or `-`, new, reason), HOME_CHANGE.tsv (strong to pick-any; the function must stand in the MAY list), TO_STRONG.tsv (address, reason; pattern extra/C_PERSISTCTX_2), DESCRIPTIVE.tsv. A thin row must have the flags of the row it includes.
   **Dry pass** (main, 30 Dec; before every GO, after each landing and each changed list): `(cd /tmp; nohup setsid bash $L/tools/drypass.sh KIT > $L/tmp/run/dry_KIT.out 2>&1 </dev/null &)` -> dry/KIT.txt. It never stops early; its end has every finding in one list (`Q LINE` = an exact line that needs main's yes, `Q FAULT` = to cure, `Q NOT RUN` = open). All questions of a kit go to main in ONE message. The first time read what moved since the kit was laid, then in wt_coord `python3 $L/tools/dryin.py KIT base`. A list line is in force only after main's yes.
   **Laying the input again**: `python3 $L/tools/lay.py KIT SRC` (SRC with e, et, inc). The same text keeps its time stamp; a changed text or header makes the trial objects stale (copychk.sh), then the chain must run again.
12. **Build**: append the line `GO KIT $L/r/C_ONEFILE_1/rdir` to $L/queue.txt under `flock $L/queue.lock`. q.sh (runs, pid 29587) takes the first line; it is the only starter of builds. Output r/KIT/go.out: ends `GO done KIT`, or `GO STOP reason`; then $L/bk_KIT.out must hold `PRE6 OK KIT`. 15 to 25 min for 7 to 20 rows, most of it waiting for locks.
    Usual stops: `includers`/`joins` (a row outside includes a changed file: ask main to claim it, take it in), `thinflags` (flags of thin rows: CATALOG_EDITS.tsv), `local models`, `copychk`, `selchange` (HOME_CHANGE.tsv), `alignchk`, `desccheck`, `newspell`, `calltgt`. `*.ok` files only after main's yes to the exact lines.
    After a stop: mend, put the line into the queue again. When you stop a GO, q.sh takes the next line at once: empty the queue first.
   **One build** (owner and main, 30 Dec): bk.sh calls local_models.py (STOP lines stop the build), kit_tests.py and then build6.sh in place of pre6.sh: LAND_PRE=1 (logs/precheck.log, ends PRECHECK_PASS), then LAND_BUILDER=1 on a clean tree (logs/land_check.log, ends `KIT_<kit>_BUILDER_PASS <fingerprint of FILES.tsv>`), then steps 7b, 7c, 7d of all owners and the selection report on its objects (run_KIT/PROOFS.txt). There is no full gate of ours after it. Send main the texts and all questions after the dry pass; the GO comes after the yes.
   Any later change of the stage needs a new run: `gate.sh KIT` does LAND_BUILDER=1 now (GATE_FULL=1 = the full gate as before); after it `gated.sh KIT`.
   A REVIEW line of local_models.py with "also in" needs one real try on that header, or one README line with address, class and the measured reason.
13. **After the build**: `cp $L/tools/shaseq.sh $L/tmp/run/shaseq.KIT.sh; bash $L/tmp/run/shaseq.KIT.sh KIT NROWS` -> r/KIT/shaseq.out, ends SHASEQ_DONE (3 to 6 min).
    Then with the exports of a.: `cd $L/r/KIT; python3 $L/tools/mkchecks.py KIT` (must print `MISSING []`), `bash $L/tools/rdme.sh KIT </dev/null` (writes README.md and the hash list; hangs without </dev/null).
    `cp $L/tools/presha.sh $L/tmp/run/presha.KIT.sh; bash $L/tmp/run/presha.KIT.sh KIT OLDHEAD` (OLDHEAD = the head of the build, in bk_KIT.out) -> r/KIT/presha.out, ends PRESHA_DONE; read every block, known harmless: "hdreq"/rowschk lines naming outside rows whose header text changed.
    Differing copies that are allowed only when unused: usedcopies.py ($S/research/nn) on the BUILT objects, USED 0 for each; name them on top of the README.
14. **Sha**: `bash $L/tools/hashes.sh KIT` prints it and writes stages/KIT.<sha>.txt. Send main: kit, sha, rows, changes against the prepared texts, lines for ord/BACK.tsv, number of "nothing to do" rows.
15. **Builder run again** (only when the stage changed after the build; the full gate runs at the landing), only after main's yes: `bash $L/tools/headcmp.sh KIT` (all replaced files as at the build), `python3 $L/tools/hdrnew.py KIT OLDHEAD` (outside 0), then
    `(cd /tmp; nohup setsid bash -c "bash $L/tools/lowload.sh && bash $L/gate.sh KIT" >> $L/gates.out 2>&1 </dev/null &)`
    Log $L/KIT.land_check.log, end line KIT_<KIT>_GATES_PASS (C_WEATHER_1: 349 s). Then `bash $L/tools/gated.sh KIT`, `bash $L/tools/hashes.sh KIT`, report. A stop: keep the folder, do not start again before you know why.

## c. What may run side by side
| step | side by side for different kits | shared thing |
|---|---|---|
| 1 to 5, 7, 9 to 11 | yes (I ran three to four trials and chains together) | reads wt_cb2_h. rehd.sh (in chain, go) sets wt_cb2_h to the newest head: nobody may leave edits in that tree |
| 6 trycheck.py | writes only tc/KIT, so it should go for different kits; side by side not tried by me | stops while ord/run_all.sh writes |
| 8 chain | yes for different kits, one per kit (chain.lock); more than two together make the machine slow (4 processors) | $L/kt/<KIT> is per kit |
| 12 build | no: one at a time. Locks W.lock, heavy.lock, G.lock are taken by the scripts; put a line in the queue, do not start go.sh or bk.sh yourself | wt_cb2, wt_cb2_g, $L/cens |
| 13 shaseq, presha | yes, not while a build is in the same kit; parts wait for G.lock | wt_cb2_g |
| 15 gate | no: one at a time (GQ.lock, G.lock, gate_slot.sh) | wt_cb2_g |
| editing | queue.txt under queue.lock; STATE.md and ord/BACK.tsv: append one line only | |
So the build queue is the narrow place: about 20 minutes a kit. The swarm wins time in steps 1 to 11. To build two kits of lane 2 at once a second pair of trees AND a second lane folder are needed (see d.); not tried by me.
Limits of main: one build or one gate of a lane next to one of the other lane; wait above load 16; no new build under 2 GB free (lowload.sh does both). Headers fable_string.h, fable_containers.h, fable_map.h: one kit at a time in ORDER.tsv order.
Never `git fetch`, commit or push; never pkill or `wineserver -k`; never edit a script that runs (copy it to $L/tmp/run and start the copy); deletions only with main's word.

## d. What is built into the tools
- Nearly every script sets `L=$S/lanes/CB2` itself; setting L outside does nothing. All agents of this lane can use them as they are, with their own KIT.
- Names of trees are written out in many scripts: wt_cb2 (in lanes/CB2.env, e.sh), wt_cb2_g (go.sh, copychk.sh, wgate_g.sh, prekit.sh ..), wt_cb2_h (trn.sh, rehd.sh, chain.sh). Switches that exist: `TT=` for ktest.sh and try1.sh, `TRE=` for lmod.sh, `CB2_ENV=` for bk.sh.
- `GO KIT RDIR`: any existing rdir file will do; r/C_ONEFILE_1/rdir is the one I use for all kits.
- presha.sh compares with CB1's stages in lanes/CB1/k (block p7).
- The gate lands nothing; it reads codex_review/kits/KIT, which the build has written.

## e. Traps I met today
- Compiler: `struct` against `class` changes a symbol; take the letter of the PDB. A Leaf line must be the whole symbol.
- Explicit instantiation of a class writes many copies; instantiate the one member.
- `// Flags:` lines must equal the catalog; new flags need CATALOG_EDITS.tsv.
- Placement new adds a null test (00a16d50 left its kit for that).
- A shared class wins over a local one, also when the local one stood in the prepared text; check with step 7 before the queue, the build stops on it only after 20 minutes.
- After a new line in a header: step "pin_asserts" runs in rehd.sh (line PINASSERT); asserts that move get `_AT`.
