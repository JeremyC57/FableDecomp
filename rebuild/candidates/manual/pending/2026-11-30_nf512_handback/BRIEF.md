# NF512 (2026-11-30): 0x0049E740's self respell, 0x00CA3EF0 as L1's fourth thin row, the 0x00693EF0 identity table (no header changes)

NF511 landed P6 (0x0049E740 reads the CDriveManager datum through PClass) and L1 (the lsp.c vorbis_ftoi Option S unit, owner
0x00CA4570 with four thin rows; the 0x00CA3B10 row driver retired). agree_pdb 31,903. Rulings R511-1..7 are in the batch brief. Its
destructor census found no class that needs no header, so destructor letters are header-lane work now.

This brief has three items. Write each item's result into NOTES.md as soon as it is done, and hand back after item 3 or when context is
getting short. env.sh `cd`s into the repo: write only to absolute paths under your folder.

## Read only
- **The batch brief:** the top section of `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md`, and its
  rulings from "NF487 (2026-11-29" to the end (through R511 and RHP17, and the one-set suspension note).
- **NF511's hand-back:** `rebuild/candidates/manual/pending/2026-11-29_nf511_handback/` (NOTES.md, FOLLOWUPS.tsv F511-1..6,
  CENSUS_DTOR.tsv, tools/ incl. leafraw511.py and lay511.sh, batches/P6: the datum form, batches/L1: the Option S form and
  `variant_00ca3ef0/`). The landing READMEs are `batches/2026-11-29_landing_nf511_{l1,p6}/README.md`. **NF510's:**
  `pending/2026-11-29_nf510_handback/` (batches/F3V).
  Copy the tools into your folder and fix their hard-coded agent paths first.
- **The plan:** `docs/pipeline/NAMING_QUEUE_PLAN.md`. **Debt:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv`. **Holds:**
  `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`.
- docs/pipeline/GOTCHAS.md by grep only (nf499, nf501, R502, R503-6, row_sha1, anchor, land_scripted, head/payload, Option S,
  s_unit_check, witness501, self_symbols, pk_all, --leaf, FABLE_ROOT, /dev/null).

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF512/`, lock owner `NF512`.

**The other agent is HP18** (header lane, lock owner HP18): 0x00816000 / 0x00816150 / 0x0040F7E0, the GetSubDef rows 0x00582944 /
0x00757C90 / 0x006A2540 / 0x007F1930 / 0x008E7A00 / 0x007498E0, and the CDrawStatUpdates rows plus 0x00437920 / 0x0064DD4D. Stay off its locks.

The coordinator locks rows as COORD while it lands; a COORD lock is "come back later", not a hold. Lock only the rows you edit. A
compile-only census, link set or pk read takes no lock. Build your own caches and recompute before each batch, because HEAD moves under you.

**A row's self comes from its `// Leaf:` line or the tracker's rec dump, never from `rebuild/oracles/self_symbols.tsv` alone** (R507-4).
**Run pk_all with `--leaf=<the row's Leaf>` every time**, and check that the TSV's `# leaf` line names the row's self (R508-5).

## Work, in order
1. **0x0049E740's self respell (F511-1).**
   - The landed self is `?DeleteCheckPointSave@CWorld_Methods@@SIXXZ`. engine/CWorld.h already declares the member on CWorld: check
     the exact PDB spelling in two sets.
   - Do the respell with its census (old spelling scoped by type, R504-5; new spelling per R508-2) and the table lines.
   - State the expected move first.
2. **0x00CA3EF0 as L1's fourth thin row (R511-5).** NF511 filed its text in `batches/L1/variant_00ca3ef0/`, ungraded.
   - Grade it with the full Option S gates.
   - The unit is owner 0x00CA4570 with all five thin rows (`kind` S). Expect an s_unit_check count of 245, still one unit.
   - Its CompilerFlags must equal the owner's character for character (`/O2 /Oy /W3 /O2 /Oy /QIfist`). List the catalog change in
     CATALOG_FIELDS.tsv.
   - Keep the owner's and 0x00CA3B10's `// Retail-asm:` lines. purity must grade every row as at HEAD.
3. **The 0x00693EF0 identity table (R511-1): a table only, no unit.**
   - For 0x00693EF0, the address that CPhysicsMeshInfo's 9 outside `??1` namers bind (catalog label ~CCreatureActionBase), write
     IDENTITY_00693EF0.tsv:
     - label_trust.py's verdict;
     - every PDB name at the address, from the three sets and EgoCore;
     - for each of the 9 binders, the type of the member it destroys, from its class layout (struct_layouts_egor.tsv);
     - whether the body is a fold: byte-identical bodies elsewhere, compared by length and hash only, no bytes.
   - End with the route you propose and the rows it would touch. Generate nothing.

**Not yours:** 0x013CAA68, the MULTI_TARGET respells, 0x009A60D0, HP18's rows, the destructor classes in CENSUS_DTOR.tsv (header
lane), and the file-statics tracker rule (R510-5).

**Overlay (F510-2):** set `FABLE_HDR_OVERLAY` for the new-side compile only.

## Gates (each row)
- vland HEAD = new; objgate ALL_EQ with `.drectve` equal (an Option S unit: R503-1 / R500-3; a destructor unit: R507-2 / R509-3).
- r449d strict HEAD v new not worse; **pk_all `--leaf` on every strict-debt row's new object**: a leaf-referenced NEQ copy is a hold
  (R502-2), unless the new object is byte- and symbol-identical to HEAD's (RHP13-2).
- Leaf raw-equal; clang layout SAME (R484-1); name_gate like for like (R499-3b, R505-2 for derived renames).
- `??_7X` / `??_GX` definer sets with a planted control.
- **Definer link (RHP8-6):** 0 duplicates over HEAD, including every landed row whose `// Leaf:` line is a symbol the unit gains. State
  the planted copy's expected count before the run (R504-8), and make sure the plant is not vacuous.
- Callee spellings with reloc_identity.check, data references included: differential and absolute.
- **Table lines:** every reloc_bindings line a unit's rows witness, re-derived from the new object; a TABLE_CHANGES line for each one
  that no longer reproduces. A line whose witness is outside the run goes in HAND_TABLE_CHANGES.tsv, with its apply_table `--dry` result.
- **Census:** the old spelling may be scoped by type (R504-5). The new spelling's census is R508-2's (sources only, R508-1).
- **Hash-keyed lists:** `naming_status.row_sha1`; a row that already has a line gets a replacement, not a second line.
- A per-address tracker dry run per batch, catalog lines first, against a same-tree run without your change: 0 new splits; for every row
  that should close and does not, write why. State the expected moves.
- Every catalog name character-for-character in a PDB set, or registered best-evidence with its basis. RHP15-1 / R509-2 are
  suspended: no one-set descriptive lines.
- Every T3 line naming a target in any column, matched by tag and address (R499-8); pull and restore (R505-1), or close it when the unit
  answers it.
- **Option S thin rows** carry `S` in the `kind` column of UNITS.tsv.

## Hand-back
- land_scripted run dirs under `batches/<n>/`, each with rows.txt, `head/payload.json`, `orig/`, a `// Leaf:` line on every self row,
  and SELF_SYMBOLS.tsv.
- `tools/` (incl. `tools/PATCHES/`), `tracker/`, `IDENTITY_00693EF0.tsv`, `DATUMS.md`, CATALOG.tsv, DESCRIPTIVE.tsv, DATUM_WITNESSES.tsv,
  NOTES.md, RULINGS_NEEDED.tsv, FOLLOWUPS.tsv, LOCKS.txt, T3_PULL.tsv.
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
