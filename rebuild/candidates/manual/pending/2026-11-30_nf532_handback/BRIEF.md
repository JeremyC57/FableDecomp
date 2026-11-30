# NF532 (2026-11-30): naming-only work: NF529's neighbours, the P3 fold sample, slot pairs, then the lower half of P6 / P4

A naming agent alongside **NF531**. Owner, 2026-11-30: two naming agents, naming-only work first. You may not edit `rebuild/include`:
a row that needs a header change goes to FOLLOWUPS with the exact change it needs.

**Rules:** read `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md` (one page) and follow it. **Every row
takes the full gates (R521-2).**

**HEAD is the current FullDecomp tip or later.** Never run git, even read-only. The coordinator is about to land NF529 (20 rows); you
will get a "HEAD moved" message. Item 3 waits for it.

**Overlap (explicit lists win over any tie-break, NF530-2):**
- **NF531 keeps:** its item 1 targets (0x0045324F, 0x00458C46, 0x0046244C, 0x00478827, 0x008FCEC0, 0x009FBEF0, 0x009FBF00), its
  LOCKS.txt (`.../w22/agentNF531/LOCKS.txt`; check it before you lock anything), and every P6 / P4 row whose `klass` sorts at or above
  `CF` (case-sensitive string compare, `klass >= "CF"`).
- **You keep:** everything listed below, and every P6 / P4 row whose `klass` sorts below `CF`.
- NF529's rows (its `batches/*/rows.txt`, `.../w22/agentNF529/`) are landing; do not touch them.

## Item 1: NF529's neighbours (F529-7, NF529-2)
- **0x00764F70** `??1CShape@NShape@@QAE@XZ` (row-local CShape with a `v00` placeholder) -> FableWin `??1CShape@NShape@@UAE@XZ`. The
  class is in `engine/NShape_CClosedShapeBase.h`, which already declares `virtual ~CShape();`: port the row onto that header (shared-
  header rule), not onto a local model.
- **0x007650D0** `??_GCTrack@@UAEPAXI@Z` -> `??_GCTrack@NShape@@UAEPAXI@Z`. Pulled from NF529's run: its base `NShape::CShape` is
  defined in `engine/NShape_CClosedShapeBase.h`, so the row must include that header and model only `NShape::CTrack` locally (no header
  defines CTrack). CShape has pure virtuals, so CTrack's model must declare the overrides retail's vftable 0x0126A288 holds; read the
  slots with the slot reader and give every slot pair its table line or its R527-1 reason. If the header form cannot reach the bytes,
  write the FOLLOWUP.
- **0x0056E2F0** self `??_GCCameraPointModeBase@NCameraModes@@UAEPAXI@Z` -> `...@@MAEPAXI@Z` (FableWin / Ego_d: protected virtual dtor).
  Respell every landed caller / slot model that spells the UAE form (census first: grep `rebuild/src` and the table).
- **The five CGenericVar Init rows:** 0x009EA210 (QAE self) and 0x009EA1F0 / 0x009EA1D0 / 0x009EA1B0 / 0x009EA190 (`FableGenericVar_`
  stand-ins) -> `?Init@CGenericVar@@UAEX{ABVCCharString@@,AB_N,ABK,ABJ,ABM}@Z`. NF529's I1 slot reader read them from
  `??_7CGenericVar@@6B@` slots 1-5 (VC7.1 reversed-overload order: prove each overload-to-slot pairing from the bodies, not from order
  alone). Port onto `engine/CGenericVar.h`. Each name must be in a PDB set.
- With each target's respell, add the NF529-2 slot pair it unblocks (R527-1): the pairs are in NF529's
  `batches/I1/evidence/` slot logs.

## Item 2: P3 fold proofs (RP-8 five-pair sample first)
- **Start with NF529-3's three rows** as the first three pairs of the sample: 0x00AA7440 (`??1C3DMeshFileXLoader` callee -> 0x00A9A900 =
  `??1C3DMeshFileLoader`), 0x00B38870 (`??1CEnginePrimitiveOcclusionGroupManager` -> 0x00B38590 =
  `??1CEnginePrimitiveManagerOcclusionBase`), 0x00BA92B0 (`??1CEnginePrimitiveManager2DStaticMeshes` -> 0x00BA8C70 =
  `??1CEnginePrimitiveManagerStaticMeshesBase`). NF529's held rows are in `.../w22/agentNF529/batches/B1_held/`.
- Then two pairs from `package == P3_fold_proofs` with `t3` empty (G2 first).
- **Recipe (R498-5 / RP-8):** compile both PDB-named bodies with the row's flags; a fold line is proposed only when both names are in a
  PDB set and both bodies are byte- and relocation-equal at the address. The NF529-3 rows land only after their fold line (NF529-3:
  without one, the second spelling turns an agree_pdb address into a split).
- **Stop rule (PLAN2 P3):** fewer than three equal pairs in the five: stop P3 and write it up. Otherwise run the rest of P3 with `t3`
  empty, in batches of 20; stop after two consecutive batches under 5 equal.
- Hand back fold lines as `FOLD_LINES.tsv` (address, kept name, folded name, both PDB sets, the evidence path); the coordinator adds them.

## Item 3 (after "HEAD moved"): the other-spelling slot pairs from NF529's landing
- Run the slot reader's derive on NF529's landed B1 and I1 rows (NF530's recipe: its `.../w22/agentNF530/` I1). Each other-spelling
  pair names a target whose self is wrong: respell the target (with its slot line) where the name is in a PDB set and no header edit is
  needed; else FOLLOWUP.

## Item 4: the lower half of P6, then P4 (`klass` below `CF`)
- Input: `.../w22/agentNF532/input/INVENTORY.tsv` (same file as NF531's). Read NF531's `FAMILY_YIELD.tsv`
  (`.../w22/agentNF531/FAMILY_YIELD.tsv`) first if it exists: skip shapes it measured as dead.
- Selector, recipes, probe-one-per-family and stop rule: exactly NF531's item 2 (PLAN2 P6 E1, P4 B2 / E2). Write your own
  `FAMILY_YIELD.tsv` in the same columns.

## Not yours
- NF531's list (above). HEADER_QUEUE.tsv items. Every address in HOLDS.tsv
  (`rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`) except the NF529-3 rows named in item 2.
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

## Hand-back shape
- One run dir per item where the rows allow it.
- Units come from the UND sets. RESULTS.tsv has one header line.
- Lines witnessed outside the run go in HAND.
- `relabel.tsv` (address, module, name; no header).
- `EXPECTED_MOVES.tsv` (address, from, to), from your tracker compare.
- `T3_PULL.tsv` for the T3 lines your rows answer.
- `evidence/` holds no binaries, link outputs or files over 300 KB.

## Setup
- Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF532/`. Lock owner `NF532`.
- The slot reader is `/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/witness501s.py`. Set `RV_A` to a
  work dir in your folder.
- Write only in your own folder. NF531 is compiling on this machine: one heavy job at a time.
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
