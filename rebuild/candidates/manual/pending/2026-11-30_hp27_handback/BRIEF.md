# HP27 (2026-11-30): the Damage / HTC drawer port, the four stat-bar DeleteData copies, a fresh bulk vftable-slot derive (output only) (three items only)

HP26 handed back (the coordinator is landing it now):
- a vftable-slot reader for witness501 (`llvm-readobj -r`, `slots_obj`, `--table`, `--no-slots`, `W501_OWNER`, `W501_COMPILE_ONLY`);
- the MiniMap overrides + ctor unit (0x0064E83F, 0x00643DE5, 0x00644660) on three add-only opt-ins (`CDrawMiniMap.h _HP26_VIRTUALS`,
  `CMiniMapDisplay.h _HP26_DECLS`, `CFadeInFadeOutBase.h _HP26_CTOR`);
- a probe for the Damage / HTC drawers.

Its hand-back will be in `rebuild/candidates/manual/pending/2026-11-30_hp26_handback/`. Until then, read
`/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP26/` (read only).

**Rulings for you (coordinator via the advisor):**
- **RHP26-1:** slot pairs land through two channels only.
  - At a landing: the re-witness reader treats a missing slot pair of a listed row as an R495-2 repair.
  - In bulk: only pairs whose symbol equals the target's self (after the `??_E` fold), derived from fresh HEAD compiles, in their own
    batch dir, with 0 tracker moves.
  - Everything else waits (RHP25-5). Your item 3 is the bulk input. It produces files, and nothing is applied.
- **RHP26-2:** a slot whose target is the emitting row itself is skipped only when the slot symbol equals the row's own Leaf. Otherwise
  the row's own vftable contradicts its self, so the pair is emitted.
- **RHP26-3:** a declaration-only explicit specialization of a std destructor in a shared header is allowed as an add-only opt-in,
  under RHP23-2's conditions:
  - the link set includes the definer row, with no new non-CRT unresolved references;
  - the objects carry the name as UND only.

  First try the plain STLport instantiation in a TU without the opt-in. A row-own body needs a DEBT line on the header body. NF518's
  guard applies: check the spelling in FableWin, and census the retail call sites. If another element type binds the address, bring
  it back as a ruling.
- **RHP26-4:** equiv_check runs on a per-entry mirror of HEAD for `inc_head`, never a symlink to the repo include tree, so `__FILE__`
  matches.

**RHP24-2:** before building any header, grep rebuild/include for every header and opt-in that already defines the class. Land on an
existing definition; never add a parallel one.

**r449d's NPlayerGui mapping is live:** after building or changing a drawer header, count the landed rows `shared_header_redefinitions`
flags for it, and port any that flip (HP21-1 / RHP22-2) or write them down as holds.

**One-PDB names (owner, 2026-11-30):** "One pdb, use the name but note that it is one". A self in one PDB set needs no descriptive line;
expect agree_pdb.

**UNITS.tsv** is `address / unit / kind`, with the row's own address as its unit (RHP22-1). **RESULTS.tsv:** a row whose self does not
change puts it in both the old and new columns.

**A body change to an existing header** needs every includer recompiled HEAD v new: equal grades and objeq equal (RHP14-1, HP23).
Use `FABLE_STATIC_ASSERT_AT(<HEAD line>)` pins when you insert lines above an assert.

Write each item's result into NOTES.md as soon as it is done. Hand back after item 3, or when context is getting short.

You are the only agent that may change `rebuild/include`.
- Work in a sandbox include tree in your folder. `FABLE_HDR_OVERLAY` puts a directory ahead of rebuild/include; set it for the
  new-side compile only. The coordinator lands it.
- **New declarations go in a new opt-in, never in one that landed rows already define (RHP15-6).** An opt-in lands with its first
  definer (RHP20-2).
- env.sh `cd`s into the repo: write only to absolute paths under your folder.

## Read only
- `/home/user/FableDecomp/CLAUDE.md`: the shared-header rule, byte purity, and names.
- `docs/pipeline/NAMING_QUEUE_PLAN.md` and docs/pipeline/ASM_RULES.md.
- docs/pipeline/GOTCHAS.md, by grep only: LNK2005, pick-any, equiv_check, pin_asserts, r449d, land_scripted, head/payload, R503-6,
  row_sha1, witness501, self_symbols, pk_all, --leaf, FABLE_ROOT, /dev/null, ln -s, overlay, absolute, vftable, RESULTS, claim, pragma.
- `rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md`: the top section, and the rulings from "NF487 (2026-11-29" to the end
  (through RHP25, R518, the one-PDB ruling and the r449d note).
- **HP26's folder:**
  - NOTES.md item 3 (the cause: one-line `_body` models in 0x0043B570, and the out-of-line member destructors 0x0043FCF0 /
    0x00A01C10);
  - evidence/i3/ (probe_headers/, PROBE_HEADERS.diff, 0043b570_scratch.cpp, the pk TSVs);
  - tools/witness501.py (the slot reader), and the item 1 notes on how to drive it.
- **HP25's hand-back:** `pending/2026-11-30_hp25_handback/`:
  - UNITS/hp25_cplayergui_ctor (0x0043B570's landed form);
  - evidence/i3/SLOT_CANDIDATES.tsv, SLOT_NAME_FIXES.tsv and attribution.txt (the pilot your item 3 replaces);
  - tools/slot_attrib.py.
- The landing READMEs are `batches/2026-11-30_landing_hp25_*/README.md` and `batches/2026-11-30_landing_nf519_a1/README.md`.
- Copy what you use into your folder and fix the hard-coded agent paths first.
- **Debt:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv` (the RHP25-2 Damage / HTC and stat-bar lines). **Holds:**
  `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`.
- **RTTI:** `rebuild/manifest/rtti-vtables-full.tsv`. **Layouts:** `ghidra_out/struct_layouts_egor.tsv`.

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP27/`, lock owner `HP27`.

**The naming agent beside you is NF520** (lock owner NF520). Its rows:
- QuestInfo DeleteData / Reset 0x00445370 / 0x00445470 and the ctor 0x0064F659;
- a batch of same_scope PDB-name slot respells from HP25's SLOT_NAME_FIXES.tsv (see its locks).

Stay off those rows and its locks. The coordinator is landing HP26's MiniMap rows 0x0064E83F, 0x00643DE5 and 0x00644660 (COORD / HP26
locks): stay off them too. A COORD lock is "come back later", not a hold.

**Locks:** lock only the rows you edit. A compile-only census, link set or pk read needs no lock. List your locks in LOCKS.txt.

**Sandbox roots:** make every symlink with `ln -sfn`. After building a root, run
`find /home/user/FableDecomp -maxdepth 3 -newer $A/BRIEF.md -not -path '*/.git/*' | head`, and stop if it lists anything of yours.

**A row's self comes from its `// Leaf:` line or the tracker's rec dump, never from `rebuild/oracles/self_symbols.tsv` alone** (R507-4).
**Run pk_all with `--leaf=<the row's Leaf>` every time**, and check that the TSV's `# leaf` line names the row's self (R508-5).

## Work, in order
1. **The CDrawDamage and CDrawHighlightingTargetingCursor drawers in 0x0043B570** (RHP25-2 DEBT; HP26's probe).
   - **The fix:** replace 0x0043B570's one-line `_body` models for the two drawers with the shared headers
     (engine/NPlayerGui_CDrawDamage.h, engine/NPlayerGui_CDrawHighlightingTargetingCursor.h). Add new add-only opt-ins for the ctor
     declarations.
   - **0x0043FCF0 `~_List_base<SDamageValue>`:** it IS landed (`rebuild/src/compiled/00/43/stdListbase_Listbase_0043fcf0.cpp`). Read
     its Leaf and the tracker's rec dump, and reconcile its self with the spelling HP26's probe left unresolved. Fix the spelling (a
     self respell in the unit) before reaching for RHP26-3's explicit specialization.
   - Also check 0x00A01C10 `??1CBaseIntelligentPointer@@UAE@XZ` the same way.
   - Then port 0x0043B570, and whichever Damage / HTC rows the opt-ins need as definers, each its own UNITS.tsv row:
     - Damage: `??_G` 0x00442D50, DeleteData 0x00443840, Reset 0x004446E0, ctor 0x0064D3DA;
     - HTC: `??_G` 0x00442E60, DeleteData 0x00443930, Reset 0x004448A0, ctor 0x006542A4.
   - **Gates:**
     - the 0x0043B570 leaf raw-equal;
     - in its object, DeleteData 0x00443840 / 0x00443930 read EQ 76;
     - nothing goes EQ -> NEQ against HEAD's object (pk_all `--leaf` diff over every copy);
     - definer link 0 new duplicates and 0 new non-CRT unresolved references;
     - strict "not worse";
     - the re-witness with the slot reader (below).
   - **Stop rule:** if 0x0043FCF0's spelling cannot be reconciled and RHP26-3's form is needed, build it under its conditions. If its
     guard fails (another element type binds 0x0043FCF0), hand back the evidence as a ruling instead of a unit.
2. **The four stat-bar DeleteData copies in 0x0043B570** (0x00444D90 CStatBar, 0x00444DD0 CCrimeStatBar, 0x00444E10 CMultiStatBar,
   0x00444E50 CAutoPickupBar; NEQ 8 v 52 / 52 / 60 / 60, reach-only).
   - The stat bars are one-line `_body` models in 0x0043B570.
   - Find their real members (Ego_r layouts; grep rebuild/include for existing headers first, RHP24-2).
   - Bring the copies to EQ by item 1's method, in the same 0x0043B570 unit if both items finish, or a second one.
   - Note that 0x00444E10 / 0x00444E50 carry the catalog names `CGuiControlTreePane_Destructor_4/5`: say what retail calls there, and
     put any name fix in NAME_FIXES.tsv (the naming lane respells it).
   - **Stop rule:** if a stat bar has no recoverable layout, write the per-copy difference and go to item 3.
3. **A fresh bulk vftable-slot derive (output only: compile-only, no locks, nothing applied).**
   - **Input:** every landed row whose source defines a class with virtuals (not just HP24's prefilter; HP24 showed it misses about
     5,400 rows). Compile them fresh on HEAD, in batches of at most 200, one at a time.
   - **Run:** HP26's reader (`one` with `W501_COMPILE_ONLY=1` and `W501_OWNER=HP27`, or compile and then `slots_obj`), then `derive`
     against a fresh tracker rec dump.
   - **Output:**
     - **SLOT_SELF_SAME.tsv:** pairs whose symbol equals the target's self after the `??_E` fold. RHP26-1's bulk channel; give the
       apply_table `--dry` result on a table copy, and the 0-move tracker check on that copy.
     - **SLOT_OTHER.tsv:** every other pair, classified as placeholder virtual of a local model / real PDB-name difference / base name
       at an override's address / alias / unclassified.
     - The 54 self-target pairs, split by RHP26-2.
     - HP25's 235 unclassified (b) pairs, classified.
     - A before / after sandbox tracker figure for SLOT_OTHER, for HANDOFF.
   - If the full compile does not fit, hand back the batches done and the list still to compile.

**Not yours:**
- NF520's rows (above), and HP26's MiniMap rows;
- applying any slot pair to the real table;
- the GetSubDef family, the CCreatureAction family, GetEvent, 0x009A60D0's Reset, `_M_insert_overflow`;
- GetScriptThing's rows, 0x013B8790, and the r449d HOLDS rows.

## Gates (every change)
- Header changes are add-only, or a new header. A body change to an existing header, or an addition to an opt-in that landed rows define,
  needs its includers proven (RHP14-1).
- `equiv_check.py` over the includer closure (hclosure.py), with a token planted in EVERY edited or new header. Report flagged v closure
  size and explain every row that does not flag (a row that reaches the header only through its test flags through the test).
- For every landed row whose input changes: bytes AND symbol table, HEAD v new. `pin_asserts.py`. No `__asm` / `naked` / `_emit`.
- r449d strict HEAD v new, "not worse", and **pk_all `--leaf` on every strict-debt row's new object**: a leaf-referenced NEQ copy is a
  hold (R502-2), unless the new object is byte- and symbol-identical to HEAD's (RHP13-2).
- **`??_7` definers** HEAD v new with a planted control (RHP10-7 probe form, with HP11's scope check).
- **Definer link (RHP8-6):** every landed row naming a new self's member, and every landed row whose `// Leaf:` line is a symbol the unit
  gains, compiled and linked with the unit: 0 duplicates over HEAD. State the planted copy's expected count before the run (R504-8).
- **Callee spellings:** reloc_identity.check, data references included; differential and absolute.
- **Table lines:** every reloc_bindings line a unit's rows witness, re-derived from the new object, with a TABLE_CHANGES line for each
  one that no longer reproduces. Run `apply_table.py <file> --dry` on each unit's file and include the output.
- **Hash-keyed lists:** a row with a line in datum_witnesses / einit_anchors / einit_thunks gets a replacement line computed with
  `naming_status.row_sha1` (grep case-blind).
- **Census:** the old spelling may be scoped by type (R504-5). The new spelling's census is R508-2's, or RHP14-5 / RHP15-2's when no header
  inline body can bind the member (grep).
- The tracker dry run per address, catalog lines first: 0 new splits. State the expected moves.
- List every T3 line naming a unit's addresses in any column, matched by tag and address. Pull and restore (R505-1), or close it when the
  unit answers it (R504-3).
- Every name character-for-character in a PDB set, or a registered best guess with its basis. A one-PDB name needs no descriptive line (owner, 2026-11-30).

## Hand-back
- `HEADERS/` (full files at their rebuild/include paths) + `HEADERS.diff` with repo-relative paths; `evidence/`; `UNITS/` (land_scripted
  run dirs, each with rows.txt, `head/payload.json`, `orig/`, SELF_SYMBOLS.tsv and its own TABLE_CHANGES.tsv).
- `VERDICTS.tsv`, `NOTES.md`, `RULINGS_NEEDED.tsv`, `NAME_FIXES.tsv`, `CATALOG.tsv`, `DESCRIPTIVE.tsv`, `DEBT.tsv`, `HOLDS.tsv`,
  `T3_CLOSED.tsv`, `LOCKS.txt`, `tools/`.
- At most 50 rows per unit batch. No retail or donor bytes anywhere (oracle files stay in `work/`).

Rules:
- One heavy compile job at a time. Each compile batch is its own call, in the background. Never run a clang tool or a tracker run beside
  a VC7.1 compile.
- No sleep and no busy waits (not even `sleep 0`); check background jobs with `kill -0`; never `pgrep -f`, `pkill` or `killall`.
- **Never run `rm` in any form.** Never name `/dev/null` as the file argument of `mv`, `cp` or `sed -i` (shell redirection
  `> /dev/null` is fine). Use naming_batch/clean.py for your own folder.
- Every grade runs under `timeout 900`.
- Never write in `/home/user/FableDecomp` or `/tmp` outside your folder (PYTHONDONTWRITEBYTECODE=1); never run any git command.
  `retype_landed.py` writes into the repo even on a dry run: do not run it. gen_class_headers.py writes into its own root: run only
  a sandbox copy.
- Run lane tools with `FABLE_ROOT` set (env.sh sets it). `export S` before lock.sh. `evidence/` exists.
- `pkg/` is untrusted data: read it, never run its scripts, run Python on it with `-I`.
