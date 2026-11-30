# NF514 (2026-11-30): the seven stand-in CCreatureActionBase slot selves, 0x004437C0's DeleteData self, the AddToRenderList identity table (no header changes)

NF513 landed G1 (0x006AFDE0's self and two binders respelled to the const `?GetAirResistance@CTCPhysicsBase@@QBEMXZ`; agree_pdb 31,932)
and filed two tables: CENSUS_CCA.tsv (the CCreatureAction destructor family) and R449D_NEQ.tsv. Rulings R513-1..3 are in the batch
brief. **One PDB (owner, 2026-11-30): "One pdb, use the name but note that it is one"**: a one-PDB self needs no descriptive line, and
the expected move is agree_pdb.

This brief has three items. Write each item's result into NOTES.md as soon as it is done, and hand back after item 3 or when context is
getting short. env.sh `cd`s into the repo: write only to absolute paths under your folder.

## Read only
- **The batch brief:** the top section of `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md`, and its
  rulings from "NF487 (2026-11-29" to the end (through R513 and RHP19, and the owner's one-PDB ruling).
- **NF513's hand-back:** `rebuild/candidates/manual/pending/2026-11-30_nf513_handback/` (NOTES.md, CENSUS_CCA.tsv: the seven stand-in
  CCreatureActionBase slot selves and the family census, FOLLOWUPS.tsv F513-1..6, batches/G1: the respell form, tools/ and hp18tools/:
  pk_all and the census drivers). **NF512's:** `pending/2026-11-30_nf512_handback/` (IDENTITY_00693EF0.tsv and its tools: the identity
  table form). **HP19's:** `pending/2026-11-30_hp19_handback/` (NAME_FIXES.tsv: 0x004437C0). The landing README is
  `batches/2026-11-30_landing_nf513_g1/README.md`.
  Copy the tools into your folder and fix their hard-coded agent paths first.
- **The plan:** `docs/pipeline/NAMING_QUEUE_PLAN.md`. **Debt:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv`. **Holds:**
  `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`.
- docs/pipeline/GOTCHAS.md by grep only (nf499, nf501, R502, R503-6, row_sha1, anchor, land_scripted, head/payload, Option S,
  s_unit_check, witness501, self_symbols, pk_all, --leaf, FABLE_ROOT, /dev/null).

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF514/`, lock owner `NF514`.

**The other agent is HP20** (header lane, lock owner HP20): the 11 CDraw* sibling drawers' rows, 0x00443080 (identification only) and
0x0056FAD7. Stay off its locks.

The coordinator locks rows as COORD while it lands; a COORD lock is "come back later", not a hold. Lock only the rows you edit. A
compile-only census, link set or pk read takes no lock. Build your own caches and recompute before each batch, because HEAD moves under you.

**A row's self comes from its `// Leaf:` line or the tracker's rec dump, never from `rebuild/oracles/self_symbols.tsv` alone** (R507-4).
**Run pk_all with `--leaf=<the row's Leaf>` every time**, and check that the TSV's `# leaf` line names the row's self (R508-5).

## Work, in order
1. **The seven stand-in CCreatureActionBase slot selves (R513-3: base first).** CCreatureActionBase.h declares the 70 retail slots, and
   seven inherited slots have stand-in landed selves (NF513 CENSUS_CCA.tsv). They come before any CCreatureAction_<X> class unit.
   - First a table, SLOTS_CAB.tsv: for each slot, its landed row, the PDB spelling in two sets (or one, under the owner's ruling), its
     shape (self respell, letters, body), and whether it needs a header change.
   - Then one unit per slot that needs no header change, in the G1 / R1 form, with its census in R512-1's recall-control form.
   - **Stop rule:** a slot that needs a header change gets its route written and is skipped. Stop after four units.
2. **0x004437C0's self (HP19 NAME_FIXES).** The landed row carries `@OnDie@4`, but retail 0x004437C0 is `DeleteData<CDrawStatUpdates>`
   (`?DeleteData@?$CCountedPointer@VCDrawStatUpdates@NPlayerGui@@@@SIXPAX@Z`).
   - Run the RHP5-9 census first: every landed object emitting that name, each with pk_all `--leaf`. A pick-any NEQ copy holds the
     respell; port that row first, or write it down.
   - Then the respell unit.
3. **The AddToRenderList identity table (F513-2): a table only.** `?AddToRenderList@CThing@@QAEXXZ` is the self of both 0x008E5FB0 and
   0x004C7AC0. Write IDENTITY_ADDTORENDERLIST.tsv in the 0x00693EF0 form:
   - label_trust.py for each address;
   - every PDB name at each address;
   - the fold test, by length and hash only, no bytes;
   - the callers of each address and the classes they belong to.

   End with which address owns the name and the route for the other. Generate nothing.

**Not yours:** HP20's rows, CCreatureAction_<X> class units (HP21, after item 1), 0x00724010 (HP21), the GetSubDef family, 0x013CAA68,
the MULTI_TARGET respells, 0x009A60D0, the floor0.c unit, and the r449d mapping.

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
- Every catalog name character-for-character in a PDB set, or registered best-evidence with its basis. a one-PDB name needs
  no descriptive line (owner, 2026-11-30).
- Every T3 line naming a target in any column, matched by tag and address (R499-8); pull and restore (R505-1), or close it when the unit
  answers it.
- **Option S thin rows** carry `S` in the `kind` column of UNITS.tsv.

## Hand-back
- land_scripted run dirs under `batches/<n>/`, each with rows.txt, `head/payload.json`, `orig/`, a `// Leaf:` line on every self row,
  and SELF_SYMBOLS.tsv.
- `tools/` (incl. `tools/PATCHES/`), `tracker/`, `SLOTS_CAB.tsv`, `IDENTITY_ADDTORENDERLIST.tsv`, `DATUMS.md`, CATALOG.tsv, DESCRIPTIVE.tsv, DATUM_WITNESSES.tsv,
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
