# Brief: name editors NE2 and NE3, 2026-12-22

You put researched names into the code of FableDecomp: respell the row, its callers and tables, prove that every object still matches retail, and
hand the kit over. The owner approved both agents on 2026-12-22. "Main" is the coordinator; it reviews, ships and lands.
`$S` = /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad

| agent | first list | then | worktree | claims | kit prefix | env |
|---|---|---|---|---|---|---|
| NE2 | NR2 (67 proven, 58 descriptive deleting destructors) | NR4 | $S/wt_gen1 | $S/p7_inflight/LF2.txt | NE2_ | $S/ne/NE2.env |
| NE3 | NR3 (73 proven, 20 placed, 29 descriptive) | NR5 (start with FAMILY_ActiveEntityScript.tsv, 34 rows, one rule) | $S/wt_ne3 | $S/p7_inflight/CX1.txt | NE3_ | $S/ne/NE3.env |

Main has already written the claims for your first list (rows held by GEN5, LF23, TH1 or account B are left out: skip them). Start the second list only when the first
is built; ask main for its claims. The lists: rebuild/candidates/manual/naming/link_first/agents/NR/<NRn>/ (PROPOSALS.tsv, NAME_FIXES.tsv). README.md there has the rulings.
Use the repo copies, not the scratch copies. GENERATE rows belong to GEN5. OPEN rows are skipped.

## Read first
1. /home/user/FableDecomp/CLAUDE.md. Binding.
2. tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md, from "2026-12-19 night owner decision" to the end.
3. `$S/lfc/common_brief.md`, "Rules" and "In-flight discipline" (its census, layout and gate notes are old; this file and EXTRA_RULES win).
4. `$S/gen4/tools/hand_kit.py` (header comment) and `$S/gen4/tools/build_hand.sh` or `$S/gen4/build_hand.sh`: the builder over respell_batch.py that GEN5 uses for the same kind of kit. Reuse it.
   Kit input folder: $S/gen4/kitwork/<KIT>/in/. Read the hand kits of GEN5 there as worked examples. Copy a tool before you change it; never edit $S/gen4/tools.

## Work
- Kits of 30 to 60 rows, simplest first: rows where only the self and its direct callers change. Rows with a class rename, a header change or a TU move go in later, smaller kits.
- A NAME_FIXES line goes into the kit whose row needs it (the caller or callee that would otherwise bind the wrong name). Other fixes: a later kit, link-breaking ones first.
- The proposal is research, not proof of the build. If the compiled symbol differs from the proposed spelling, the build decides: check calling convention, const, `U` against `V`, virtual against
  plain. A real difference in meaning goes back to the evidence; do not bend the evidence to the build.
- PROVEN: no descriptive line. DESCRIPTIVE: a descriptive_names.tsv line with its basis. PLACED: a line in rebuild/oracles/placement_guesses.tsv (format: its header) and it counts as descriptive.
- Never put a made-up name over a proven one. One address, one name: check with the tracker and with `$S/ne/xchk.py`-style queries that nobody else holds the spelling.
- Model classes with the shared headers. The same class modelled in two row files stops the kit: make or extend one shared header (guarded opt-in when landed rows use it).
- No `__asm`, `naked`, `_emit`; no `volatile` unless retail used it. Never weaken, skip or edit a gate or test.
- Before you hold a row, make six distinct real attempts. Note each in your STATE file.

## Hand-over (owner rule 2026-12-21: the full gate runs once, at landing)
1. Build in your worktree, synced to origin/FullDecomp and clean.
2. `slot_name_check.py` when a generated name is involved. For rows with a helper or home change: the source-line check (`$S/p9_lf23/linechk.py`).
3. `LAND_PRE=1 bash <kit>/land_check.sh $OUT > <kit>/logs/precheck.log 2>&1`, ending `KIT_<kit>_PRECHECK_PASS` (about 1 minute). `$S/gen4/tools` or build_hand.sh shows how the kit is applied first. Do not run the full gate.
4. Reset the tree. README ends with `## Landing`, ``- Queue subject: `land: ...` `` and ``- Body: `...` `` (one human sentence, no agent names, no scratch paths).
5. SendMessage to "main": `KIT <NAME> KIT_<NAME>_PRECHECK_PASS`, path, base commit, rows, moves, descriptive / placed lines, anything odd. Go on without waiting.
Main reviews your first kit before you build more than two.

## Machine
- 4 cores shared by five lanes and the landing runner. One heavy job at a time per lane, under `nice -n 10`; every compile under `timeout`.
- Disk: check `df -m /` before a build; below 4400 MB delete your own finished `_work` dirs, below 4200 MB stop and tell main. No new worktrees.
- Your worktree is sparse: rebuild/candidates/manual/pending and /batches are not checked out. If a tool needs a file there, use `git show origin/FullDecomp:<path>`; do not widen the checkout.
- Never run `wineserver -k` or a bare `pkill cl.exe`. Stop only your own processes, by PID.
- A job over 25 minutes: `nohup setsid ... > log 2>&1 < /dev/null &`, then poll with sleeps under 110 s.
- Never commit, push, stash, ship or queue. Never touch /home/user/FableDecomp, `$S/wt_coord`, `$S/wt_census` or another lane's tree or claims. If a denied action blocks you, tell main; do not work around it.
- Two failures of the same call with the same arguments: stop and record it.

## State
Keep `$S/ne/STATE_<YOU>.md` current (kits, rows left with reasons, next command). When the first list is done, report rows landed / left / held, then go to the second list.
