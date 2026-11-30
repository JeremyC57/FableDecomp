# NF538 (2026-11-30): naming-only work on an explicit list below `CF`: R1 in NF532-1's form, the 0x00B2AE60 unit, F536-8, NF534's singles

A naming agent alongside **NF537**. It takes over NF536's half (`klass < "CF"`). If your batches port fewer than 15 rows, that half is
exhausted and the slot becomes the first header round. You may not edit `rebuild/include`: a row that needs a header change goes to
FOLLOWUPS with the exact change it needs.

**Rules:** read `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md` (one page) and follow it. **Every row
takes the full gates (R521-2).**

**HEAD.** The coordinator is landing NF536 (12 rows) now. **Take no tracker base and no `orig/` copy until you get the "HEAD moved"
message**, and never while the landing marker exists (see the last section). Never run git, even read-only.

**Read first:** NF536's hand-back (`.../w22/agentNF536/`: NOTES.md, FOLLOWUPS.tsv, RULINGS_NEEDED.tsv, `batches/R1`, `held_rows/`) and
rulings NF532-1, NF534-1 and NF536-1..4 in BRIEF_NF_BATCH.md.

**Overlap:** NF537 keeps its explicit list at `CF` and above (the 0x00744FB0 filter unit, 0x0050EF30 with its NEQ emitters, F535-5,
NF535's P6 candidates, NF533's retype screen); its locks are in `.../w22/agentNF537/LOCKS.txt`. NF536's twelve landed rows are not yours.
You keep exactly the list below.

## Item 1: R1, 0x00761F40 (NShape::CTrack ctor), in NF532-1's form (NF536-1)
- NF536's R1 (`.../w22/agentNF536/batches/R1`) respells the self to the PDB `??0CTrack@NShape@@QAE@AAVCTCShapeManager@@ABV?$vector@...@Z`
  (binder 0x007624E0 binds it) with slot 0 as the virtual destructor. It was held: its object emits a 30-byte pick-any `??_GCShape`
  that reads NEQ at 0x00764FC0 (63 bytes).
- `~CShape` is inline in retail (three copies, no Ego_r out-of-line `??1`; F532-9). So redo R1 with the row carrying the inline `~CShape`
  body, as the landed 0x00764F70 does. Then its `??_GCShape` must read EQ (63 bytes) at 0x00764FC0, and `??1CShape` EQ at 0x00764F70.
- If that copy only matches 0x00761BD0 (another inline copy), it is NF529-1's case: hold and write it up.

## Item 2: the 0x00B2AE60 unit (NF536-4)
- 0x00B2AE60's new self is already defined as a pick-any copy by the landed 0x00B2B9B0, so its strong definition adds a link duplicate.
- pk 0x00B2B9B0's copy at 0x00B2AE60 first. NEQ: port 0x00B2B9B0 first (R491-6). EQ: demote the copy to a declaration if 0x00B2B9B0's
  leaf stays raw-equal; else NF535-1's form (the owner emits its self pick-any through an `inline_depth(0)` use).

## Item 3: F536-8 and the registered-over-PDB scan
- 0x00645F8D is registered in `rebuild/oracles/descriptive_names.tsv` (line 251) as `?ClearGraphics@CStatBar@NPlayerGui@@UAEXXZ`; both PDBs
  and the header name it `?ClearPrimitiveHandles@CStatBar@NPlayerGui@@UAEXXZ`. A registered guess over a PDB name breaks the owner's rule:
  respell the row (and its binders) to the PDB name, and propose the descriptive line's removal in NAME_FIXES.tsv.
- Then scan a fresh tracker rec dump (after "HEAD moved") for agree_descriptive records whose `pdb_spelling` or `rtti` field differs from
  the self. List them in `REGISTERED_OVER_PDB.tsv`; port the ones that need no header edit.

## Item 4: the unprobed singles of NF534's screen, by NF533-1's header test
- From NF534's screen (`.../w22/agentNF534/`, about 69 unprobed; NF536 probed 19), the rows whose class header declares the new spelling
  or does not declare the member. Up to 40 probes. Not the CEnginePrimitiveManager ctors (NF536-2: their folded slot targets stay out;
  apply the destructor test before probing) and not the two camera ctors 0x0056E330 / 0x0069DF80 (held for a design item).

## The checks for every row (NF532-4 / NF534-1 / NF535-1 / NF536-1)
- R524-1's `reach n` counts only from your row's own leaf. For each gained copy whose name is in reloc_bindings.tsv, a landed row must
  already define it, or it must read EQ at that address (pk `--addrs`); land_check's pk stage fails it otherwise.
- When a row makes a name a self, or makes an owner pick-any, pk every census object that emits that name with `--addrs`.
- A ctor port that makes the object store a base vftable gains that base's `??_G`: it must read EQ at the base's address.
- R489-3 for pointer -> reference retypes, and an enum comes from its engine header or the row holds.
- Any row that emits a vftable: compare its emitted slots with retail's vftable.

## Stop rule
- Fewer than 15 rows ported across your batches: stop and write the reasons. Write `FAMILY_YIELD.tsv` as you go.

## Not yours
- NF537's list. HEADER_QUEUE.tsv items. Every other address in HOLDS.tsv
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
- Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF538/`. Lock owner `NF538`.
- The slot reader is `/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/witness501s.py`. Set `RV_A` to a
  work dir in your folder.
- Write only in your own folder. NF537 is compiling on this machine: one heavy job at a time.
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
