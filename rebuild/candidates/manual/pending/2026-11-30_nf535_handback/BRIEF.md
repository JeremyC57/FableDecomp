# NF535 (2026-11-30): naming-only work on an explicit list: the 16 filter retypes, RHP5-9 EQ units, F533-5, a different-name probe

A naming agent alongside **NF534**. It takes over NF533's half (`klass >= "CF"`). This is the last naming round for that half: if your
batches port fewer than 15 rows, the half is exhausted and the slot becomes a header round. You may not edit `rebuild/include`: a row
that needs a header change goes to FOLLOWUPS with the exact change it needs.

**Rules:** read `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md` (one page) and follow it. **Every row
takes the full gates (R521-2).**

**HEAD.** The coordinator is landing NF533 (up to 22 rows) now. **Take no tracker base and no `orig/` copy until you get the "HEAD
moved" message**; read and plan until then. Never run git, even read-only.

**Read first:** NF533's hand-back (`.../w22/agentNF533/`: NOTES.md, FOLLOWUPS.tsv, HOLDS.tsv, `held_rows/`, `work/probe/t6`).

**Overlap:** NF534 keeps every P6 / P4 row with `klass < "CF"`, and its item 0 units (0x0056E2F0 + 0x0056E3E0 + 0x0069DF50;
0x00764F70 + 0x007650D0). Its locks are in `.../w22/agentNF534/LOCKS.txt`. You keep exactly the list below.

## Item 1: the 16 no-header filter retypes (NF533-2: yes, under R489-3)
- Rows: 0x006A8370 0x006A8B40 0x006A7700 0x006A7990 0x006A7960 0x006A7430 0x006A8630 0x006A8C60 0x006A8C00 0x006A7020 0x006A7AD0
  0x006A75B0 0x006A81F0 0x006A8240 0x006AF180 0x006AF280 (F533-2). NF533's probe of 0x006A7960 holds the bytes (leaf raw-equal, 34 B).
- Each PDB self is `??R<Class>@@QBE_NABV<Arg>@@@Z` (const, const reference); the row defines `(T*)`. Retype inside the row-local model,
  one DEBT line for the batch (no engine header exists).
- **Per row (R489-3):** the new self string-equals a PDB name; the body never null-tests, reassigns or indexes the parameter (else hold:
  NF317 Q4); the old-spelling census covers every landed row that models the filter locally.

## Item 2: RHP5-9's EQ branch (a strong landed row becomes the pick-any emitter)
- The units:
  - **0x00A5C5C0** (`?SetCapacity@CSimpleMemoryPool@@QAEXK@Z`) with the landed 0x00A5C570, whose pick-any copy reads EQ at 0x00A5C5C0
    (NF533 `held_rows/C2h`).
  - **0x00633BF0 / 0x00633CB0** (CPlayer UnInitActiveMode / InitActiveMode) with the landed strong 0x00633BE0 (GetCurrentMode): each row's
    inline GetCurrentMode is a pick-any copy duplicating 0x00633BE0 (NF533 `held_rows/C1h`; NAME_FIXES land1123nf286 lines 13306-13307).
  - **0x009F2EC0 / 0x009F2F10** (CSurface) with the landed strong 0x009F2E20 (inline Uninitialise; NF531 `held_rows/P4m`, NF531-3).
- **Recipe:** make the strong row the pick-any emitter of its own name (so the unit's link adds 0), with pk EQ for every copy at the
  address. A header body this needs is a FOLLOWUP, not an edit.

## Item 3: F533-5's unrecorded stand-in binders
- The landed rows 0x00815200, 0x006698D0, 0x00669110, 0x009175E0, 0x00917A10 and 0x00917520 declare the stand-in
  `?GetBoundingInfo@CTCPhysicsBase@@QAEXPAVC3DVector@@PAM@Z` for 0x006AF640. Its self is the agree_pdb
  `?GetBoundingInfo@CTCPhysicsBase@@QBEXAAVC3DVector@@AAM@Z`, and the table has no line for the stand-in.
- Respell those callers to the PDB spelling, under full gates (R518-2 / R520-3).

## Item 4: a ten-row probe of the 47 different-name rows (`klass >= "CF"`)
- The P3 fold sample gave 0 of 5. These are respells to their own class's PDB name (F532-10's pattern) or follow-ups. Probe ten; batch only
  if the probe passes 6 or more.

## The new check for every row (NF532-4 / GOTCHAS)
- R524-1's `reach n` counts only from your row's own leaf. For each gained copy whose name is in reloc_bindings.tsv: a landed row must
  already define it, or it must read EQ at that address (pk `--addrs`). For a gained copy named after a project class, also grep
  `rebuild/src` for a declaration-only use.
- Any row that emits a vftable: compare its emitted slots with retail's vftable.

## Stop rule
- Fewer than 15 rows ported across the batches: stop and write the reasons. Write `FAMILY_YIELD.tsv` as you go.

## Not yours
- NF534's list. HEADER_QUEUE.tsv items. Every other address in HOLDS.tsv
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
- Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF535/`. Lock owner `NF535`.
- The slot reader is `/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/witness501s.py`. Set `RV_A` to a
  work dir in your folder.
- Write only in your own folder. NF534 is compiling on this machine: one heavy job at a time.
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
