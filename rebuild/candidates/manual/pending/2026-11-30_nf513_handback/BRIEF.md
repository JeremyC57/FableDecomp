# NF513 (2026-11-30): the CCreatureAction destructor-family census, the r449d NEQ count, 0x006AFDE0's GetAirResistance respell (no header changes)

NF512 landed 0x00CA3EF0 as the lsp.c unit's fifth thin row and respelled 0x0049E740 to `?DeleteCheckPointSave@CWorld@@SIXXZ`
(agree_pdb 31,907). Its identity table shows 0x00693EF0 is `??1CCreatureActionBase@@UAE@XZ`, not a fold. Rulings R512-1..3 are in the
batch brief.

This brief has three items. Items 1 and 2 are tables only, for the next header brief. Write each item's result into NOTES.md as soon as it
is done, and hand back after item 3 or when context is getting short. env.sh `cd`s into the repo: write only to absolute paths under
your folder.

## Read only
- **The batch brief:** the top section of `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md`, and its
  rulings from "NF487 (2026-11-29" to the end (through R512 and RHP18, and the one-set suspension note).
- **NF512's hand-back:** `rebuild/candidates/manual/pending/2026-11-30_nf512_handback/` (NOTES.md, IDENTITY_00693EF0.tsv,
  FOLLOWUPS.tsv F512-1..5, tools/ incl. fold512.py / binders512.py / vtstore512.py / callers512.py, batches/R1: the self-respell form).
  **HP18's:** `pending/2026-11-30_hp18_handback/` (evidence/i3/r449d_nplayergui_count.txt: the 221 / 68 count and its rows).
  **NF511's:** `pending/2026-11-29_nf511_handback/CENSUS_DTOR.tsv`. The landing READMEs are
  `batches/2026-11-30_landing_nf512_{s2,r1}/README.md`.
  Copy the tools into your folder and fix their hard-coded agent paths first.
- **The plan:** `docs/pipeline/NAMING_QUEUE_PLAN.md`. **Debt:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv`. **Holds:**
  `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`.
- docs/pipeline/GOTCHAS.md by grep only (nf499, nf501, R502, R503-6, row_sha1, anchor, land_scripted, head/payload, Option S,
  s_unit_check, witness501, self_symbols, pk_all, --leaf, FABLE_ROOT, /dev/null).

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF513/`, lock owner `NF513`.

**The other agent is HP19** (header lane, lock owner HP19): 0x00686240, 0x0057D8BE, 0x0043B570, 0x00441B90 and 0x00442CC0. Stay off its locks.

The coordinator locks rows as COORD while it lands; a COORD lock is "come back later", not a hold. Lock only the rows you edit. A
compile-only census, link set or pk read takes no lock. Build your own caches and recompute before each batch, because HEAD moves under you.

**A row's self comes from its `// Leaf:` line or the tracker's rec dump, never from `rebuild/oracles/self_symbols.tsv` alone** (R507-4).
**Run pk_all with `--leaf=<the row's Leaf>` every time**, and check that the TSV's `# leaf` line names the row's self (R508-5).

## Work, in order
1. **The CCreatureAction destructor-family census (R512-3): a table only, CENSUS_CCA.tsv.** For each of the nine binders of
   0x00693EF0 (NF512 IDENTITY_00693EF0.tsv) and each class they belong to, write:
   - the binder's landed self (`// Leaf:` line or rec dump), and whether it is a `??_G` row with the destructor inlined (vftable slot 0)
     or a `??1` row;
   - its class's `??_7` emitters and ctor rows, **measured on compiled objects**, not text (one compile-only census; no locks);
   - its header status: `engine/<Class>.h` exists, is retail-sized, defines the dtor;
   - for 0x008ABAA0 (SitDown, one source), a second source: the vftable its own body stores, and whether its caller sits in a slot of
     rtti-vtables-full.tsv.

   End with the classes sorted by fewest blockers, and the route for the first one. Generate nothing.
2. **The r449d leaf-referenced NEQ count (RHP17-3): a count only.** HP18 counted 68 landed rows that would flip to HEADER_POLICY if r449d
   mapped `NPlayerGui_<Class>.h`. For each of the 68, run pk_all `--leaf` on its HEAD object and count the leaf-referenced NEQ copies
   (col 8 = y): these rows would become R502-2 holds. Write R449D_NEQ.tsv and the total.
3. **0x006AFDE0's GetAirResistance respell (HP16 NAME_FIXES).**
   - The landed self is `?GetAirResistance@CTCPhysicsBase@@QAEMXZ`. Both PDB sets give `?GetAirResistance@CTCPhysicsBase@@QBEMXZ`
     (public const). No header in rebuild/include declares GetAirResistance (the coordinator's grep).
   - The binders are 0x008E5670 (the QAE spelling) and 0x00724010 (`?GetAirResistance@CTCPhysicsStandard@@QAEMXZ`; this row is on
     engine/CTCPhysicsBase.h's flat VIRTUALS view, HP16).
   - Do the respell with its census (R512-1's recall-control form) and the binder respells in one unit.
   - **Stop rule:** if a binder can only reach the const spelling through a declaration in a shared header, write the route and stop:
     that part is header lane.

**Not yours:** HP19's rows, the GetSubDef family, 0x013CAA68, the MULTI_TARGET respells, 0x009A60D0, the floor0.c unit (F512-3: a
HOLDS line for now), and the file-statics tracker rule (R510-5).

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
- `tools/` (incl. `tools/PATCHES/`), `tracker/`, `CENSUS_CCA.tsv`, `R449D_NEQ.tsv`, `DATUMS.md`, CATALOG.tsv, DESCRIPTIVE.tsv, DATUM_WITNESSES.tsv,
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
