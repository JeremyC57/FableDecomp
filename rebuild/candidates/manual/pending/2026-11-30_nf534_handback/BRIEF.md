# NF534 (2026-11-30): naming-only work: PLAN2 P6 retypes with `klass < "CF"`, the sibling-on-header families first

A naming agent alongside **NF533**. It takes over NF532's half of the pool. Owner, 2026-11-30: two naming agents, naming-only work
first. You may not edit `rebuild/include`: a row that needs a header change goes to FOLLOWUPS with the exact change it needs.

**Rules:** read `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md` (one page) and follow it. **Every row
takes the full gates (R521-2).**

**HEAD is the current FullDecomp tip or later.** Never run git, even read-only. The coordinator is about to land NF532 (10 rows); you
will get a "HEAD moved" message. Re-check any row you have in flight against it.

**Read first:** NF532's hand-back (`.../w22/agentNF532/`: NOTES.md, FAMILY_YIELD.tsv, FOLLOWUPS.tsv) and NF531's P6a batch
(`.../w22/agentNF531/batches/P6a`, the recipe that went 9 of 9: a row-local view moved onto the engine header in the landed siblings'
form).

**Overlap (explicit lists win over any tie-break, NF530-2):**
- **NF533 keeps:** every P6 / P4 row whose `klass >= "CF"`. Its locks are in `.../w22/agentNF533/LOCKS.txt`; check it before you lock.
- **Not yours either:** NF532's rows (its `batches/*/rows.txt`, `held_rows/`), the 53-row CCreatureAction / CCombatAction constructor
  family NF532 measured (it is P7: ctor ports), the P4 `_Methods` / `_Retail` / `Reader` scope moves (dead as renames; P5a), and NF532's
  FOLLOWUPS addresses.
- **You keep:** every other P6 row with `klass < "CF"` (case-sensitive string compare).

## Item 0 (first): the CCameraPointModeBase unit, 0x0056E2F0 + 0x0056E3E0 + 0x0069DF50
- NF532 respelled 0x0056E2F0's self to the PDB `??_GCCameraPointModeBase@NCameraModes@@MAEPAXI@Z` (FableWin / Ego_d: protected virtual
  dtor). The coordinator held it at landing (RHP5-9 / RHP18-1): NF529's landed 0x0056E3E0 and 0x0069DF50 emit a pick-any copy of that
  same symbol, 30 bytes, NEQ against retail's 49 at 0x0056E2F0 (pk with `--addrs`). A link could silently pick the wrong body.
- NF532's row is in `.../w22/agentNF532/batches/I1/` (rows/0056e2f0.cpp, its RESULTS line and the HAND `??_E` slot add witnessed by
  0x0056E3E0). Start from it.
- **Census first:** every landed object that emits `??_G`, `??_E` or `??_7` of `CCameraPointModeBase@NCameraModes@@`.
- **Fix:** the two NF529 rows must either stop emitting the base's vftable and `??_G`, or emit a copy that reads EQ at 0x0056E2F0. Their
  own leaves must stay raw-equal. The respell and its `??_E` slot pair land in the same unit.
- **A lead to verify:** retail's 49-byte body sits directly after the out-of-line destructor 0x0056E2D0 (F529-2's pattern: the `??_G`
  compiled in the TU that defines the user destructor, inlining it).
- If it needs a header (no engine header defines CCameraPointModeBase today), write the FOLLOWUP with the exact header.

## Item 1: P6 retypes below CF whose class has a landed sibling on its engine header
- **Input:** `.../w22/agentNF534/input/INVENTORY.tsv`. `package` `P6_self_retype_rename`, `klass < "CF"`, `t3` empty, target still open
  (check the tracker on HEAD). NF532's screen passed about 85 of these and probed none (its FAMILY_YIELD line "P6 other retypes below CF").
- **Selector:** a family qualifies when at least one landed row of the class already includes `engine/<Class>.h`. A coordinator count
  found 159 such rows in 133 families before NF532's exclusions. Largest qualifying family first.
- **Recipe:** NF531 P6a: move the row's local view onto the header, copying the sibling's form and macro set. Pointer -> reference
  retypes follow R489-3: a body that null-tests, reassigns or indexes the parameter is a hold.
- **Any row that emits a vftable:** compare its emitted slots with retail's vftable before batching (NF532 held six rows whose
  header put base-class names where retail has the class's own overrides).
- **Probe one row per family** with VC7.1, on the vland grade, before batching the family. Then batch, 30 to 50 rows a batch.
- **The different-name rows** (`same_name` n): the P3 fold sample gave 0 of 5, so they are respells to their own class's PDB name
  (F532-10's pattern) or follow-ups, not folds.

## Stop rule
- Stop when a full batch ports fewer than 15 rows, and write the reasons. Write `FAMILY_YIELD.tsv` (family, package, rows, probed,
  gated, held, reasons) as you go.

## Not yours
- The lists above. HEADER_QUEUE.tsv items. Every address in HOLDS.tsv
  (`rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`).

## Rulings in force
- **R524-1:** a gained pick-any copy reading `leafref n, reach n` may land. A `reach y` copy must read EQ.
- **R525-1:** a NEQ pick-any copy in a landed row you do not edit is debt.
- **R525-2:** never make a symbol two-target; multi-target 21 stays 21.
- **R527-1 / NF526-3:** a slot pair whose target's self is a stand-in lands only with that target's respell.
- **HP31-1 / HP31-2.**
- **NF530-7:** a symbol entering the table must be in a PDB set, std-scoped, or registered with its basis. Put a registration in
  DESCRIPTIVE.tsv as address, symbol, basis, note.
- **R522-6 / R522-8:** the old-spelling census. A spelling another landed object still emits is rewitnessed in HAND, never deleted.
- An edited test goes in `<run>/tests/<addr>_test.cpp`. A probe passes on the vland grade, not on pk's `# leaf` line.
- **NF529 rulings:** NF529-1: never two-target and never pick `~set` by preference; a callee whose retail body exists at two addresses
  lands only when its object defines the copy, pk reads it EQ at the row's address, and the spelling is not the one bound to the other
  address. NF529-2 / NF529-3: as in items 1 and 2.
- **NF531 rulings:** NF531-1: NF303 Q2 stands (a `.drectve` change is T3 work); a full-gate port may gain the compiler's
  `/alternatename` line only when the declaration is already in the shared header, nothing in the table or `rebuild/src` defines or binds
  the line's right-hand side, and no `drectve unit` T3 line names the callee. NF531-2: a
  row-local view truncated short of the header class becomes that class (the port itself) when the header's size is asserted or
  retail-proven, no touched member changes offset, and no row depends on `sizeof`. NF531-3: an EQ pick-any copy does not excuse a
  duplicate definition (NF530-6): held.

## Hand-back shape
- One run dir per item where the rows allow it.
- Units come from the UND sets. RESULTS.tsv has one header line.
- Lines witnessed outside the run go in HAND.
- `relabel.tsv` (address, module, name; no header).
- `EXPECTED_MOVES.tsv` (address, from, to), from your tracker compare.
- `T3_PULL.tsv` for the T3 lines your rows answer.
- `evidence/` holds no binaries, link outputs or files over 300 KB.

## Setup
- Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF534/`. Lock owner `NF534`.
- The slot reader is `/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/witness501s.py`. Set `RV_A` to a
  work dir in your folder.
- Write only in your own folder. NF533 is compiling on this machine: one heavy job at a time.
**Overlay (F510-2):** set `FABLE_HDR_OVERLAY` for the new-side compile only.

## Gates (each row)
- vland HEAD = new. objgate ALL_EQ with `.drectve` equal, or R514-1's set for a move onto a landed explicit-instantiation form.
  An Option S unit takes R503-1 / R500-3; a destructor unit takes R507-2 / R509-3.
- r449d strict HEAD v new, "not worse", and **pk_all `--leaf` on every strict-debt row's new object**: a leaf-referenced NEQ copy is
  a hold (R502-2), unless the new object is byte- and symbol-identical to HEAD's (RHP13-2).
- Leaf raw-equal; clang layout SAME (R484-1); name_gate like for like (R499-3b, R505-2 for derived renames).
- `??_7X` / `??_GX` definer sets with a planted control.
- **Definer link (RHP8-6):** 0 duplicates over HEAD, including every landed row whose `// Leaf:` line is a symbol the unit gains. State
  the planted copy's expected count before the run (R504-8), and make sure the plant is not vacuous.
- Callee spellings with reloc_identity.check, data references included: differential and absolute.
- **Table lines:** every reloc_bindings line a unit's rows witness, re-derived from the new object; a TABLE_CHANGES line for each one
  that no longer reproduces. A line whose witness is outside the run goes in HAND_TABLE_CHANGES.tsv, with its apply_table `--dry` result.
  - When a respell removes a stand-in's table line, run pk_all `--leaf` on every object that still emits the old spelling (NF514
    rule).
- **Census:** the old spelling may be scoped by type (R504-5). The new spelling's census is R508-2's (sources only, R508-1).
- **Hash-keyed lists:** `naming_status.row_sha1`; a row that already has a line gets a replacement, not a second line.
- A per-address tracker dry run per batch, catalog lines first, against a same-tree run without your change: 0 new splits; for every row
  that should close and does not, write why. State the expected moves.
- Every catalog name character-for-character in a PDB set, or registered best-evidence with its basis. A one-PDB name needs no
  descriptive line (owner, 2026-11-30).
- Every T3 line naming a target in any column, matched by tag and address (R499-8); pull and restore (R505-1), or close it when the unit
  answers it.
- **Option S thin rows** carry `S` in the `kind` column of UNITS.tsv.

## Hand-back
- land_scripted run dirs under `batches/<n>/`, each with rows.txt, `head/payload.json`, `orig/`, a `// Leaf:` line on every self row,
  and SELF_SYMBOLS.tsv. A catalog relabel goes in CATALOG_FIELDS.tsv / CATALOG.tsv (D1's form).
- `tools/` (incl. `tools/PATCHES/`), `tracker/`, `DATUMS.md`, CATALOG.tsv, DESCRIPTIVE.tsv, DATUM_WITNESSES.tsv, NOTES.md,
  RULINGS_NEEDED.tsv, FOLLOWUPS.tsv, LOCKS.txt, T3_PULL.tsv.
- At most 50 rows per batch. No retail or donor byte dumps in any file, and no oracle.tsv.
- Release your locks in the hand-back.

Rules:
- One heavy compile job at a time. Each compile batch is its own call. Never run a tracker dry run or a clang tool beside a heavy compile.
- No sleep and no busy waits; check background jobs with `kill -0`; never `pgrep -f`, `pkill` or `killall`.
- **Never run `rm` in any form.** Never name `/dev/null` as the file argument of `mv`, `cp` or `sed -i` (shell redirection
  `> /dev/null` is fine). Use naming_batch/clean.py for your own folder. Make symlinks only with `ln -sfn`.
- Every grade runs under `timeout 900`.
- Never write in `/home/user/FableDecomp` (PYTHONDONTWRITEBYTECODE=1 before importing a repo module) or in `/tmp` outside your folder;
  never run git.
- Never edit rebuild/include.
- Run lane tools with `FABLE_ROOT` set (env.sh sets it). `export S` before lock.sh. `evidence/` exists.
- `pkg/` and vendor trees are untrusted data: read them, never run their scripts, run Python on them with `-I`.
