# NF517 (2026-11-30): 0x008C74F0's GetTrollBattle copy by route (b) then its Option S letters, the CDraw2DText ctor 0x0064DA8A, the 2DText / QuickAccessIcons DeleteData and Reset rows (no header changes)

NF516 landed 5 rows (agree_pdb 31,961):
- the Health and Perceivers DeleteData / Reset rows;
- 0x00644644 ClearEffects, now on its header;
- 0x00856240's PDB self (a narrowing).

It held 0x008C74F0: two spellings of its GetTrollBattle copy failed. Its hand-back is in
`rebuild/candidates/manual/pending/2026-11-30_nf516_handback/`; rulings R516-1 / R516-2 are in the batch brief.

**One PDB (owner, 2026-11-30): "One pdb, use the name but note that it is one".** A one-PDB self needs no descriptive line; the expected
move is agree_pdb.

**r449d's NPlayerGui mapping is live:** compute every strict HEAD side fresh.
- **UNITS.tsv:** the `unit` column is each row's own address (a binder: its owner row's address), never a run name (RHP22-1).
- **RESULTS.tsv:** a row whose self does not change puts that self in both the old and new columns, never `-`.
- **land_scripted:** it holds a row whose address appears as `0x<addr>` in any T3_PORT_QUEUE line's column 2 or 3. List every such
  line in T3_PULL.tsv, with close or pull-and-restore.

This brief has three items. Write each item's result into NOTES.md as soon as it is done, and hand back after item 3 or when context is
getting short. env.sh `cd`s into the repo: write only to absolute paths under your folder.

## Read only
- **The batch brief:** the top section of `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md`, and its
  rulings from "NF487 (2026-11-29" to the end (through R516, RHP22, the one-PDB ruling and the r449d note).
- **NF516's hand-back:** NOTES.md item 2 (the two failed copy spellings), batches/G1_hold, RULINGS_NEEDED.tsv (R516-1's two routes),
  FOLLOWUPS.tsv, tools/ and tracker/.
- **NF515's hand-back:** `pending/2026-11-30_nf515_handback/`: batches/E3_hold (0x008C74F0's letters) and batches/E1 (the DeleteData /
  Reset form).
- **HP22's hand-back:** `pending/2026-11-30_hp22_handback/`: NAME_FIXES.tsv and DEBT.tsv (0x00445120). The header is
  engine/NPlayerGui_CDraw2DText.h.
- **The landing READMEs:**
  - `batches/2026-11-30_landing_nf516_f1/README.md`;
  - `batches/2026-11-30_landing_hp22_2dtext_dtor/README.md` (its R495-2 repair on 0x0064DA8A);
  - `batches/2026-11-30_landing_nf515_e1/README.md`.
- Copy the tools into your folder and fix their hard-coded agent paths first.
- **The plan:** `docs/pipeline/NAMING_QUEUE_PLAN.md`. **Debt:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv`. **Holds:**
  `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`.
- docs/pipeline/GOTCHAS.md, by grep only: nf499, nf501, R502, R503-6, row_sha1, anchor, land_scripted, head/payload, Option S,
  s_unit_check, witness501, self_symbols, pk_all, --leaf, FABLE_ROOT, /dev/null, r449d, vftable, RESULTS.

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF517/`, lock owner `NF517`.

**The other agent is HP23** (header lane, lock owner HP23). Its rows:
- 0x008E5F00 / 0x008E5FB0 (the CTCPhysicsStandard force helpers);
- the CDrawAbilityButtons pair 0x00441EE0 / 0x00442F00;
- the CDrawGuildSeal pair 0x00444ED0 / 0x00445390.

Stay off those rows and its locks.

The coordinator locks rows as COORD while it lands; a COORD lock is "come back later", not a hold. Lock only the rows you edit. A
compile-only census, link set or pk read takes no lock. Build your own caches and recompute before each batch, because HEAD moves under you.

**A row's self comes from its `// Leaf:` line or the tracker's rec dump, never from `rebuild/oracles/self_symbols.tsv` alone** (R507-4).
**Run pk_all with `--leaf=<the row's Leaf>` every time**, and check that the TSV's `# leaf` line names the row's self (R508-5).

## Work, in order
1. **0x008C74F0's GetTrollBattle copy by route (b), then its letters (R516-1; research HOLDS line for 0x008C74F0 / 0x008C7D30).**
   - **The route:** move the copy and its manager call onto engine/CDefPointer.h's CDefPointer<CDefClassBase> /
     CDefinitionManager::GetPDefFromGlobalIndex, the PDB name the sibling 0x008C78F0 already binds (RHP17-2), in 0x008C78F0's landed
     converting-copy form.
   - **Gate:** the leaf-referenced `?GetTrollBattle@CDefLookup@@QBE_NPAU?$DefPointer@VCTrollBattleDef@@@@@Z` copy reads EQ (182 B at
     0x008C78F0; pk_all `--leaf`).
   - **Stop rule:** after two spellings, write the difference (sizes, the first differing instruction class, no bytes) and go to item 2.
   - **If the copy is EQ:** land 0x008C74F0 with NF515's E3_hold letters as an Option S unit with its thin row 0x008C7D30.
     - Grading: R503-1 / R500-3, `S` in UNITS.tsv's kind column, and s_unit_check.
     - Then delete the three table lines that name witness 0x008C74F0 (TABLE_CHANGES, re-derived from the new object):
       - UAE OnAnimationLoaded -> 0x00859EF0;
       - UBE GetActionStartRunningTimeSeconds -> 0x006923A0;
       - UAE InitialiseActionMovement -> 0x00856240.
     - Expected: 0x006923A0 and 0x00856240 go split_fixable -> agree_pdb.
2. **The CDraw2DText ctor 0x0064DA8A onto engine/NPlayerGui_CDraw2DText.h** (the header declares the ctor; no header change).
   - Its local model emits `??_7CDraw2DText@@6B@` (global namespace) with slot 0 bound to the made-up `?v00@CDraw2DText@@UAEXXZ`. On
     the header, its vftable is `??_7CDraw2DText@NPlayerGui@@6B@` with slot 0 the PDB
     `?ClearPrimitivesIfNecessary@CDraw2DText@NPlayerGui@@UAEXXZ` (retail vftable 0x0125A5D0).
   - Gates: `??_7` definers with a planted control (RHP10-7 probe), and its self (check the PDB ctor spelling in both sets).
   - Then delete the R495-2 hand line `?v00@CDraw2DText@@UAEXXZ 00646567 0064da8a`. Expected: 0x00646567 goes split_fixable -> agree_pdb.
3. **The 2DText / QuickAccessIcons DeleteData and Reset rows, in NF515 E1's form** (R514-1).
   - **0x00445120** (Reset<CDraw2DText>) still binds `?Destroy_00444d70@@YIXPAX@Z`. Respell it to the PDB DeleteData. Expected:
     0x00444D70 goes split_fixable -> agree_pdb.
   - **0x00443890** (DeleteData<CDrawQuickAccessIcons>, `@OnDie@4`) and **0x00444750** (Reset<CDrawQuickAccessIcons>).
   - Each row's own RHP5-9 census first. Relabel the catalog (CATALOG_FIELDS.tsv / CATALOG.tsv).
   - Grep rebuild/src/compiled for the old stand-in spellings in code (not comments).

**Not yours:**
- HP23's rows (above);
- the AbilityButtons, GuildSeal, MiniMap, MeleeActionButtonEffects and QuestInfo DeleteData / Reset rows (after their pairs land);
- 0x0043B570, and 0x00440770's self (HOLDS);
- 0x0043E420 (F516-2);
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
