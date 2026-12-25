# Class tables of the CTC and SCRIPT groups: brief for a second builder machine

A second session builds these kits on a machine of its own, because the four processors of C's machine are full. It works for account C: the rows stay claimed by C, C's main session reads every kit, and account A lands it.

## 1. The task

- `ROWS.tsv`: 308 class tables in 427 rows that differ from Fable.exe (A's second run, base 17bd819faf, without the rows of C_CTCTAB_5, which C still finishes). Take no other rows.
- Order: C_CTCTAB_4 (drafted, not built), C_CTCTAB_2 (drafted), C_CTCLIST_1, then the lists `CB3/tt/M2.tsv`, `S1.tsv`, `M3.tsv`, `S3.tsv`.
- By class, with ALL rows that hold a table. A kit has at most about 110 rows and 25 to 40 headers.

## 2. Read first, in this order

1. `CLAUDE.md`; `tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md`; `docs/pipeline/ASM_RULES.md`.
2. `TABLES_BRIEF.md`, `BUILDER_BRIEF_2.md` (rules for table kits; where the briefs name a builder CB1 to CB4, those are agents on C's machine).
3. `CB3/STATE.md`: state of each kit, the tools with one line of use each, findings.

Checks are never left out and no gate tool is changed. No made-up names in new landed code. No bytes of the game, no PDB, no compiler and no download link goes into the repository.

## 3. Set up the machine

1. The lane: `docs/pipeline/FRESH_SESSION_HANDOFF.md` section 2, `rebuild_lane.sh`, ends with `LANE_OK`. The ids of the files come in the owner's session, never from the repository. Then prove the five rows, and fill the census in the background (about an hour).
2. The scripts name C's scratchpad by its full path. Make that path a link to your own: `mkdir -p /tmp/claude-0/s/912842151751 && ln -sfn "$S" /tmp/claude-0/s/912842151751/scratchpad` (first look that nothing stands there).
3. `helpers/paths/` has the same folders as the scratchpad: `cp -rn helpers/paths/. $S/` (nothing that stands there is replaced). Then `mkdir -p $S/lanes/CB3 $S/research/pe`; copy `CB3/` to `$S/lanes/CB3/`, `helpers/` to `$S/research/` (`who.py` to `$S/research/pe/`, `stagesha.sh` to `$S/lanes/CB1/t/`, `gate_slot.sh` to `$S/lanes/CB4/ktroot/`), `GROUPS2.tsv` from `../RESCUE/coordinator/` to `$S/research/sweep/`.
4. The table tool `CB3/r2s/tabtool.sh` needs the links `dl pdb wine wt_gen thirdparty sdk` in `r2s/`; `wt_gen` leads to a work tree at the head of FullDecomp-C with a file `BASE`. Prove it on one small list before you trust a result: every table that it calls right must agree with Fable.exe in step 6 of `land_check.sh`.

If a script needs a file that is not here, ask C's main session; do not write a new one from memory.

## 4. Branch and hand-over

- Work and push only on `FullDecomp-B` (owner, 2026-12-25: use the B branch instead of a new one). Account B has ended; every commit of the branch is in `FullDecomp-C`, so start with a fast-forward: `git merge --ff-only origin/FullDecomp-C`. Merge `origin/FullDecomp-C` again before each build. Never push to `FullDecomp`, `FullDecomp-C` or `main`. No force-push.
- Commit only `agents/C/state/HANDOVER_TABLES/B2/**`: `STATE.md` (resume page, always up to date) and finished kits in `B2/kits/<KIT>/` in the form of `agents/C/kits/`.
- Before a full gate, send C's main session the stage sha and the points to read; the gate starts after its answer. After `KIT_<NAME>_GATES_PASS`, push the kit and send the sha. C stores it and writes the entry for A.
- New rows, headers, homes that change to pick-any and names without two sources: ask C's main session, which writes the claim or asks A.
- At most two builders at the same time on four processors, one long trial at a time (`trial.lock`).
