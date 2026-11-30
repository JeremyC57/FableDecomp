# NF511 (2026-11-29): 0x0049E740's datum binder, one destructor class as a C3-shaped unit, the lsp.c vorbis_ftoi Option S unit (no header changes; three items)

NF510 landed P5 (0x013CAA28's three g_pDriveManager binders; the datum narrows 3 -> 2), C3 (the CLoadingMemoryFailureHandler ctor joins
its destructor unit as a second thin row) and F3V (the vorbisfile vorbis_ftoi is static; 0x00C89BE0 is ov_read's thin row). agree_pdb
31,902. Rulings R510-1..6 are in the batch brief.

This brief has three items. Write each item's result into NOTES.md as soon as it is done, and hand back after item 3 or when context is
getting short.

## Read only
- **The batch brief:** the top section of `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md`, and its
  rulings from "NF487 (2026-11-29" to the end (through R510 and RHP16, and the one-set suspension note).
- **NF510's hand-back:** `rebuild/candidates/manual/pending/2026-11-29_nf510_handback/` (NOTES.md, FOLLOWUPS.tsv F510-1..6,
  PRESCREEN_DTOR.tsv, tools/, batches/P5: the datum form, batches/C3: the ctor-joins-the-dtor-unit form, batches/F3V: the vorbisfile half).
  **NF509's:** `pending/2026-11-29_nf509_handback/` (FOLLOWUPS.tsv F509-2, NOTES item 4: the lsp.c route). The landing READMEs
  `batches/2026-11-29_landing_nf510_{p5,c3,f3v}/README.md` list what the coordinator changed at landing. Copy the tools into your folder and fix their hard-coded agent paths first.
- **The plan:** `docs/pipeline/NAMING_QUEUE_PLAN.md`. **Debt:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv`. **Holds:**
  `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`.
- docs/pipeline/GOTCHAS.md by grep only (nf499, nf501, R502, R503-6, row_sha1, anchor, land_scripted, head/payload, Option S,
  s_unit_check, witness501, self_symbols, pk_all, --leaf, FABLE_ROOT, /dev/null).

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF511/`, lock owner `NF511`.

**The other agent is HP17** (header lane, lock owner HP17): the GetSubDef pilot 0x007275C0 / 0x007086F0, the TransferIn rows 0x00816000 /
0x00816150, and the CDrawStatUpdates rows (0x00644334, 0x006443AC, 0x0064A060, 0x00644393, 0x0064E0A1, 0x00441B90 and the rest of HP16's
DEBT line). Stay off its locks.

The coordinator locks rows as COORD while it lands; a COORD lock is "come back later", not a hold. Lock only the rows you edit. A
compile-only census, link set or pk read takes no lock. Build your own caches and recompute before each batch, because HEAD moves under you.

**A row's self comes from its `// Leaf:` line or the tracker's rec dump, never from `rebuild/oracles/self_symbols.tsv` alone** (R507-4).
**Run pk_all with `--leaf=<the row's Leaf>` every time**, and check that the TSV's `# leaf` line names the row's self (R508-5).

## Work, in order
1. **0x0049E740 CWorld::DeleteCheckPointSave (F510-1), in P5's form.**
   - It binds `?g_DriveManager@@3V?$CCountedPointer@VCDriveManager@@@@A` at 0x013CAA28, a binder reloc_bindings never recorded.
   - Port it to `CTBaseSingletonNoDefaultAlloc<CDriveManager>::PClass` as P5 did, with its DATUM_WITNESSES line.
   - Expected: 0x013CAA28 narrows to the spellings 0x009A60D0 still binds (not yours). State the exact move.
2. **One destructor class from PRESCREEN_DTOR.tsv, as a C3-shaped unit (R510-1).**
   - Take the first class, by fewest blockers, that needs no header change. A class whose route needs a header edit goes to the header
     lane. Write down why each one you skip is skipped.
   - Compile the census first: the old `??1` namers and the `??_7` emitters, measured on objects, not text (F510-5).
   - Then the unit:
     - the dtor row as owner, with its `??_G` row and, where the ctor is a row, the ctor as thin rows (`kind` S);
     - the slot completion (R508-3), with the destructor gates (R507-2, R509-3).
   - **Stop rule:** if the census shows more than 10 old-spelling namers, write the census and stop.
3. **The lsp.c vorbis_ftoi Option S unit (F509-2, R509-1 route a).**
   - The owner is 0x00CA4570, with 0x00CA3B10 vorbis_ftoi and the three lookup rows (0x00CA3E50, 0x00CA3EA0, 0x00CA3F00) as thin rows.
   - Byte work first: 0x00CA4570's own copy is `(int)f` under /QIfist, not VORBIS_FTOI. It must grade pk EQ at 0x00CA3B10 before
     anything else.
   - Keep each thin row's `// Retail-asm:` line where its owner runs the shared helper (GOTCHAS: purity grades a thin row through it).
     A row driver goes only under R510-2's conditions.
   - **Stop rule:** after two spellings of the owner's copy, write the difference (sizes, the first differing instruction class, no
     bytes) and stop.

**Not yours:** 0x013CAA68, the MULTI_TARGET respells, 0x009A60D0, 0x007498E0, the GetSubDef / TransferIn / CDrawStatUpdates rows
(HP17), and the file-statics tracker rule (R510-5: filed, not applied).

**Overlay (F510-2):** set `FABLE_HDR_OVERLAY` for the new-side compile only. A HEAD compile with the overlay set is not HEAD.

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
- `tools/` (incl. `tools/PATCHES/`), `tracker/`, `CENSUS_DTOR.tsv`, `DATUMS.md`, CATALOG.tsv, DESCRIPTIVE.tsv, DATUM_WITNESSES.tsv,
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
