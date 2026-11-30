# NF515 (2026-11-30): the drawer DeleteData / Reset rows of the three landed drawers, the CCreatureActionBase rest, the F514-1 letters (no header changes)

NF514 landed C1 (five CCreatureActionBase slot selves to their PDB members) and D1 (0x004437C0 -> `DeleteData<CDrawStatUpdates>`, a
narrowing under ruling R514-1). agree_pdb is 31,939. Its hand-back is in `rebuild/candidates/manual/pending/2026-11-30_nf514_handback/`;
rulings R514-1 and the respell / lanes rules are in the batch brief.

**One PDB (owner, 2026-11-30): "One pdb, use the name but note that it is one".** A one-PDB self needs no descriptive line; the expected
move is agree_pdb.

**r449d's NPlayerGui mapping is live** (commit 1cabb4ab73): strict now flags a local class X when `engine/NPlayerGui_X.h` exists
(research R449D_LIVE.tsv). Compute every strict HEAD side fresh.

This brief has three items. Write each item's result into NOTES.md as soon as it is done, and hand back after item 3 or when context is
getting short. env.sh `cd`s into the repo: write only to absolute paths under your folder.

## Read only
- **The batch brief:** the top section of `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md`, and its
  rulings from "NF487 (2026-11-29" to the end (through R514, RHP20, the one-PDB ruling and the r449d note).
- **NF514's hand-back:**
  - NOTES.md, SLOTS_CAB.tsv and FOLLOWUPS.tsv (F514-1..6);
  - batches/D1: the DeleteData form, R514-1's gate set and the RHP5-9 census;
  - batches/C1: the slot-self form;
  - tools/ and tracker/.
- **HP20's hand-back:** `pending/2026-11-30_hp20_handback/`: NAME_FIXES.tsv (the correct DeleteData / Reset spellings) and DRAWERS.tsv.
- **The landing READMEs:** `batches/2026-11-30_landing_nf514_{c1,d1}/README.md` and `batches/2026-11-30_landing_hp20_*/README.md`.
- Copy the tools into your folder and fix their hard-coded agent paths first.
- **The plan:** `docs/pipeline/NAMING_QUEUE_PLAN.md`. **Debt:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv`. **Holds:**
  `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`.
- docs/pipeline/GOTCHAS.md, by grep only: nf499, nf501, R502, R503-6, row_sha1, anchor, land_scripted, head/payload, Option S,
  s_unit_check, witness501, self_symbols, pk_all, --leaf, FABLE_ROOT, /dev/null, r449d.

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF515/`, lock owner `NF515`.

**The other agent is HP21** (header lane, lock owner HP21). Its rows:
- 0x00724010;
- the CDrawHealth rows: 0x00441800, 0x00442960, 0x00444050 and DeleteData 0x00443500;
- the CDrawPerceivers rows: 0x00441C20, 0x00442D30 and DeleteData 0x00443820.

Stay off all of them and off its locks.

The coordinator locks rows as COORD while it lands; a COORD lock is "come back later", not a hold. Lock only the rows you edit. A
compile-only census, link set or pk read takes no lock. Build your own caches and recompute before each batch, because HEAD moves under you.

**A row's self comes from its `// Leaf:` line or the tracker's rec dump, never from `rebuild/oracles/self_symbols.tsv` alone** (R507-4).
**Run pk_all with `--leaf=<the row's Leaf>` every time**, and check that the TSV's `# leaf` line names the row's self (R508-5).

## Work, in order
1. **The DeleteData and Reset rows of the three drawers whose pairs are landed, in D1's form** (R514-1 grades a move onto a landed
   explicit-instantiation form). Use the correct spellings in HP20's NAME_FIXES.tsv, and run each row's own RHP5-9 census of its
   emitters first.
   - **StatUpdates:** respell 0x00444590's (Reset<CDrawStatUpdates>) binding of the stand-in `?Destroy_004437c0@@YIXPAX@Z`. Expected:
     0x004437C0 goes split_fixable -> agree_pdb, and the research HOLDS line for 0x004437C0 closes.
   - **Stamina:** DeleteData 0x00443520 (`@OnDie@4`) and Reset 0x004440C0.
   - **SpiritTargetingCursor:** DeleteData 0x00443B00 (`@OnDie@4`, which binds the stand-in `?Cleanup_00442190@T@@QAEXXZ`) and Reset
     0x00444C20. When 0x00443B00's binding is the PDB `??1CDrawSpiritTargetingCursor`, 0x00442190 should reach agree_pdb. Then delete
     0x00442190's one-source descriptive_names line, and close its research HOLDS line.
   - **Stop rule:** a row whose port needs a header change gets its route written and is skipped.
2. **The CCreatureActionBase rest.**
   - F514-3's three slot selves: 0x00692870, 0x00692960 and 0x00692C80, by the routes in SLOTS_CAB.tsv.
   - Then 0x00692DB0 (F514-2, DEBT line): EditUpdate's local model keeps a non-virtual inline QAE `UpdateActionRunningTime` stand-in.
     Respell it to the header's member, or drop the name for a local helper, as that row's own unit.
   - **Stop rule:** a slot that needs a header change gets its route written and is skipped.
3. **The F514-1 letters, then 0x0056FAD7's letter respell.**
   - F514-1: 0x008C74F0, 0x00906380, 0x00908A20 and 0x00908B50 declare CCreatureActionBase slot 64 public, so their vftables bind a
     wrong-letter UBE spelling. The PDB spelling is MBE: `?GetActionStartRunningTimeSeconds@CCreatureActionBase@@MBEMXZ`, the self of
     0x006923A0 since C1.
   - The same shape on slot OnAnimationLoaded: reloc_bindings line 3762 `?OnAnimationLoaded@CCombatActionBase@@UAEXXZ 00859ef0 00908a20`
     did not reproduce in the coordinator's re-witness control. Line 37089 has the protected MAE spelling, witness 0x00923CD0. Find
     where 0x00908A20's object emits the UAE spelling (its vftable or a pick-any copy), and fold it into the same letter unit, with a
     TABLE_CHANGES line.
   - 0x0056FAD7: the held letter respell (research HOLDS line 27). Its LowerBound copy is EQ since HP20.

**Not yours:**
- HP21's rows (above);
- the drawer `??1` respells (2DText, QuickAccessIcons, AbilityButtons, MiniMap) and F514-5's ApplyEnvironmentalForces /
  ApplyGravitationalForces names: header lane, HP22;
- 0x0043B570, the GetSubDef family, 0x013CAA68, the MULTI_TARGET respells, 0x009A60D0;
- the 10 r449d HOLDS rows, and F514-6 (tools).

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
