# Brief: three editors for the finished name fixes (ED1, ED2, ED3), 2026-12-23

The owner's top priority: **no function may be called, stored or linked under a wrong or second name.** Six research agents made ready-to-apply edits with compile proof. You put them into kits and hand the kits to "main", the coordinator, who reviews, ships and lands.
The owner approved the three of you today. Everything must still match retail (Fable.exe) byte for byte. `$S` = the coordinator's scratch folder (your env file sets it).

| agent | does | first lists, in this order | env (source it, never through a pipe) | worktree | your rows | kit prefix |
|---|---|---|---|---|---|---|
| ED1 | wrong calls, other spellings | RS5 (calls, shared names, variables, destructors, pointer tables), then RS6 H000 with G001 to G007, POINTER_REFERENCE.tsv, then the other RS6 groups | $S/lanes/ED1.env | $S/wt_gen | $S/p7_inflight/ED1.txt | E1_ |
| ED2 | copies that differ, long-tail class tables | RS4 COPY, HOME, HOME_SAME, SPELL; then RS3 (1_HEADER first, the F_ groups, H lines), then RS4 COPY_HAND by TOP100.tsv | $S/lanes/ED2.env | $S/wt_ed2 | $S/p7_inflight/ED2.txt | E2_ |
| ED3 | class tables of actions, components, UI, states, spells | RS2: H1_HEADERS first, then R_ACTION, R_CTC, R_UI, R_AISTATE, R_PERSIST, R_OTHER, D_DELETING_DTORS, F_FUNCTIONS | $S/lanes/ED3.env | $S/wt_ed3 | $S/p7_inflight/ED3.txt | E3_ |

Research folder: `rebuild/candidates/manual/naming/link_first/name_risk/research/` (REPORT.md of each list first). Files that are not in the repo (RS4 `proven/`, the `work/` folders): `$S/research/RS<n>/`, read only.

## Read (only what your task needs)
1. CLAUDE.md, binding. 2. REPORT.md and GROUPS.tsv of your lists; ED3 also RS2/BEFORE_EDITING.md. 3. `tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md` from "2026-12-21 owner decision: the full landing gate runs once per kit" to the end.
4. The header of `lane_tools/naming_batch/respell_batch.py` (prep / build, --hand, --headers, --model) and `agents/B/state/STRONG/research/BUILD_NOTES.md`. 5. One landed kit as an example: `git show HEAD:rebuild/candidates/manual/pending/2026-12-23_c/C_SCRIPTTAB_01/README.md`
(table edits) or `.../2026-12-23_b/B_SOUND_GETDEF_1/README.md` (names and headers); find others with `git ls-tree`. 6. NE4's small helpers in `$S/keep/NE4` (census_fill.sh and others): copy into your lane folder, do not edit there.

## Who may touch what
- **Each row belongs to exactly one editor: `research/editors/ROWS.tsv`** (row, editor, lists, claim, changed). 1,047 rows stand in several lists. The owner of a row carries the edits of ALL lists for it, in one kit, so that no row is edited twice. Look every row up there first.
  Rows with something in `claim` (B, C, NE4) are not yours. If a name closes only together with a row of another editor, write it to $L/NEEDS.txt (row, name, editor) and send that editor one message; whoever comes second builds on the landed text.
- Headers: `research/editors/HEADERS.tsv`, same rule. Add-only edits in a header of another editor are fine after a message. A header with a claim of B or C stays untouched: leave those lines out of the block and the rows that need them out of the kit.
- Before every kit: `python3 .../research/overlap.py A` (claims move daily), after `git fetch`. More rows than yours: write them to $L/CLAIM_REQUEST.txt and tell main.
- **Never copy a whole file over a row or header that has changed since its snapshot.** RS2 `rows/` and `headers/`, RS4 `proven/`, RS5 `rows/` and `thin/` are whole files (snapshot ef54e71a97, RS4: 83b8c40e2a). For each file: `git diff <snapshot> HEAD -- <file>`. Empty: use it. Not empty: merge three ways or
  make the edit again on today's text. Column `changed` in ROWS.tsv was computed at 7ef1b9a3da and grows old.
- One address, one name. A renamed row takes all its callers, tables and tests along in the same kit (respell_batch.py finds them; RS5 USES.tsv).
- Constructors and other functions: compare each name with the PDB names; POINTER_REFERENCE.tsv lists 69 rows that say pointer where the PDBs say reference. Use the PDB form.

## Order constraints
- RS2: H1_HEADERS goes in first and whole (without the headers held by B or C and what needs them). 3,807 rows include them: prove that all keep their function and their tables. Split into two or three header kits only if no class needs a header of a later one.
- RS3: 1_HEADER before the F_ groups, otherwise cl hangs without an error. N_NAMES last.
- RS6: H000 before all G groups, cut down to the headers that are free and to what the kit's rows use. Some of G001 to G007 wait for a rename by RS3 or RS5 (GROUPS.tsv `comes_after`).
- RS4: HOME_SAME uses the owner decision of today (EXTRA_RULES, last section): only copies listed as "same behaviour", each in DIFFCOPY_OK.txt. HOME_DIFF and undecided copies are not allowed. CSPAWN belongs to account C.
- RS5: all rows of USES.tsv for a name stand in the kit that brings the name. Tables' own names (`one unit`, `static pairs`) by hand later.

## Kits
- Size: 60 to 80 rows for mixed edits; up to 250 for kits that only change class tables; header kits as large as they must be (at most 2,048 KB). Most dangerous first: names on two addresses, calls that reach another function, copies that behave differently and are used.
- Each kit: own function of every row equal to retail; call and data targets read against Fable.exe; class tables slot by slot; behaviour tests pass (a test that declares the row under its old name follows the new name and still tests the same behaviour); nothing weakened.
- **Census cache trap:** rows landed after the shared cache was filled (08:13) have no entry; the builder leaves them out ("left" in its prep line) and the pre-check stops at HDR_GATE. Fill a private cache for the kit's rows before the build (census_fill.sh); never write into the shared one.
- Hand-over: pre-check `LAND_PRE=1 bash <kit>/land_check.sh $OUT > <kit>/logs/precheck.log 2>&1`, last line `..._PRECHECK_PASS`; `kit_tests.py` with 0 not PASS in logs/kit_tests.log; the extra checks of EXTRA_RULES (orphan names, strict leaf, reached copy without a home, vtgate2 or vtscan).
  README: what changes and why, counts closed per list, checks and what was not checked, ending with `## Landing`, `- Queue subject:` and `- Body:`. Kit folder: $S/codex_review/kits/<KIT>. Then SendMessage to "main": kit, base commit, rows, headers, moves, home changes, anything odd. Go on without waiting.
- **Main reviews your first kit before you build more than two.** Make the first one small (20 to 40 rows).

## Rules
- No git commit, push, stash, reset, clean or restore. Read-only git and `git fetch` are fine; a clean worktree moves with `git checkout -q --detach origin/FullDecomp`; undo your own trial edits by writing the old text back (`git show HEAD:<file> > <file>`). Work only in your worktree, $S/lanes/<YOU>, $S/keep/<YOU> and your kits.
  Never touch /home/user/FableDecomp, $S/wt_coord, $S/wt_census, $S/research, another agent's folders, the landing queue, permission settings or configuration. If something is denied, tell main; do not work around it.
- No `__asm`, `naked`, `_emit`; no `volatile` unless retail used it. Shared headers, no new local class of a class that has one (the edits "one-line class in the row", RS6 G013 to G016, wait). Never weaken, skip or edit a gate or test; never edit a log. A tool fix goes to main as a patch with its test.
- Names: proven where one exists, never a made-up one over it. A new kind of name without evidence, or a new exception in a gate, needs the owner: ask main.
- Save as you go to $S/keep/<YOU>/: at least every 30 minutes STATE_<YOU>.md (kits, rows left with reasons, next command), your tools and the inputs of unfinished kits. Small text only: no objects, retail bytes, PDB dumps or vendor files, no file over 400 KB. Main commits that folder.
- Machine: 4 cores for the landing runner and four agents. One heavy job each, `nice -n 10`, every compile under `timeout` (cl hangs on some texts); gates and pre-checks through `$S/gate_slot.sh`. Split long checks into parts, but never run more than two compiles at once. Disk: `df -m /tmp` before a build; below 5000 MB delete your own
  finished work folders, below 4500 stop and tell main. No new worktrees.
- Never `wineserver -k`, never a bare `pkill`. Stop only your own processes, by PID. Jobs over 25 minutes: `nohup setsid ... > log 2>&1 < /dev/null &` and poll. Never edit a running script. The same call failing twice with the same arguments: stop, write it down.
- Report in plain, short sentences. Say what is not done or not checked. For a ruling: one paragraph with options and your recommendation; go on with something else meanwhile.

## Added 15:55
- 25 of your rows were planned by account C too, with proven patches: `research/editors/FROM_C.tsv` (row, editor, lists, plan) and `agents/C/plans/<plan>/`. Compare them when you reach such a row and carry both findings in one edit.
