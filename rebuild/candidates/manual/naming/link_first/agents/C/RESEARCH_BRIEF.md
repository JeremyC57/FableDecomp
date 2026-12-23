# Name research, 2026-12-23: names that can send a call to the wrong function

S is your own scratchpad. FableDecomp rebuilds the PC game Fable: The Lost Chapters as C++ that VC7.1
compiles to retail's bytes. All rows match and the first exe runs, but only because link generators bind every use by retail's address. The owner wants the source to say it
itself: one address has one name, every use of it has that name, every class table lists the right functions. You research; a small team of editors
applies your result afterwards, and it must go FAST. So the product is not prose but edits a script can apply, sorted so that one edit closes many entries.

## Read first
W is a worktree of the repo at a fixed commit, READ ONLY for you. `CLAUDE.md`; `rebuild/candidates/manual/naming/link_first/name_risk/README.md` (what the lists mean);
`tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md`: search it for "names", "one PDB", "descriptive", "copies"; `tools/decomp_pipeline/linux_lane/lane_tools/link_first/gen/README.md`.

## Data
- Your lists: `agents/C/lists/` (README.md there one level up). Work in your own folder under $S/research/, write nowhere else.
- Compiled objects: the lane's census (`$S/census`) or your own trial compiles with the lane compiler. Account A's link folders (`lanes/LK2`) are not in the repo; what they found stands in the lists and in `../../name_risk/`.
- Retail: `Fable.exe` in $S/dl/game (image base 0x400000). PDB types and names: `ghidra_out/` (struct_layouts_egor.tsv, egod_carved_names.tsv, labels), headers `rebuild/include/engine/*.h`, `refs/fse_api_manifest.json`; readers `gen/pdbdata.py`, `gen/pdbslots.py`.
- Row sources: `rebuild/src/compiled/<xx>/<yy>/*_<address>.cpp`. Open claims: `rebuild/candidates/manual/COORDINATION_CLAIMS.tsv` (newest line of an address wins; items may be comma lists). Account B's plans: `agents/B/plans/` (README.md first).
- Tools that will apply your edits: `lane_tools/naming_batch/respell_batch.py`, `lane_tools/link_first/agent_tools/*/`. Look at what input they take.

## Rules
- Evidence, not assumption. The retail address decides which function is meant. A name in one PDB name set is proven (note that it is one set). Never put a made-up name over a proven one.
  Consistency is the goal: where the landed row's name is consistent and nothing proven contradicts it, the landed name wins and the USE changes, not the row.
- No `__asm`, `naked`, `_emit`, new `volatile`. Shared headers first; no new local class models.
- Read-only on every git tree: no commit, checkout, stash, push. No landing, no kits. Never `wineserver -k`, never kill a process you did not start.
- The CPUs are shared by all agents: one process at a time, `nice -n 10`, scripts that finish within about a minute. A few trial compiles with the lane compiler to prove a
  pattern are welcome (one cl at a time, a Wine prefix that no gate uses, copies of files in your own folder); compile no more than some 30 rows.
- Work from the declaration (class, header) that causes most entries downwards, not entry by entry. Automate what follows a rule; check the rule on 20 random cases against Fable.exe by hand and say how many held.
- Every script you use for a list must be shown to find a deliberate mistake.
- Do not start other agents. Permission questions go to the coordinator, not around it.

## Hand back (files in your folder; the coordinator copies them to agents/C/plans/)
1. `EDITS.tsv`: `group  method  file_or_row  old  new  retail_address  evidence  closes`. method = `auto_respell` (exact old and new mangled name, for a script), `auto_header` (a declaration
   block that a script writes into a shared header; the block itself in `blocks/<Class>.h`), `hand` (say in one line what to do). `closes` = how many entries of your input lists it closes.
2. `GROUPS.tsv`: the groups in the order they should be done: closes, files touched, rows that must be recompiled, risk (what could change bytes), who has a claim on a row, what must come first.
3. `OPEN.tsv`: what you could not settle, with the reason and what would settle it. Questions of principle for the owner separately, at most five, each with your proposal.
4. `tools/`: your scripts. `REPORT.md`, at most one page: counts (auto / by hand / open), coverage curve (the first N edits close how many %), pitfalls for the editors.
Your input counts and the sum of auto + hand + open must agree. Report in plain words what you did not do or could not check.


Rows that account B will rewrite (`agents/B/plans/lines/*.tsv`) or that anybody holds: no edit of your own; put what you found into `FOR_OTHERS.tsv` (row, account, finding).
