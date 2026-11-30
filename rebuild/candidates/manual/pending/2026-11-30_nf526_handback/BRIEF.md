# NF526 (2026-11-30): the header_lane pairs whose header already declares the member (HP30's screen), then the stat-bar binders left, then 0x00454F7C

The second naming agent (owner, 2026-11-30: naming first, two naming agents). **NF525 is the other naming agent**; it works HP28's
port_onto_header pairs. Your rows are disjoint from its rows: if a row turns out to be in both sets, NF525 keeps it.

**Rules:** read `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md` (one page) and follow it. **Every row
takes the full gates (R521-2).**

**HEAD is 52361dc093.** Never run git, even read-only. The coordinator is landing HP30 (the five stat-bar binders 0x00443190 / 0x004431F0 /
0x00443220 / 0x00443C50 / 0x00443CA0 and 0x0043B570, plus a CCrimeStatBar implicit-dtor opt-in). You will get a "HEAD moved" message.

**Input:** HP30's `HEADER_LANE_SCREEN.tsv` (copy: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/r29/HEADER_LANE_SCREEN_hp30.tsv`;
HP30's folder: `.../w22/agentHP30/`, with NOTES.md, evidence/i1/ and tools/hl_screen.py). HP30 compiled clang MS-ABI references for 240
header_lane pairs. Verdicts:
- yes 56, of which 15 are HP29's landed CIntelligentPointer pairs, so 41 are new, all deleting destructors;
- opt-in 161;
- no 12, inconclusive 9, nocompile 1.

## Item 1: the 41 new "yes" pairs (deleting destructors)
The header already gives the class an implicit virtual destructor, so the row emits its `??_G` in HP29's emission-harness form (the
CIntelligentPointer rows 0x004A9710 / 0x0065E3A3; HP29's hand-back is in
`/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-11-30_hp29_handback/`). Each row's self becomes the PDB `??_G` name,
plus its slot line (HAND, witnessed by the vftable emitter, confirmed with the slot reader). Batches of up to 50 rows.

## Item 2: the 161 "opt-in" pairs, grouped by macro, largest groups first (RHP30-3, R522-1)
- The member is declared under an existing opt-in: 10 under the header's own macro, 51 under it plus another header's, and 100 under
  another header's alone, mostly FABLE_RETAIL_CTCBASE (23) and FABLE_RETAIL_DEF_CLASS_BASE (21).
- A base-class macro switches the whole base branch for the TU. **Probe one row per macro with VC7.1 before you batch the group**: one
  compile, then pk's `# leaf`. HP30's screen was clang, so the VC7.1 probe decides.
- Compare the signature with the PDB spelling first.

## Item 3 (after the "HEAD moved" message for HP30)
- **0x004431C0, 0x00443BD0, 0x00443C10:** the stat-bar `??1` / `??_G` binders left on stand-in spellings. Their EQ copies are proven in
  HP30's new 0x0043B570 object, and HP30's evidence/i2 confirms NF523's FableWin-order names for them.
- **0x00454F7C:** port it onto `engine/CThingPhysicalSwitchDef.h`. Its row-local model has only the Transfer virtual, so its emitted
  vftable puts Transfer at slot 0; retail slot 0 is the deleting destructor 0x0045951B and Transfer is slot 18 (HP30's
  evidence/i1/0045951B_SLOT_ORDER.md).

## Not yours
- The 12 "no" pairs, the 9 inconclusive and the 1 nocompile pair: these go to the header queue
  (`rebuild/candidates/manual/naming/HEADER_QUEUE.tsv`).
- 0x0043B570 is read-only.
- NF525's rows: HP28's port_onto_header targets, NF524's I2 / I3 rows (0x00647AB4, 0x0055BAE0, 0x0055BBF0, 0x0055BDE0, 0x0043CB60,
  0x008DB030, 0x00991C10), the 8 `??_E` rows, 0x0069B790, 0x008571A0, and the namespace rows 0x0056E3E0 / 0x0069DF50 / 0x007650D0.

## Rulings in force
R524-1 (pick-any copies gained by reach), R524-3, R522-6 / R522-8 (the old-spelling census, a HAND rewitness rather than a delete),
R521-2 (full gates). Hand-back shape: paired rows share one unit value, RESULTS.tsv has one header, and lines witnessed outside the run
go in HAND.

## Setup
- Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF526/`. Lock owner `NF526`.
  Lock only the rows you edit.
- Tools: HP29's and HP30's `tools/` (hl_screen.py), and NF524's. The slot reader is
  `/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/witness501s.py` (set `RV_A` to a work dir in your folder).
- Write only in your own folder, including redirects. If a grade times out, rerun it alone once.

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
