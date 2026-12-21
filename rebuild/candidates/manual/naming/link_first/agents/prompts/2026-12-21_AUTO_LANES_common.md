# Common brief: the three automatic lanes (GEN5, LF23, TH1), 2026-12-21 23:00

You are one of three agents that finish the **automatic** part of the link-breaking naming work in FableDecomp. The owner's order: "do all
the automatic parts first". Hand work comes later. "Main" is the coordinator.
`$S` = /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad

## Read first, in this order
1. /home/user/FableDecomp/CLAUDE.md (binding rules: byte purity, names, shared headers).
2. rebuild/candidates/manual/naming/link_first/research/auto1/PLAN.md: the measured plan. Sections 3 to 5 and 9 matter most.
3. `$S/lfc/common_brief.md`: rules, in-flight discipline, reporting. Its census and container notes are old; this file wins.
4. tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md, from "2026-12-19 night owner decision" to the end.
5. Your lane's paused state file and its tools (named in your lane brief).
Your rows: `$S/lanes_1221/<LANE>_ROWS.tsv`. They are already claimed for you in your in-flight file.

## Lanes (disjoint rows, worktrees, claim files and kit prefixes)
| lane | worktree | claims | kit prefix | takes |
|---|---|---|---|---|
| GEN5 | wt_gen4 (wt_gen1 as second) | p7_inflight/GEN1.txt | GEN_ | GEN_G01, GEN_B05, 32 self-only renames |
| LF23 | wt_p3_root (= wt_lf3) | p7_inflight/LF1.txt | LF23_ (LF22_ kits keep their names) | the paused LF22 kits, 16 screened generator rows, 8 cleanup generator rows |
| TH1 | wt_mc1 | p7_inflight/PB1.txt | TH1_ (PB1_ kits keep their names) | thin homes, tool change F6, SID thin and decl-move rows, the paused PB1 kits |
Never touch another lane's worktree or claims, `$S/wt_coord`, `$S/wt_census` or /home/user/FableDecomp. If you find a row in two lanes, stop on
that row and tell main.

## State now
- Census refresh 41 is FINAL_OK at 46e2421718 (`$S/census/out/trk/real/NAMES.tsv`). Main refreshes it after landings.
- The landing queue is running the 8 parked kits (LF22_LIST_1, GEN_SO_P1, GEN_B04, LF21_VECOVF_1, GEN_V02, GEN_V01, PB1_TINST_2, GEN_SO_2).
  Never take one of their rows. HEAD moves as they land, so expect HEAD_MOVED and rebuild on it.
- F1 is fixed on FullDecomp: gate step 4 honours the kit's LOCAL_MODEL_CLEANUP.tsv for the exact (address, class) pairs listed. Sync your
  worktree to origin/FullDecomp before you build, so your gate has it. `$S/wt_p2` / `$S/wt_p3` (shared tools) already do.

## Rules for the automatic lanes
- **Screen before you build.** Run AUTO1's screens (`$S/auto1/tools/kitscreen.py`, `probe2.py`, `probe2b.py`, `probe3c.py`, `direction.py`, `testchk.py`)
  first. AUTO1's unscreened kits needed five gate runs each; aim for one or two.
- **Two naming checks the gate does not make** (PLAN F4): never replace a PDB-proven self with an unproven caller spelling; never use a
  spelling that any other address already has as its self in the census.
- **Not allowed yet; the owner has not answered.** Leave these rows alone and do not claim them: Q1 (tier C and D link-fix rows, `gen_*_alias`,
  `gen_tinst_standin`), Q2 (`gen_tinst_madeup`), Q6 (class rename), Q7 (real_name_possible), Q8 (TU-flag restore).
- A row that needs hand work is dropped from the kit with a one-line reason in your STATE file. Do not hand-port in this phase.
- Never weaken, skip or edit a gate. A tool fix goes to main as a patch file with its test, and main commits it.
- Kits of 30 to 60 rows for generator and thin rows, 150 to 200 for generated-name rows. Header-free kits first.
- Two failures of the same call with the same arguments: stop and record it.

## Machine
- 4 cores for three lanes plus the landing runner. At most **one** heavy job per lane, under `nice -n 10`; gates go through `$S/gate_slot.sh`.
- **Disk: about 4.9 GB free, floor 4.0.** Run `df -h /` before each build and gate. Below 4.4 GB: delete your own finished `_work` / gate / object
  dirs. Below 4.2 GB: stop and tell main. No new worktrees or `git archive` trees. Delete only files your lane created.
- Every compile runs under `timeout`. Never run `wineserver -k` or a bare `pkill cl.exe`. Stop only your own processes, by PID.
- Anything longer than 25 minutes: `nohup setsid ... > log 2>&1 < /dev/null &`, then poll with sleeps under 110 s. Never edit a running script.
- Never commit, push, stash, ship or queue. PDB-derived names stay in scratch.

## Reporting
- After each GATES_PASS, SendMessage to "main": `KIT <NAME> — KIT_<NAME>_GATES_PASS`, kit path, base commit, rows, tracker moves, cleanup lines, home
  changes, anything odd. Then carry on without waiting. Main reviews, ships and lands.
- A ruling you need: one paragraph with options and your recommendation. Keep working on something else.
- Keep `$S/lanes_1221/STATE_<LANE>.md` current (kits, drops with reasons, claims, next command) so a successor can resume.
- When your list is done: final report with kits, rows, moves, drops by reason, and tools worth keeping.
