# NF519 (2026-11-30): the Melee / MiniMap DeleteData and Reset rows, the MiniMap ctor 0x0064E83F on its typed class, then (on the coordinator's word) 0x006541D1 (no header changes)

NF518 landed (agree_pdb 31,976 -> about 31,982):
- the AbilityButtons and GuildSeal DeleteData / Reset rows, with their two `Cleanup_` hand lines deleted;
- the std list selves 0x00655B4E (agree_std) and 0x00440770 (a narrowing: two held `list_T_` binders keep it split, R518-2);
- 0x0043E420 as an Option S thin row of 0x00438230 (the `?ClearGui` duplicate is gone).

Its hand-back is in `rebuild/candidates/manual/pending/2026-11-30_nf518_handback/`. Rulings R518-1 / R518-2 are in the batch brief.

HP24 landed the Melee pair (new opt-in `FABLE_RETAIL_NPLAYERGUI_CDRAWMELEEACTIONBUTTONEFFECTS_HP24`) and the MiniMap pair. The MiniMap
pair is on engine/CDrawMiniMap.h's existing `FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_TYPED_PASS26` class, never a new header (RHP24-2).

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

This brief has three items. Item 3 starts only when the coordinator messages you that NF518's B1 has landed. Write each item's result
into NOTES.md as soon as it is done, and hand back after item 3 (or after item 2 if no message has come), or when context is getting
short. env.sh `cd`s into the repo: write only to absolute paths under your folder.

## Read only
- **The batch brief:** the top section of `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md`, and its
  rulings from "NF487 (2026-11-29" to the end (through R518, RHP24, the one-PDB ruling and the r449d note).
- **NF518's hand-back:** NOTES.md, batches/A1 (the drawer DeleteData / Reset form on the landed pairs), FOLLOWUPS.tsv (F518-1),
  HOLDS.tsv, tools/ and tracker/.
- **NF517's hand-back:** `pending/2026-11-30_nf517_handback/`: batches/K1 (the ctor-on-header form: 0x0064DA8A, both vftable slots).
- **HP24's hand-back:** `pending/2026-11-30_hp24_handback/`: NOTES.md, and UNITS/hp24_melee_dtor plus
  UNITS/hp24_minimap_dtor/alt_typed (the landed pair forms), DEBT.tsv.
- **The landing READMEs:** `batches/2026-11-30_landing_hp24_{melee_dtor,minimap_dtor}/README.md`, `batches/2026-11-30_landing_nf518_a1/README.md`
  and `batches/2026-11-30_landing_nf517_k1/README.md`.
- Copy the tools into your folder and fix their hard-coded agent paths first.
- **The plan:** `docs/pipeline/NAMING_QUEUE_PLAN.md`. **Debt:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv`. **Holds:**
  `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv` (the HP24 landing lines for 0x0064E83F / 0x00643DE5 and
  0x00445350 / 0x00445400 / 0x00443AA0).
- docs/pipeline/GOTCHAS.md, by grep only: nf499, nf501, R502, R503-6, row_sha1, anchor, land_scripted, head/payload, Option S,
  s_unit_check, witness501, self_symbols, pk_all, --leaf, FABLE_ROOT, /dev/null, r449d, vftable, RESULTS.

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF519/`, lock owner `NF519`.

**The other agent is HP25** (header lane, lock owner HP25). Its rows:
- the CDrawQuestInfo pair 0x00443D70 / 0x00444EB0 and their binders;
- the 0x0043B570 unit (CPlayerGui::CPlayerGui);
- a read-only slot-derive pilot (no locks).

Stay off those rows and its locks.

The coordinator locks rows as COORD while it lands; a COORD lock is "come back later", not a hold. Lock only the rows you edit. A
compile-only census, link set or pk read takes no lock. Build your own caches and recompute before each batch, because HEAD moves under you.

**A row's self comes from its `// Leaf:` line or the tracker's rec dump, never from `rebuild/oracles/self_symbols.tsv` alone** (R507-4).
**Run pk_all with `--leaf=<the row's Leaf>` every time**, and check that the TSV's `# leaf` line names the row's self (R508-5).

## Work, in order
1. **The Melee and MiniMap DeleteData / Reset rows, in NF518 A1's form** (R514-1, RHP23-1).
   - **Melee:**
     - 0x00443AA0 DeleteData<CDrawMeleeActionButtonEffects> (agree_pdb, but on a row-local bodiless class);
     - 0x00444B40 Reset<CDrawMeleeActionButtonEffects> (agree_pdb).

     Move both onto the shared header with the landed pair's define set (including the HP24 opt-in). This closes T3 nf334 /
     0x004420D0 (list it in T3_PULL.tsv as close).
   - **MiniMap:**
     - 0x00445350 `@OnDie@4` -> `DeleteData<CDrawMiniMap>`;
     - 0x00445400 Reset<CDrawMiniMap>.

     Both are on engine/CDrawMiniMap.h `_TYPED_PASS26`, with the landed pair's define set. Then delete the R495-2 hand line
     `?Cleanup_00443cf0@T@@QAEXXZ 00443cf0 00445350` in TABLE_CHANGES (re-derived GONE).
   - **Expected:** 0x00443CF0 goes split_fixable -> agree_pdb, 0x00445350 and 0x00445400 go to agree_pdb, and the Melee rows stay
     agree_pdb.
   - Each row's own RHP5-9 census first. Relabel the catalog. Grep rebuild/src/compiled for the old stand-in spellings in code.
2. **The MiniMap ctor 0x0064E83F onto engine/CDrawMiniMap.h `_TYPED_PASS26`, in NF517 K1's form.**
   - Today its self is a stand-in. Its local model emits `??_7CDrawMiniMap@NPlayerGui@@6B@` with slot 0 the made-up
     `?v00@CDrawMiniMap@NPlayerGui@@UAEXXZ`, recorded by an R495-2 hand line against 0x00643DE5.
   - On the typed class, retail vftable 0x0125A634 has:
     - slot 0 = 0x00643DE5 `?ClearPrimitivesIfNecessary@CDrawMiniMap@NPlayerGui@@UAEXXZ`;
     - slot 1 = 0x00644660 `?ClearPrimitives@CDrawMiniMap@NPlayerGui@@UAEXXZ`.

     Check which slot order the typed class and CDrawBase give, and whether the CDrawBase `..._VSLOTS` opt-in is needed (HP24 census).
   - Respell the self to the PDB ctor `??0CDrawMiniMap@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z`
     (check the spelling in both PDB sets).
   - **Gates:** `??_7` definers with a planted control (RHP10-7 probe); both slots read against rtti-vtables-full.tsv.
   - Then delete the `?v00@CDrawMiniMap@NPlayerGui@@UAEXXZ 00643de5 0064e83f` hand line. Expected: 0x00643DE5 goes split_unknown ->
     agree_pdb, and 0x0064E83F goes to agree_pdb.
   - **Stop rule:** after two spellings that do not reproduce raw-equal, write the difference (sizes, the first differing instruction
     class, no bytes) and go on.
3. **Only after the coordinator's message that NF518 B1 landed: F518-1, 0x006541D1 (CDraw2DText::Draw) onto engine/NPlayerGui_CDraw2DText.h**
   (the K1 / 0x00646567 form).
   - Today it binds 0x00440770 as `?clear@CRetailTextList@NPlayerGui@@QAEXXZ` through its row-local list model.
   - On the header it binds the std `?clear@?$_List_base@VCEnginePrimitive2DText@@...` that 0x00440770 now carries. Expected:
     0x00440770 loses one spelling (it stays split for the two held `list_T_` binders, R518-2).
   - Same gates. **Stop rule:** as item 2.

**Not yours:**
- HP25's rows (above), including QuestInfo's DeleteData / Reset rows 0x00445370 / 0x00445470 (after HP25's pair lands);
- the two held `list_T_` binders 0x00440EC0 / 0x004422F0 (F518-2);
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
