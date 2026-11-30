# NF516 (2026-11-30): the Health / Perceivers DeleteData and Reset rows, 0x008C74F0's Option S letter unit, the ClearEffects duplicate and 0x00856240 (no header changes)

NF515 landed 13 rows (agree_pdb 31,953):
- the StatUpdates, Stamina and SpiritTargetingCursor DeleteData / Reset rows;
- the CCreatureActionBase rest;
- the F514-1 protected letters, and 0x0056FAD7.

It held 0x008C74F0 (a leaf-referenced NEQ GetTrollBattle copy). Its hand-back is in
`rebuild/candidates/manual/pending/2026-11-30_nf515_handback/`; rulings R515-1..3 and the landing rules are in the batch brief.

**One PDB (owner, 2026-11-30): "One pdb, use the name but note that it is one".** A one-PDB self needs no descriptive line; the expected
move is agree_pdb.

**r449d's NPlayerGui mapping is live** (commit 1cabb4ab73): compute every strict HEAD side fresh.

**RESULTS.tsv:** a row whose self does not change puts that self in both the old and new columns, never `-`. land_scripted checks the
graded symbol against `new`.

This brief has three items. Write each item's result into NOTES.md as soon as it is done, and hand back after item 3 or when context is
getting short. env.sh `cd`s into the repo: write only to absolute paths under your folder.

## Read only
- **The batch brief:** the top section of `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md`, and its
  rulings from "NF487 (2026-11-29" to the end (through R515, HP21, the one-PDB ruling and the r449d note).
- **NF515's hand-back:**
  - NOTES.md and FOLLOWUPS.tsv (F515-1..3);
  - batches/E1: the DeleteData / Reset form and R514-1's gate set;
  - batches/E3_hold: 0x008C74F0's letter edit;
  - tools/ and tracker/.
- **HP21's hand-back:** `pending/2026-11-30_hp21_handback/`: NAME_FIXES.tsv (the item 1 spellings) and DEBT.tsv (the ClearEffects
  duplicate).
- **The landing READMEs:** `batches/2026-11-30_landing_nf515_e1/README.md` (above all: the lander holds, and the R495-2 table repair)
  and `batches/2026-11-30_landing_hp21_*/README.md`.
- Copy the tools into your folder and fix their hard-coded agent paths first.
- **The plan:** `docs/pipeline/NAMING_QUEUE_PLAN.md`. **Debt:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv`. **Holds:**
  `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`.
- docs/pipeline/GOTCHAS.md, by grep only: nf499, nf501, R502, R503-6, row_sha1, anchor, land_scripted, head/payload, Option S,
  s_unit_check, witness501, self_symbols, pk_all, --leaf, FABLE_ROOT, /dev/null, r449d, vftable.

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF516/`, lock owner `NF516`.

**The other agent is HP22** (header lane, lock owner HP22). Its rows:
- 2DText: 0x00443140, 0x00443BB0, 0x00444D70;
- QuickAccessIcons: 0x00441CB0, 0x00442DA0;
- the CTCPhysicsStandard force helpers 0x008E5FB0 / 0x008E5F00.

Stay off those rows and its locks.

The coordinator locks rows as COORD while it lands; a COORD lock is "come back later", not a hold. Lock only the rows you edit. A
compile-only census, link set or pk read takes no lock. Build your own caches and recompute before each batch, because HEAD moves under you.

**A row's self comes from its `// Leaf:` line or the tracker's rec dump, never from `rebuild/oracles/self_symbols.tsv` alone** (R507-4).
**Run pk_all with `--leaf=<the row's Leaf>` every time**, and check that the TSV's `# leaf` line names the row's self (R508-5).

## Work, in order
1. **The Health and Perceivers DeleteData / Reset rows, in NF515 E1's form** (R514-1). The spellings are in HP21's NAME_FIXES.tsv:
   - 0x00443500 (`@OnDie@4`) -> `?DeleteData@?$CCountedPointer@VCDrawHealth@NPlayerGui@@@@SIXPAX@Z`;
   - 0x00443820 (`@OnDie@4`) -> `?DeleteData@?$CCountedPointer@VCDrawPerceivers@NPlayerGui@@@@SIXPAX@Z`;
   - 0x00444670 (stand-in self) -> `?Reset@?$CCountedPointer@VCDrawPerceivers@NPlayerGui@@@@QAEXPAVCDrawPerceivers@NPlayerGui@@@Z`.

   Their landed drawer pairs: Health 0x00441800 / 0x00442960 with its Reset 0x00444050; Perceivers 0x00441C20 / 0x00442D30.
   - Run each row's own RHP5-9 census of the new name's emitters first.
   - Re-derive every table line the units witness, including the `Destroy_*` / `Reset_*` stand-in lines.
   - Grep rebuild/src/compiled for the old stand-in spellings in code (not comments): a hit is a binder the table never saw (R495-2).
   - Relabel the catalog in CATALOG_FIELDS.tsv / CATALOG.tsv (E1's form).
2. **0x008C74F0's Option S letter unit (F515-3; research HOLDS line for 0x008C74F0 / 0x008C7D30).**
   - First make the leaf-referenced NEQ strong `?GetTrollBattle@CDefLookup@@QBE_NPAU?$DefPointer@VCTrollBattleDef@@@@@Z` copy EQ
     (157 v 182 B at 0x008C78F0; pk_all `--leaf`).
   - **Stop rule:** after two spellings, write the difference (sizes, the first differing instruction class, no bytes) and go on.
   - If it is EQ, land 0x008C74F0 with NF515's E3_hold letters as an Option S unit with its thin row 0x008C7D30 (R503-1 / R500-3;
     `S` in UNITS.tsv's kind column; s_unit_check).
   - Then the three table lines naming witness 0x008C74F0 are deleted (TABLE_CHANGES, re-derived from the new object):
     - UAE OnAnimationLoaded -> 0x00859EF0;
     - UBE GetActionStartRunningTimeSeconds -> 0x006923A0;
     - UAE InitialiseActionMovement -> 0x00856240.

     Expected: 0x006923A0 split_fixable -> agree_pdb.
3. **The ClearEffects duplicate, then 0x00856240's self.**
   - `?ClearEffects@CDrawHealth@NPlayerGui@@QAEXXZ` is defined by both 0x00647AB4 (Draw) and 0x00644644 (ClearEffects) (research HOLDS
     line).
     - Read both objects: which copy is strong and which pick-any, and which address retail's ClearEffects is (reloc_identity,
       label_trust.py).
     - Respell or demote the wrong one, as that row's own unit.
   - 0x00856240 (F515-2): its free stand-in self `?CCombatActionBase_InitialiseActionMovement@@YIXXZ` becomes the PDB
     `?InitialiseActionMovement@CCombatActionBase@@MAEXXZ` (both sets).
     - Run label_trust.py first (retail vftable 0x0128154C slot 61 = 0x00856240).
     - Census the stand-in's binders.

**Not yours:**
- HP22's rows (above);
- the AbilityButtons, GuildSeal and MiniMap pairs (HP23), and 0x0043B570;
- the GetSubDef family, 0x013CAA68, the MULTI_TARGET respells, 0x009A60D0;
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
