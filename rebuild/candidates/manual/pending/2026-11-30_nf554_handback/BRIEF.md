# NF554 (2026-11-30): naming below `CF`: the rest of NF548's screen pool (POOL.tsv, 717 rows)

A naming agent alongside **NF553**. It takes the `klass < "CF"` rows of NF548's screen that nobody has given a verdict yet. NF550 and
NF552 were only issued its cheapest 49-row family. You may not edit `rebuild/include`. A row that needs a header change goes to
FOLLOWUPS with the exact change it needs.

**Rules:** read `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md` (one page) and follow it. **Every row
takes the full gates (R521-2).**

**HEAD.** The coordinator is landing NF551 (18 rows) now.
- **Read and screen first.** Take no tracker base, no `orig/` copy and no lock until you get the "HEAD moved" message.
- Never take one while the landing marker exists (last section); check for it before every lock.
- Never run git, not even read-only.

**Read first:**
- `POOL.tsv` in your folder: 717 rows from `pending/2026-11-30_nf548_handback/evidence/screen/pool548.tsv`. Removed: proven rows, rows
  with a verdict anywhere (agents NF537..NF553, HOLDS, HEADER_QUEUE), and `??0` / `??1` rows (R523-1).
  - The 132 `pass_hdr_new` rows come first (the header test passes and the swap control flips them).
  - Then 29 manual rows.
  - Then 556 `pass_nodecl` rows: the header has no declaration of the PDB member, so most are header-lane work. Give each a verdict,
    but probe only those whose member a header already declares under another branch or opt-in.
- NF548's, NF550's and NF552's hand-backs (`.../w22/agentNF54{8}/`, `agentNF55{0,2}/`: NOTES.md, FOLLOWUPS.tsv, VERDICTS.tsv where
  present).
- NF551's hand-back (`.../w22/agentNF551/`). It ported 18 of 18 probed type_model rows at `CF` and above; its notes show the recipe.
- Rulings NF524 (port_onto_header), R522-7, NF531-2, NF533-1, NF540-3, NF543-3, NF544-1, NF545-2, NF546-1, NF547-2, NF549-2 and
  NF550-1 in BRIEF_NF_BATCH.md.

**Overlap:**
- NF553 holds the no_time rows of NF551 / NF552; its pool is `.../w22/agentNF553/POOL.tsv` and its locks are in its LOCKS.txt.
- Every row NF541..NF553 handed back (landed or held) is not yours.

## Item 1: the `pass_hdr_new` rows (132)
- Move the row's row-local model onto the class's engine header (NF524's port_onto_header, R522-7), under every shared-header rule.
  - A row-local retype that agrees with the header is a respell (NF544-1).
  - A truncated view becomes the asserted class (NF531-2).
- Rank rows whose header already has a landed includer first, and rows whose PDB spelling a landed caller already binds (F548-1's form).
- Other-definer rows go as one unit with their definer (NF538-1's demote form, else NF540-3's pick-any form; the qualifier follows
  the bytes, NF547-2).
- A row whose copy another landed object already emits EQ lands pick-any (NF550-1).
- Any row that emits a vftable: check its slots against retail's (NF546's slotchk546.py) and add own-vftable slot pairs under NF546-1.

## Item 2: the manual rows, then `pass_nodecl`

## Not yours
- The `??0` / `??1` rows, and every out-of-line base-dtor ctor port (P7 design item).
- HEADER_QUEUE items; F546-1..8, F544-1..15, F548-2..4, F550-1..13, F552-1..9; 0x005BCF61.
- F541-11, 0x0042E3CE, the camera ctors, the CEnginePrimitiveManager ctors (NF536-2), 0x00950A30, 0x00B50C80 and 0x00449B40.
## The checks for every row (NF532-4 / NF534-1 / NF535-1 / NF536-1)
- R524-1's `reach n` counts only from your row's own leaf. For each gained copy whose name is in reloc_bindings.tsv, a landed row must
  already define it, or it must read EQ at that address (pk `--addrs`); land_check's pk stage fails it otherwise.
- When a row makes a name a self, or makes an owner pick-any, pk every census object that emits that name with `--addrs`.
- A ctor port that makes the object store a base vftable gains that base's `??_G`: it must read EQ at the base's address.
- R489-3 for pointer -> reference retypes, and an enum comes from its engine header or the row holds.
- Any row that emits a vftable: compare its emitted slots with retail's vftable.

## Verdicts, not a count
- Give every row of your pool a verdict in `VERDICTS.tsv` (address, verdict: ported / held / header_lane / not_naming / no_time, reason).
  The coordinator applies the owner's under-15 test to your hand-back; do not stop at a number. Write `FAMILY_YIELD.tsv` as you go.
## Not yours
- NF553's pool. HEADER_QUEUE.tsv items. Every other address in HOLDS.tsv that your items do not name
  (`rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`).

## Rulings in force
- **R524-1:** a gained pick-any copy reading `leafref n, reach n` may land. A `reach y` copy must read EQ.
- **R525-1:** a NEQ pick-any copy in a landed row you do not edit is debt.
- **R525-2:** never make a symbol two-target; multi-target 21 stays 21.
- **R527-1 / NF526-3:** a slot pair whose target's self is a stand-in lands only with that target's respell.
- **HP31-1 / HP31-2.**
- **NF537..NF553 rulings:** as in BRIEF_NF_BATCH.md. Disk: keep your folder small; clear finished work dirs with clean.py. If a write fails
  for space, stop the chain, re-run what was running, and never read a missing census object as "no definer".
- **NF530-7:** a symbol entering the table must be in a PDB set, std-scoped, or registered with its basis. Put a registration in
  DESCRIPTIVE.tsv as address, symbol, basis, note.
- **R522-6 / R522-8:** the old-spelling census. A spelling another landed object still emits is rewitnessed in HAND, never deleted.
- An edited test goes in `<run>/tests/<addr>_test.cpp`. A probe passes on the vland grade, not on pk's `# leaf` line.
- **NF529 rulings:** NF529-1: never two-target and never pick `~set` by preference; a callee whose retail body exists at two addresses
  lands only when its object defines the copy, pk reads it EQ at the row's address, and the spelling is not the one bound to the other
  address. NF529-2 / NF529-3: as in NF538's items 1 and 2.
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
- Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF554/`. Lock owner `NF554`.
- The slot reader is `/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/witness501s.py`. Set `RV_A` to a
  work dir in your folder.
- Write only in your own folder. NF553 is compiling on this machine: one heavy job at a time.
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

## Tracker bases and the landing marker
- Take no tracker base and no `orig/` copy while
  `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/LANDING_IN_PROGRESS` exists: a landing is
  changing the working tree. Check for it right before every base; if it exists, wait for "HEAD moved".

## Background jobs and files
- Start a long job only with the tool's `run_in_background`, never with a shell `&`.
- `sleep` in any form counts as a sleep, `sleep 0` included.
- `rmdir` counts as `rm`.
- Name `orig/` copies `<addr>.cpp` and `<addr>_test.cpp`; land_check's stale stage reads only those names.
- If a source you edit is `#include`d by another row (Option S thin rows), list every includer. Grep `rebuild/src` and `rebuild/tests`;
  don't infer the list. Give each includer's HEAD v new grade in NOTES.
