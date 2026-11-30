# NF520 (2026-11-30): the QuestInfo DeleteData / Reset rows and ctor, then a first batch of PDB-name vftable-slot respells (no header changes)

NF519 landed 5 rows (agree_pdb 31,985):
- the Melee and MiniMap DeleteData / Reset rows (0x00443CF0's split closes);
- 0x006541D1 CDraw2DText::Draw on its header (0x00440770 at 3 spellings).

HP25 landed the CDrawQuestInfo pair (0x00443D70 / 0x00444EB0) on engine/NPlayerGui_CDrawQuestInfo.h and the 0x0043B570 unit. Its
re-witness added the R495-2 line `?Cleanup_00443d70@T@@QAEXXZ 00443d70 00445370`, so 0x00443D70 reads split_fixable until your item 1.
Its slot-derive pilot (count only, RHP25-5) is your item 2's source. The hand-backs are in
`rebuild/candidates/manual/pending/2026-11-30_{nf519,hp25}_handback/`.

**One PDB (owner, 2026-11-30): "One pdb, use the name but note that it is one".** A one-PDB self needs no descriptive line; the expected
move is agree_pdb.

**r449d's NPlayerGui mapping is live:** compute every strict HEAD side fresh.
- **UNITS.tsv:** three columns, `address / unit / kind` (kind `-`, or `S` for an Option S thin row). The unit is each row's own address
  (a binder: its owner row's address), never a run name (RHP22-1).
- **RESULTS.tsv:** a row whose self does not change puts that self in both the old and new columns, never `-`.
- **land_scripted:** it holds a row whose address appears as `0x<addr>` in any T3_PORT_QUEUE line's column 2 or 3. List every such
  line in T3_PULL.tsv, with close or pull-and-restore.
- **Vftable slots:** for every row whose object emits a `??_7`, read the `.rdata` DIR32 slots (llvm-objdump -r). A slot pair the table
  lacks gets a HAND_TABLE_CHANGES line. apply_table keys a binding on (symbol, target), so a pair already recorded under another
  witness is a duplicate, not missing (NF517 K1).
- **Size-optimised rows:** `#pragma optimize` lines go after the includes (GOTCHAS, F519-3).

This brief has two items. Write each item's result into NOTES.md as soon as it is done, and hand back after item 2 or when context is
getting short. env.sh `cd`s into the repo: write only to absolute paths under your folder.

## Read only
- **The batch brief:** the top section of `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md`, and its
  rulings from "NF487 (2026-11-29" to the end (through RHP25, R518, the one-PDB ruling and the r449d note).
- **NF519's hand-back:** NOTES.md and batches/A1 (the drawer DeleteData / Reset form on a landed pair), tools/ and tracker/.
- **HP25's hand-back:**
  - UNITS/hp25_questinfo_dtor (the QuestInfo pair's preamble);
  - SLOT_NAME_FIXES.tsv, evidence/i3/attribution.txt and NOTES.md item 3 (the slot pairs and how they were classified);
  - tools/slot_derive.py.
- **NF517's hand-back:** `pending/2026-11-30_nf517_handback/`: batches/K1 (the ctor-on-header form with its vftable slots).
- **The landing READMEs:** `batches/2026-11-30_landing_hp25_{cplayergui_ctor,questinfo_dtor}/README.md` and
  `batches/2026-11-30_landing_nf519_a1/README.md`.
- Copy the tools into your folder and fix their hard-coded agent paths first.
- **The plan:** `docs/pipeline/NAMING_QUEUE_PLAN.md`. **Debt:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv`. **Holds:**
  `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`.
- docs/pipeline/GOTCHAS.md, by grep only: nf499, nf501, R502, R503-6, row_sha1, anchor, land_scripted, head/payload, Option S,
  s_unit_check, witness501, self_symbols, pk_all, --leaf, FABLE_ROOT, /dev/null, r449d, vftable, RESULTS, claim, pragma.

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF520/`, lock owner `NF520`.

**The other agent is HP26** (header lane, lock owner HP26). Its rows:
- a witness501 vftable-slot reader (a tool; no rows);
- the MiniMap overrides 0x00643DE5 / 0x00644660 and the MiniMap ctor 0x0064E83F;
- the CDrawDamage / CDrawHighlightingTargetingCursor drawers: 0x00442D50, 0x00442E60, 0x00443840, 0x00443930, 0x004446E0, 0x004448A0,
  0x0064D3DA and 0x006542A4.

Stay off those rows and its locks.

The coordinator locks rows as COORD while it lands; a COORD lock is "come back later", not a hold. Lock only the rows you edit. A
compile-only census, link set or pk read takes no lock. Build your own caches and recompute before each batch, because HEAD moves under you.

**A row's self comes from its `// Leaf:` line or the tracker's rec dump, never from `rebuild/oracles/self_symbols.tsv` alone** (R507-4).
**Run pk_all with `--leaf=<the row's Leaf>` every time**, and check that the TSV's `# leaf` line names the row's self (R508-5).

## Work, in order
1. **The QuestInfo DeleteData / Reset rows and ctor, in NF519 A1's form.**
   - **The rows:**
     - 0x00445370 `@OnDie@4` -> `DeleteData<CDrawQuestInfo>`. It must call the landed `??1` 0x00443D70 through the shared header, with
       the landed pair's preamble (`FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE` and the RHP23-2 `~_List_base<long>` declaration, if its
       object needs them).
     - 0x00445470 Reset<CDrawQuestInfo>.
   - Then delete the R495-2 hand line `?Cleanup_00443d70@T@@QAEXXZ 00443d70 00445370` (re-derived GONE). Expected: 0x00443D70
     split_fixable -> agree_pdb, and both rows -> agree_pdb.
   - **The ctor 0x0064F659** (today a stand-in self; HP20 DRAWERS: split_fixable). Port it onto the header in NF517 K1's form:
     - `FABLE_RETAIL_CDRAWQUESTINFO_CTOR_PASS23` declares the PDB ctor; check its spelling in both PDB sets;
     - read every `??_7` slot its object emits against rtti-vtables-full.tsv;
     - if it needs a header change (a missing override or declaration), stop on it and write what the header lane must add (do not edit
       headers).
   - Each row's own RHP5-9 census first. Relabel the catalog. Grep rebuild/src/compiled for the old stand-in spellings in code.
2. **A first batch of PDB-name vftable-slot respells, from HP25's SLOT_NAME_FIXES.tsv** (RHP25-5: a naming queue, each unit with its
   own slot line).
   - **Take the rows with:**
     - `symbol_in_pdb = y`;
     - `self_in_pdb = n`;
     - `kind = same_scope` (69 pairs).

     These are slots whose PDB name is the same member of the same class as the target's made-up self. Drop HP26's rows and any target
     with an open claim or lock.
   - **For each target:**
     - confirm the pair from the landed object yourself (llvm-objdump `.rdata` DIR32 on the witness row's HEAD object, against
       rtti-vtables-full.tsv);
     - check the PDB name in the PDB name sets;
     - respell the target row's self to the PDB name;
     - move every binder of the old self (each its own UNITS.tsv row);
     - add the slot line `(symbol, target)` in HAND_TABLE_CHANGES.tsv if the table lacks it.
   - **Gates per row:** the standard tail (vland HEAD = new, leaf raw-equal, pk_all `--leaf` 0 NEQ, name_gate no worse, a definer link,
     callee pairs, the tracker with expected moves stated first).
   - At most 50 rows per batch. Start with the first 30 targets in file order. Hand back what is gated, and list the rest with their
     status in SLOT_QUEUE.tsv.
   - **Stop rule:** a target whose slot pair does not reproduce from the landed object, or whose PDB name is in neither PDB set, is not
     respelled. Write it in SLOT_QUEUE.tsv with the reason.

**Not yours:**
- HP26's rows (above);
- the four stat-bar DeleteData rows (0x00444D90, 0x00444DD0, 0x00444E10, 0x00444E50);
- the held `list_T_` binders 0x00440EC0 / 0x004422F0 (F518-2);
- SLOT_NAME_FIXES kinds other than same_scope, and any slot pair whose target self is already a PDB name;
- the GetSubDef family (F517-1), 0x013CAA68, the MULTI_TARGET respells, 0x009A60D0;
- the r449d HOLDS rows, and F514-6 (tools).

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
