# Codex: the PLAN6 pipeline instructions

Owner, 2026-12-18: the remaining naming work is done "via the new pipeline (symbol map, tools, research, etc)", "include the same
instructions for codex", and "codex can figure out the order for its own assigned work".

This file is the one place that says how Codex works under PLAN6. `plan5/codex/START_HERE.md`, `PROMPT.md` and `RULES.md` stay the
reference for setup, naming rules, the checks and the kit format; where they give an order of families, **this file replaces
it**. `plan5/...` and `plan6/...` below mean `rebuild/candidates/manual/naming/plan5/...` and `.../plan6/...`; every other path is from the repo root. Everything you need is on `FullDecomp`:
you pull, you never push, and you return kits through the owner.

## 0. PLAN7 update (2026-12-18 evening): read this first

`plan7/PLAN7.md` replaces PLAN6's order and producers for the Claude lanes. For you, everything below stays as written, with these
changes:
- **Two Claude producers, not three:** Q1 (PLAN5 lane A, `plan7/queue/Q1.tsv`) and Q2 (lanes C and B, `plan7/queue/Q2.tsv`). Both may
  stage rows of lanes A, B and C. Your units, `plan5/RESERVED.tsv` CODEX lines and your rows stay yours alone, as before.
- **Hand-offs for you** (in `plan7/handoff/`, fold them in where your own order reaches the rows):
  1. `CODEX_C3D970.md`: 0x00C3D970 becomes an Option S thin row of 0x00C3DFD0 (coordinator ruling). The proven body, decision lines and
     evidence are in the file. The same file covers 0x00C3F660 / 0x00C3F7B0. Their tracker agree_pdb name `??0C3DAnimationUtil@@QAE@XZ`
     and the map's `??_7C3DAnimationUtil` at 0x012B5D40 / 0x012B5DE0 come from a propagated label. Those rows are the
     CSalMixerLimiter MMX / SSE2 constructor copies. Read vftable slot 0 and check for a retail scalar deleting body before porting.
  2. `CODEX_BINDER_ROWS.tsv`: 60 Claude records whose binder port needs one of your rows (binder row, record, PDB spelling). Make the
     binder edit in your next kit that touches the row, or release the row by name in your STATUS.md; the coordinator then moves its
     RESERVED line.
  3. Blocker: your C10 row 0x0055A3D0 blocks Claude's 0x0055AC90. Land it, or say in STATUS.md that it is released.
- **Your 148 proposal folders from package 05** (2,735 proposals) are yours to stage. Use kits of up to 40 assignments and send a package
  once it holds three kits or more; the landing queue takes them the hour they arrive. Package 05 landed 10 of 10 kits.
- Status at the replan: done 65.81 %, named including best guesses 70.45 % (`naming/status/SUMMARY.md`). Your units hold 3,535 of the
  4,030 records that have no name in any source. The best-guess route there is the largest single lever left on the named total.

## 1. What is yours

- **Your units:** `rebuild/candidates/manual/naming/plan6/queue/codex.tsv`. Columns `unit`, `route`, `count`, `est_moves`,
  `notes`. 2,542 lines, 4,762 records. It is a **set, not a queue**: the file is sorted by unit name and carries no order.
  - A `class:` or `group:` line is one PLAN5 owner unit. Its addresses are the lines with that `unit` in
    `plan5/assign/codex/*.tsv`.
  - A `module:<family>:0x<band>xxxx` line collects single-record units of one family in one 64 KB address band. Its addresses
    are the lines of `plan5/assign/codex/<family>*.tsv` in that band with an empty `unit` column.
  - `route` is the unit's main route (section 3); `notes` has the mix. `est_moves` is records times a rate: an estimate.
- **Nothing else is yours.** The three Claude producers own the units of `plan6/queue/P1.tsv`, `P2.tsv` and `P3.tsv`
  (PLAN5 lanes A, C and B). The sets are disjoint by construction. `plan5/RESERVED.tsv`, `plan5/SHARED_ROWS.tsv` and
  `plan5/OWNER_UNITS.tsv` keep their meaning (START_HERE section 3): rows and headers reserved for you are yours alone, a shared
  row is staged only after the pending-kit check, another lane's header gets a guarded add-only opt-in at most.
- **Name leads from the symbol map:** `rebuild/candidates/manual/naming/plan5/codex/MAP_LEADS/`. These are decision leads for your records; the folder's own README or header line gives the columns. The symbol map itself is built from the PDBs on the Claude lane and
  is never committed; the leads are what you get from it. A lead at a proven tier (two evidence families, or one family measured
  at 99 % or better with the name in a PDB set) is a decision line as it stands. A candidate-tier lead is a hint: it needs your
  own second source or it becomes a best-guess name with a basis line.
- **Pipeline tools you can run:** `tools/decomp_pipeline/linux_lane/lane_tools/pipeline5/` (its README lists each stage and what
  it needs). Use them in place of any planner of your own.

If `MAP_LEADS/` or `pipeline5/` is missing after a pull, the commit that adds them has not landed yet: work sections 4 and 5 with
the tools named there, which are already on `FullDecomp`.

## 2. The order is yours; the principle is this

1. **Highest moves per gate-minute first.** A landing costs about 2 minutes whatever the kit holds, and the queue is serial. A
   kit of 30 proven renames beats three kits of 5 ports. So: big units and module kits of plain renames before single ports.
2. **Work that unlocks other work early.** A class named once lets every member, vftable and binder of that class follow in the
   same or the next kit (class first). A shared model or a header you own that several units include is done before those units.
3. **Held kits before new kits.** A kit `FEEDBACK.tsv` marks `held` or `stale` is one edit from landing.
4. **No research rounds.** Ten minutes of name search a unit at most. No source and no sensible guess: one LEFT line, move on.

Measured, for calibration: your landed kits moved 20 to 36 records in 122 to 272 s of gate (about 7 s a move). A port kit moves
5 to 12.

## 3. Routes (the `route` column)

| Route | What the record needs | How |
|---|---|---|
| R1 | the name is known and only binder spellings or the name token change | section 4, steps 2 to 5: a pure respell |
| R2 | as R1, but a binder models the callee on a stand-in type | the binder is ported onto the real type in the same kit, or the unit goes back as decisions only |
| A / H | a member port onto `rebuild/include/engine/<Class>.h` (your header: edit; another lane's: decisions only) | hand port, one header per kit; proof per row |
| N | the class has no shared header yet | decisions only for a Claude lane, unless the class is yours and `gen_class_headers.py` gives its header |
| T1 | a template instance with a proven target | one shared model per kit; never a new stand-in type |
| T2 | a template instance with no target | name it only where a source ties the T to the address (**never guess a T**); else it stays a documented stand-in |
| L | a data or vftable name | class first for vftables; the datum's binders all in one kit |
| D | no name in any source | best-guess in the style of the class's PDB-named siblings, one DESCRIPTIVE line each (START_HERE section 4) |
| G, S, HELD, X | compiler-generated, shared stand-in names, held rows, unmeasured | leave: no kit until the coordinator says a pilot passed |

Most of your set is D (3,886 records): class-first best-guess naming in units and module kits. That is the route you landed at
67 % of units in pass 33.

## 4. The pipeline, stage by stage

The same stages the Claude producers run. Stages 1 to 4 need no compiler.

1. **Pull and read.** `git pull --ff-only origin FullDecomp`; read `plan5/codex/FEEDBACK.tsv` and `RIDERS.tsv`. Rerun the tracker
   into a scratch folder (`python3 tools/decomp_pipeline/naming_status.py --out <scratch>`, about 10 s) and skip any record that
   is no longer open: the assign files and `codex.tsv` are not edited when a record closes.
2. **Decisions.** For the unit you picked, write `DECISIONS.tsv` (`address new_symbol basis evidence lane`, lane `CODEX`).
   A `MAP_LEADS` line at a proven tier is copied as it stands (basis `pdb`, or `sdk:vendor signature` for a vendor-library name,
   evidence = the lead's sources). Every other name follows START_HERE section 4.
3. **Check the decisions.** `python3 rebuild/candidates/manual/naming/plan5/tools/decisions_check.py --pending --rows <rows.txt>
   <kit>/DECISIONS.tsv`. A FAIL line is fixed or dropped. Nothing that fails is built.
4. **Route by shape.** `binders` (the row's own symbol already is the name) and `token` (only the name part changes) are
   renames. `signature` (calling convention, access, const, parameter or return codes change) is a port: it changes what the
   compiler emits and needs a proof per row. Keep the two kinds in separate kits where you can.
5. **Apply.** Renames: `plan5/tools/apply_tokens.py` for the tokens, in `rebuild/src` **and** `rebuild/tests`, then
   `tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py` `prep` and `build`. It makes the letters-only
   edits, proves every row (rename equality of the object, or leaf equality for a self respell whose class model changes),
   reverts a row that does not prove, and writes FILES / OWNERS / RENAME / SELF_SYMBOLS / TABLE_CHANGES / EXPECTED_MOVES.
   Ports: edit by hand, then the same `build`.
6. **Per-row pre-proof (do this before you pack, not at the gate).** For every row of the kit:
   - the object under the rename map equals HEAD's object (`coordinator/objeq_rename.py`), or its leaf equals HEAD's leaf under
     the new name (`coordinator/kit/leafeq.py`): about 8 s a row;
   - the row's behaviour test still builds and grades PASS (`recheck.py` with includers, then the strict regrade): a test that
     still defines the old callee is the commonest hold (gate step 3b);
   - no new strong definition of a symbol that landed rows emit as pick-any (gate step 6b: your GameCODAMath hold);
   - `pk_all.py` gains no differing reachable pick-any copy; `vtgate2.py` is unchanged for every object that defines a vftable.
   A row that fails one check leaves the kit and gets a LEFT line. One build round a row.
7. **Pack.** One unit, class or module per kit, 20 to 60 records (20 to 40 where shared rows are involved); a unit is not split
   between kits unless it alone is larger. A kit expected to move fewer than five records is merged into a module kit, not built
   alone. Kit files and README as in RULES.md section 3. Run `coordinator/kit/placeholder_gate.py` on the folder.
8. **Gate.** Run `coordinator/kit/land_check.sh` on the kit in a scratch copy. Its last line must be `KIT_<KIT>_GATES_PASS`, or
   the kit is not sent.

If your setup cannot run a stage (no VC7.1 toolchain for 5 to 8, for example), stop at the last stage you can run and return
the unit as **decisions only** (`CXD_` folder: README with the evidence per name, DECISIONS.tsv, LEFT.tsv, no `stage/`). A Claude
producer applies and proves it. Decisions that pass stage 3 are useful work by themselves.

## 5. Hand-back through the owner

- A package is kits and `CXD_` folders plus one `STATUS.md`. No research archive, no review-only package.
- Folder `rebuild/candidates/manual/pending/2026-12-17_codex_plan5/<KIT>/`, zipped with a `SHA256SUMS`, given to the owner.
  Package size as START_HERE section 5 says, until the owner sets another cadence; small packages go stale less.
- Each kit README states `Base:` (the FullDecomp commit it was built and gated on), the gate's pass line, rows, expected moves
  by status, header claims, and LEFT.
- The coordinator lands each kit through the same gate and writes one line per kit to `plan5/codex/FEEDBACK.tsv`: `landed
  <commit>`, or `held` / `stale` with the failing step and log line. A kit held `stale` twice comes back as decisions only.
- You do not apply a kit to `FullDecomp`, edit a global table by hand, or commit PDB-derived bulk data.

## 6. Stop rules

- A decision that fails `decisions_check.py` is not built. A rename in `plan5/NOT_APPLIED_DISPOSITION.tsv` is not sent again
  unchanged.
- One build round a row or unit; a failure is one LEFT line with the reason, then the next unit.
- Three kits in a row under five moves on one route: change route, and say so in STATUS.md.
- A row in neither RESERVED nor SHARED_ROWS that binds only your addresses: stage it and list it in the README. No request.
- A shared row a pending Claude kit holds, or a header you do not own: decisions only. No hold, no waiting.
- Never write a tool unless it replaces a stage above and the kit it produced comes with it.
