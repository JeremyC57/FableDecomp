# NF518 (2026-11-30): the AbilityButtons / GuildSeal DeleteData and Reset rows, the two std list self respells (0x00440770, 0x00655B4E), 0x0043E420 as an Option S thin row of 0x00438230 (no header changes)

NF517 landed 6 rows (agree_pdb 31,973):
- 0x008C74F0's GetTrollBattle copy now reads EQ 182 by route (b), so its letters landed as an Option S unit with 0x008C7D30;
- the CDraw2DText ctor 0x0064DA8A is on its header;
- the 2DText and QuickAccessIcons DeleteData / Reset rows (0x00443890, 0x00444750, 0x00445120).

Its hand-back is in `rebuild/candidates/manual/pending/2026-11-30_nf517_handback/`. Ruling R517-1 and the vftable duplicate-pair note
are in the batch brief.

**One PDB (owner, 2026-11-30): "One pdb, use the name but note that it is one".** A one-PDB self needs no descriptive line; the expected
move is agree_pdb.

**r449d's NPlayerGui mapping is live:** compute every strict HEAD side fresh.
- **UNITS.tsv:** the `unit` column is each row's own address (a binder: its owner row's address), never a run name (RHP22-1).
- **RESULTS.tsv:** a row whose self does not change puts that self in both the old and new columns, never `-`.
- **land_scripted:** it holds a row whose address appears as `0x<addr>` in any T3_PORT_QUEUE line's column 2 or 3. List every such
  line in T3_PULL.tsv, with close or pull-and-restore.
- **Vftable slots:** for every row whose object emits a `??_7`, read the `.rdata` DIR32 slots (llvm-objdump -r). A slot pair the table
  lacks gets a HAND_TABLE_CHANGES line. apply_table keys a binding on (symbol, target), so a pair already recorded under another
  witness is a duplicate, not missing (NF517 K1).

This brief has three items. Write each item's result into NOTES.md as soon as it is done, and hand back after item 3 or when context is
getting short. env.sh `cd`s into the repo: write only to absolute paths under your folder.

## Read only
- **The batch brief:** the top section of `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md`, and its
  rulings from "NF487 (2026-11-29" to the end (through R517, RHP23, the one-PDB ruling and the r449d note).
- **NF517's hand-back:** NOTES.md, batches/J1 (the DeleteData / Reset form on the shared headers), FOLLOWUPS.tsv (F517-2), tools/ and
  tracker/.
- **HP23's hand-back:** `pending/2026-11-30_hp23_handback/`: NOTES.md, and UNITS/hp23_ab_dtor and UNITS/hp23_gs_dtor (the drawer
  pairs your rows call), RULINGS_NEEDED.tsv (RHP23-1 / RHP23-2).
- **NF516's hand-back:** `pending/2026-11-30_nf516_handback/`: FOLLOWUPS.tsv (F516-2, 0x0043E420).
- **The landing READMEs:** `batches/2026-11-30_landing_nf517_{g1,k1,j1}/README.md`, and
  `batches/2026-11-30_landing_hp23_ab_dtor/README.md` with its R495_2_REWITNESS.tsv (the two `Cleanup_` hand lines).
- Copy the tools into your folder and fix their hard-coded agent paths first.
- **The plan:** `docs/pipeline/NAMING_QUEUE_PLAN.md`. **Debt:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv`. **Holds:**
  `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv` (lines 88 and 89).
- docs/pipeline/GOTCHAS.md, by grep only: nf499, nf501, R502, R503-6, row_sha1, anchor, land_scripted, head/payload, Option S,
  s_unit_check, witness501, self_symbols, pk_all, --leaf, FABLE_ROOT, /dev/null, r449d, vftable, RESULTS.

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF518/`, lock owner `NF518`.

**HP24 has handed back** (header lane). The coordinator is landing its two units now, and their rows carry COORD locks while it does:
- the CDrawMeleeActionButtonEffects pair 0x004420D0 / 0x00443010;
- the MiniMap pair 0x00443CF0 / 0x00444E90.

Stay off those rows and its locks.

The coordinator locks rows as COORD while it lands; a COORD lock is "come back later", not a hold. Lock only the rows you edit. A
compile-only census, link set or pk read takes no lock. Build your own caches and recompute before each batch, because HEAD moves under you.

**A row's self comes from its `// Leaf:` line or the tracker's rec dump, never from `rebuild/oracles/self_symbols.tsv` alone** (R507-4).
**Run pk_all with `--leaf=<the row's Leaf>` every time**, and check that the TSV's `# leaf` line names the row's self (R508-5).

## Work, in order
1. **The AbilityButtons and GuildSeal DeleteData / Reset rows, in NF517 J1's form** (R514-1, RHP23-1).
   - The rows:
     - 0x004439C0 (`@OnDie@4`) -> `DeleteData<CDrawAbilityButtons>`;
     - 0x00444980 (Reset<CDrawAbilityButtons>);
     - 0x004454E0 (`@OnDie@4`) -> `DeleteData<CDrawGuildSeal>`;
     - 0x00445520 (Reset<CDrawGuildSeal>).
   - Each row defines the same opt-ins as its landed drawer pair row (the `..._PASS23` opt-in plus `..._IMPLICIT_DTOR`; see
     UNITS/hp23_ab_dtor and UNITS/hp23_gs_dtor).
   - The DeleteData rows must call the landed drawer `??1` (0x00441EE0 `??1CDrawAbilityButtons@NPlayerGui@@QAE@XZ`, 0x00444ED0
     `??1CDrawGuildSeal@NPlayerGui@@QAE@XZ`) through the shared NPlayerGui headers, not their local stand-ins.
   - Then delete the two R495-2 hand lines in TABLE_CHANGES (each re-derived GONE from the new object):
     - `?Cleanup_00441ee0@T@@QAEXXZ 00441ee0 004439c0`;
     - `?Cleanup_00444ed0@T@@QAEXXZ 00444ed0 004454e0`.
   - Expected: 0x00441EE0 and 0x00444ED0 go split -> agree_pdb, and the four rows -> agree_pdb.
   - GuildSeal's `~deque` takes RHP23-2's row-local declaration-only form if its shared body is NEQ in your objects. Say which.
   - Each row's own RHP5-9 census first. Relabel the catalog (CATALOG_FIELDS.tsv / CATALOG.tsv). Grep rebuild/src/compiled for the old
     stand-in spellings in code (not comments).
2. **The two std list self respells (HOLDS line 89, F517-2), each with its binder census.**
   - **0x00440770:** today `?clear@?$_List_base@UCListRecordWithWideStringAt24@@@std@@QAEXXZ` (a stand-in). 0x00443140 and 0x00646567
     already bind the std `?clear@?$_List_base@VCEnginePrimitive2DText@@V?$allocator@VCEnginePrimitive2DText@@@std@@@std@@QAEXXZ`
     there. Respell the self to that std spelling, and move every remaining binder of the old spelling, each its own UNITS.tsv row.
   - **0x00655B4E:** today `?std_list_allocate_sentinel_0x34@@YIPAPAXPAPAXPAX1@Z` (a stand-in). K1's pick-any STLport
     `??0?$_List_base@VCEnginePrimitive2DText@@V?$allocator@VCEnginePrimitive2DText@@@std@@@std@@QAE@ABV?$allocator@VCEnginePrimitive2DText@@@1@@Z`
     reads EQ 27 there. Respell the self to it, with the same binder census.
   - **Guard:** either address may be shared by several element types with the same node shape (identical COMDAT folding). A
     binder whose element type is not provably `CEnginePrimitive2DText` is a hold, not a respell: write it into HOLDS.tsv with the
     evidence.
   - Gates for both: leaf raw-equal on the STLport instantiation form, pk_all `--leaf` on every binder's new object, a definer link
     with 0 duplicates (a pick-any COMDAT is not a duplicate; say so with the count), and the expected tracker move (agree_std or
     split -> agree, stated before the run).
   - **Stop rule:** if a respelled self does not reproduce raw-equal after two spellings, write the difference (sizes, the first
     differing instruction class, no bytes) and go on.
3. **F516-2: 0x0043E420 as an Option S thin row of 0x00438230** (HOLDS line 88).
   - Today 0x0043E420 (self `??_9@$BA@AE`, a vcall thunk) carries a copy of 0x00438230's ClearGui TU text instead of an Option S
     include, so a link shows a `?ClearGui` duplicate.
   - First decide from the bytes and the PDBs whether 0x0043E420 is a member of 0x00438230's TU (Option S) or retail's separate
     function. Write the evidence either way.
   - If it is a member: make it an Option S thin row of 0x00438230, with `S` in UNITS.tsv's kind column, R503-1 / R500-3 grading,
     s_unit_check, and a definer link where HEAD's `?ClearGui@CPlayerGui@@QAEXXZ` duplicate goes 1 -> 0. State the planted control's
     expected count before the run.

**Not yours:**
- HP24's rows (above);
- for NF519, after HP24 lands: the Melee and MiniMap DeleteData / Reset rows 0x00443AA0, Melee's Reset, 0x00445350 and 0x00445400;
- the QuestInfo drawer rows, and 0x0043B570;
- the GetSubDef family (F517-1), 0x013CAA68, the MULTI_TARGET respells, 0x009A60D0;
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
