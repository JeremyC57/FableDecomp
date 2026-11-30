# NF531 (2026-11-30): naming-only work, the T3-held slot targets first, then PLAN2 P6 and P4 by family

A naming agent alongside **NF529**. Owner, 2026-11-30: two naming agents, naming-only work first ("once naming only work is done, do the
rest"). You may not edit `rebuild/include`: a row that needs a header change goes to FOLLOWUPS with the change it needs.

**Rules:** read `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md` (one page) and follow it. **Every row
takes the full gates (R521-2).**

**HEAD is 2195e15792 or later.** Never run git, even read-only. NF529 is also working; you may get "HEAD moved" messages.

**Overlap:** NF529 keeps any row on its explicit list: its carried rows, 0x00730C00, the `??_E` / `??_G` PORT_SCREEN candidates and
its LOCKS.txt (`.../w22/agentNF529/LOCKS.txt`). Check that file before you lock anything. Any other overlap is yours.

## Item 1: the seven T3-held slot targets from NF530's screen (NF530-3)
- The targets: 0x0045324F (nf287), 0x00458C46 and 0x0046244C (nf324; 0x0046244C also nf386), 0x00478827 (nf324), 0x008FCEC0
  (nf476), 0x009FBEF0 and 0x009FBF00 (nf324).
- Each is named by a landed vftable slot. See NF530's `SCREEN.tsv` and `batches/` (`.../w22/agentNF530/`).
- **Recipe:** NF530's I1, a self respell to the slot spelling on its engine header. The slot line lands as a HAND add witnessed by
  the emitter.
- **T3 rule (R504-3):** list each T3 line, and propose to close it only when the respell answers the line's own text. The coordinator
  pulls and closes the lines at landing.

## Item 2: PLAN2 P6, then P4 (naming-only, the largest families first)
- **Input:** `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF531/input/INVENTORY.tsv`,
  regenerated at 2195e15792. Column `package`: `P6_self_retype_rename` (610) and `P4_included_header_respell` (500).
- **Selector:** `t3` empty, `hdr_declares` = `y` (the header already declares the member: no header edit), and the target still open.
  That leaves about 436 P6 and 371 P4 before the T3 cut.
- **Group by class** (column `klass`). The largest families: CPlayer (32), CGameScriptInterfaceMethods (15), CRenderManagerCore (9),
  CScriptGameResourceObjectScriptedThingBase (9), CTCPerceiveThing (7), CTCPhysicsBase (6), CPersistContext (6), CGameScriptThingMethods
  (6), CSurface (6).
- **Recipes** (PLAN2 PLAN.md, P6 and P4):
  - P6 E1 (`self_retype_same_name` / `self_rename_same_scope`): the self's spelling changes to the PDB name with the same body, by
    retyping its signature or scope to the header's declaration.
  - P4 (B2 / E2): move the row's local model onto the header it already includes.
- **Probe one row per class family** with VC7.1, on the vland grade, before batching the family. Then batch, 30 to 50 rows a batch.
- **Stop rule:** stop when a full batch ports fewer than 15 rows, and write the reasons.
- **Write `FAMILY_YIELD.tsv`:** family, rows, probed, gated, held, reasons. This tells the coordinator when naming-only work is done.

## Not yours
- NF529's list (above).
- HEADER_QUEUE.tsv items.
- 0x0052EEC0 and every address in HOLDS.tsv (`rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`).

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

## Hand-back shape
- One run dir per item where the rows allow it.
- Units come from the UND sets. RESULTS.tsv has one header line.
- Lines witnessed outside the run go in HAND.
- `relabel.tsv` (address, module, name; no header).
- `EXPECTED_MOVES.tsv` (address, from, to), from your tracker compare.
- `T3_PULL.tsv` for the T3 lines your rows answer.
- `evidence/` holds no binaries, link outputs or files over 300 KB.

## Setup
- Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF531/`. Lock owner `NF531`.
- The slot reader is `/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/witness501s.py`. Set `RV_A` to a
  work dir in your folder.
- Write only in your own folder. NF529 is compiling on this machine: one heavy job at a time.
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
