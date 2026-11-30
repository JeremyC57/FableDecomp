# NF530 (2026-11-30): self respells of targets that a landed vftable already names by their PDB name

A naming agent alongside **NF529**. Owner, 2026-11-30: two naming agents; header work waits in HEADER_QUEUE.tsv. **You keep any row
that overlaps with NF529** (NF529's brief says the same). Check NF529's LOCKS.txt (`.../w22/agentNF529/LOCKS.txt`) before you lock
anything.

**Rules:** read `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md` (one page) and follow it. **Every row
takes the full gates (R521-2).** You may not edit `rebuild/include`. A row that needs a header change goes to FOLLOWUPS with the change
it needs.

**HEAD is 6816a71fea or later.** Never run git, even read-only. The coordinator is landing NF528's B1 (0x004784E4) and B2 (15 `??_G`
rows). You will get a "HEAD moved" message. Those 16 rows are not yours.

## Item 1: the not-added slot pairs (the measured recipe: 0x004784E4's self respell, 1 of 1, no header edit)
- **Pool:** NF528's `batches/B2/evidence/slots/NOT_ADDED.tsv` (71 pairs, `.../w22/agentNF528/`), plus R527-1's 8 pairs from NF527's B1
  derive (`/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-11-30_nf527_handback/`; the `slot_missing` other-spelling
  pairs).
- Each pair is a landed vftable whose slot already spells the target's PDB name, on headers that compile. The target's own row still
  spells a stand-in.
- **Screen first, with no compile:**
  - the target has a landed row and is open in `rebuild/candidates/manual/naming/status/OPEN.tsv`;
  - no T3 line names it in any column;
  - the slot spelling is character-for-character in a PDB set.
  Write `SCREEN.tsv` with the verdict per pair.
- **Group by class.** Probe one row per class with VC7.1, on the vland grade. Then batch, 30 to 50 rows a batch.
- **Recipe:** respell the row's self to the slot spelling on its engine header, as 0x004784E4 did (NF528 `batches/B1`).
  - The slot line itself is then the target's own self (same_witness). It lands with the respell, as a HAND add witnessed by the
    vftable emitter (NF526-3).
- **Stop rule:** stop after a full batch that ports fewer than 15 rows, and write the reasons.

## Item 2: NF528's 17 `i3_copy_untried` rows (FOLLOWUPS.tsv)
- These are non-CTC classes where the implicit copy-ctor `??_G` harness (NF526-1 / NF528-2, accepted) was never tried. Use NF528's
  B2 form.
- **Screen CTC-derived classes out by base class before probing:** no harness exists for them today.
- Read the definer link per row: `delete new T` can duplicate a landed strong ctor.

## Item 3: 0x00458C66
- Respell to `??1CMeleeCombatAbilityDef@@UAE@XZ` (Ego_r). NF528's B2 already moved the caller's spelling (TABLE replace).

## Not yours
- NF529's rows (its LOCKS.txt; its carried rows and the `??_E` / `??_G` PORT_SCREEN candidates).
- NF528's 16 landing rows, and its held rows 0x0090119C and 0x005455F0.
- HEADER_QUEUE.tsv items.
- 0x0052EEC0.

## Rulings in force
- **R524-1:** a gained pick-any copy reading `leafref n, reach n` may land. A `reach y` copy must read EQ.
- **R525-1:** a NEQ pick-any copy in a landed row you do not edit is debt.
- **R525-2:** never make a symbol two-target; multi-target 21 stays 21.
- **R527-1 / NF526-3:** never add a slot pair whose target's self is a stand-in. It lands with that target's respell, which is item 1.
- **HP31-1:** HEAD's own NEQ stand-in copy may stay as debt only when nothing the leaf reaches changed except the self.
- **HP31-2:** a port whose callee spelling is already in the table may land while the callee's self is a stand-in.
- **R522-6 / R522-8:** the old-spelling census. A spelling another landed object still emits is rewitnessed in HAND, never deleted.
- An edited test goes in `<run>/tests/<addr>_test.cpp`. A probe passes on the vland grade, not on pk's `# leaf` line.

## Hand-back shape
- One run dir per item where the rows allow it. Units come from the UND sets. RESULTS.tsv has one header line.
- Lines witnessed outside the run go in HAND.
- `relabel.tsv` (address, module, name; no header).
- `EXPECTED_MOVES.tsv` (address, from, to), taken from your tracker compare.
- `evidence/` holds no binaries, link outputs or files over 300 KB.

## Setup
- **Folder:** `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF530/`.
- **Locks:** lock owner `NF530`.
- **Slot reader:** `/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/witness501s.py`. Set `RV_A` to a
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
