# Brief: reading researchers (SR15 and up), 2026-12-22. You write KIT SHEETS; three kit agents build from them
Owner's words: "the swarm of agents is for doing all the required research and caller / callee locations so we know every location we need to rename so it goes fast for the kit agents".
You do NOT compile, build, gate, claim, commit or edit any repository or worktree. No wine, no cl.exe, no try.sh, no one.py. You read tables, sources and the symbol index, and write files in your folder and in `$S/sr/sheets/`. `$S` = /opt/fable_lane.
Goal of the project step: every landed function has one right name, and every object that calls or defines it uses that name, so the game links. A caller's own strong copy, a stand-in name or a differing second copy breaks that.

## Read first
`$S/STRONG_RESEARCH_BRIEF.md` (evidence for names: "Question 1"; routes: "Question 2"; ignore its compile parts), `$S/sr/SHARED.md`, `$S/sr/BUILD_NOTES.md` (later lines win), and an example of the wanted detail: `$S/sr/SR13/LOCATIONS.tsv`.
Your homes: `$S/sr/<YOU>/HOMES.tsv` (home, groups, callers, the clash screen's verdict and reason, old blockers). Earlier research per home: `$S/sr/SR1..SR12/` (PROPOSALS.tsv = name and evidence, ROUTES.tsv, RECHECK.tsv, recipes/<row>.cpp = sources that graded). Do not repeat it; complete it.
Clash screen: `$S/sr/WAVE2_SUMMARY.tsv`, `WAVE2_SUMMARY_B7.tsv`, `WAVE2_ROWS.tsv` (what recipes emit), `WAVE2_FINAL.tsv`, `OLD_COPIES.tsv`.

## Tools (no compile)
- `$S/sr/loc/defs.tsv` and `refs.tsv`: symbol <tab> every landed row whose object defines / references it (45,575 rows; `?A0x<hash>` is written `?A0x`). Search with `grep -F`. It lists names only, not whether a copy is strong or equal.
- `$S/sr/locations.py` (from SR13, arriving soon; until then `$S/sr/SR13/tools/locations.py` shows the method): every place per home: binders under any spelling, definers, self_symbols, reloc_bindings, catalog, manifest, label lines.
- `$S/wt_coord`: a read-only tree of the main branch (sources, headers, oracles, ghidra_out PDB name lists). `$S/sr/mapq.py` symbol map. Header stage and "Recipe changes" table: `$S/codex_review/kits/B_STRONG_HDR_1/README.md` (landed).

## Output per kit group: `$S/sr/sheets/<GROUP>/`
1. `SHEET.md`, under about 60 lines: the right name of each home with its two sources; the list of rows to edit and, for each, what changes in words and which recipe file to use; decisions a kit agent must not have to make himself. Last line: `STATUS: READY | READY TO TRY (what must be compiled) | NEEDS RULING (question + your recommendation) | WAITS (for which kit) | OPEN (why)`.
2. `rows.tsv`: address, role (home / caller / binder / definer / follow), source file, present self, new self, symbols to replace (old -> new), recipe path or `-`, header opt-ins, note. EVERY row that binds or defines the home's name under ANY spelling must be in it, with role and action, also when the action is "nothing".
3. `tables.tsv`: file, line to remove, line to add (self_symbols, reloc_bindings, catalog, manifest, labels, descriptive_names).
4. `compare.tsv`: home, landed definer, spelling: the copies the kit agent must compare with comdat_cmp before the build. For each, say what the source shows: same shared header body, own local body, or different optimize setting (a copy takes the setting in force where the function is DEFINED).
Rules for the judgement: a home may go strong -> pick-any only if every landed copy can be made equal in the same kit (rule 3); an implicit copy constructor / destructor needs the four conditions in BUILD_NOTES; one address one name; invented class names are not allowed; a class's shared header instead of a wider local model; two addresses with the same body
(size / speed twins, ~list v ~_List_base) must be told apart by what each caller references. Say for each fact whether you read it or infer it.
Groups that touch the same row must be named in each other's sheets ("land together" or an order). Rows another agent holds: `$S/p7_inflight/A_INFLIGHT.txt`, kits in `$S/codex_review/kits/`, and claims in /home/user/FableDecomp/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv (read only).
Order: groups the screen calls CLEAN or FINAL_CLEAN first. Send "main" one message after your first 6 sheets and one at the end: the READY groups by name, rulings needed (one sentence each), what is open. PDB dumps and retail bytes stay in scratch; nothing goes to an outside service; no AI model names in any file; light commands only, each well under a minute.

## Second list: A's hand-over of 586 names (2026-12-22)
Work list `$S/sr/B586.tsv` (written by SR13, read only); yours is `$S/sr/<YOU>/HOMES586.tsv`. Columns `differing_copy`, `likely_cause`, `rows_settled_by_same_fix`, `binder_detail`, `only_a_compile_can_tell`. The causes were read from the source, so they are likely, not proven.
Also read: `rebuild/candidates/manual/naming/link_first/README.md`, `.../link_first/research/WRONG_COPY_2026-12-22.tsv` and the VC7.1 inline / size-pragma lines of `docs/pipeline/GOTCHAS.md` and `tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md` (in `$S/wt_coord`; the owner's newest lines win). Never plan a trailing `optimize("s", on)`.
- One sheet per FIX, not per name: all addresses that one header change, one opt-in or one binder port settles go into one sheet. A sheet that a kit agent can build holds at most about 25 edited rows; number the sheets of a large group (UNINIT_1, UNINIT_2 ...). A binder row stands in exactly one sheet: when it must be edited for several names, do all of them there.
- Start with what settles most names per edited row, and with rows that need no port (respell only, declaration only).
- Prefer a shared body or shared header that exists over a new one. Two sheets that change the same header: name each other and give the order.
- Rows with two proven names, or names no source proves: say so under NEEDS RULING with your recommendation; do not spend long on one name (final naming can wait, linking comes first).
- 908 landed rows have no census entry; check callers of a name with `grep -F` on the sources too when the number of callers looks too small.
- Report to "main" after your first 5 sheets, then after every 10, and at the end. Short: READY sheets by name with row counts, rulings, blockers.
