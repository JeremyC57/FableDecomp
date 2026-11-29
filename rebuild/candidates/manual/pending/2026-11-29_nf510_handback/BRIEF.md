# NF510 (2026-11-29): 0x013CAA28's last three binders, the 0x009D5EB0 ctor port and a destructor prescreen, the vorbisfile vorbis_ftoi half (no header changes; three items)

NF509 landed-ready O1 (0x00B751F0's resize copy EQ), F2B (0x00B7F3B0 thin row) and D8S (the CLoadingMemoryFailureHandler destructor
unit). The coordinator is landing them now: stay off 0x00B751F0, 0x00B7F3B0, 0x00B7EEC0, 0x009D5EE0 and 0x009D8140 until HEAD has them.
NF509's hand-back is in `rebuild/candidates/manual/pending/2026-11-29_nf509_handback/`; rulings R509-1..3 are in the batch brief.

This brief has three items because the last two naming agents each ran out of context before their last one. Write each item's result into
NOTES.md as soon as it is done, and hand back after item 3 or when context is getting short.

## Read only
- **The batch brief:** the top section of `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md`, and its
  rulings from "NF487 (2026-11-29" to the end (through R509 and RHP15).
- **NF509's hand-back:** NOTES.md, FOLLOWUPS.tsv (F509-1..4), RULINGS_NEEDED.tsv, tools/, batches/ (D8S, F2B: the run-dir forms).
  **NF508's:** `pending/2026-11-29_nf508_handback/` (DATUMS.md, batches/P4: the datum form; tools/: the sound-list census). NF506's F3
  batch: `pending/2026-11-29_nf506_handback/batches/F3`. Copy the tools into your folder and fix their hard-coded agent paths first.
- **The plan:** `docs/pipeline/NAMING_QUEUE_PLAN.md`. **Debt:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv`. **Holds:**
  `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`.
- docs/pipeline/GOTCHAS.md by grep only (nf499, nf501, R502, R503-6, row_sha1, anchor, land_scripted, head/payload, Option S,
  s_unit_check, witness501, self_symbols, pk_all, --leaf, FABLE_ROOT, /dev/null).

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF510/`, lock owner `NF510`.

**The other agent is HP16** (header lane, lock owner HP16): 0x00724010, MiniMap 0x00437800 / 0x00437930, and a GetSubDef route-2 pilot on
one of 0x006A2540 / 0x007275C0 / 0x007F1930 / 0x008E7A00. Stay off its locks.

The coordinator locks rows as COORD while it lands; a COORD lock is "come back later", not a hold. Lock only the rows you edit. A
compile-only census, link set or pk read takes no lock. Build your own caches and recompute before each batch, because HEAD moves under you.

**A row's self comes from its `// Leaf:` line or the tracker's rec dump, never from `rebuild/oracles/self_symbols.tsv` alone** (R507-4).
**Run pk_all with `--leaf=<the row's Leaf>` every time**, and check that the TSV's `# leaf` line names the row's self (R508-5).

## Work, in order
1. **0x013CAA28's last three binders:** 0x00407040, 0x004A2D70 and 0x004A05C0, in P4's form (NF508 batches/P4). Each reads the datum
   through `CTBaseSingletonNoDefaultAlloc<CDriveManager>::Get`. When all three land, the stand-in global `?g_pDriveManager@@3UCDriveManagerPointer@@A`
   has no witness left, so its table line becomes a `delete`, and the datum closes. Expected: 0x013CAA28 -> agree_pdb.
2. **0x009D5EB0's ctor port, then a destructor prescreen.**
   - Do the port once D8S is at HEAD; check HEAD first. 0x009D5EB0, CLoadingMemoryFailureHandler's ctor, still emits its own 1-slot
     stand-in `??_7` (R509-3). Port its model onto the same class model D8S used, so its table is the retail one.
   - Gates: the letter gates, the `??_7` probe with a planted control, and the definer link with D8S's rows.
   - Then the prescreen, a table only and no generation: for each class with a held or unlanded destructor row (LETTERS.md of NF505..NF509,
     DT_hold), list:
     - its sub-shape: D-e (a `??_G` row defining the same `??1`), missing slots (R508-3), or other;
     - the number of namers of the old `??1`;
     - every stand-in `??_7` emitter.
     
     Sort by the fewest blockers.
3. **The vorbisfile half of vorbis_ftoi (R509-1, F509-1).**
   - 0x00C8BB20 (ov_read) owns a static `vorbis_ftoi`. 0x00C89BE0 becomes F3's thin row (Option S), and 0x00C8BEE0's definition goes static
     with them. Respell 0x00C89BE0's made-up self `_FtoL@8`.
   - **Gate:** the lsp.c side stays external. The three lookup rows (0x00CA3E50, 0x00CA3EA0, 0x00CA3F00) linked with 0x00CA3B10 and
     0x00CA4570 still resolve `_vorbis_ftoi@8`, with no more duplicates than HEAD.
   - Then R506-2's static branch, as a patch under `tools/PATCHES/` (do not edit naming_status.py in the repo):
     - an admitted-list tracker rule holding 0x00C89BE0 alone, with its compare: rule alone 0, rule plus rows exactly F3, and a planted
       non-listed name stays split;
     - the s_unit_check `extern "C" { }` read fix with a planted control.

**Not yours:** 0x013CAA68, the MULTI_TARGET respells, 0x009A60D0, 0x007498E0, and the lsp.c Option S unit (F509-2).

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
- Every catalog name character-for-character in a PDB set, or registered best-evidence with its basis. A one-set self gets a
  descriptive_names line (RHP15-1, R509-2).
- Every T3 line naming a target in any column, matched by tag and address (R499-8); pull and restore (R505-1), or close it when the unit
  answers it.
- **Option S thin rows** carry `S` in the `kind` column of UNITS.tsv.

## Hand-back
- land_scripted run dirs under `batches/<n>/`, each with rows.txt, `head/payload.json`, `orig/`, a `// Leaf:` line on every self row,
  and SELF_SYMBOLS.tsv.
- `tools/` (incl. `tools/PATCHES/`), `tracker/`, `PRESCREEN_DTOR.tsv`, `DATUMS.md`, CATALOG.tsv, DESCRIPTIVE.tsv, DATUM_WITNESSES.tsv,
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
