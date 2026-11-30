# HP23 (2026-11-30): the CTCPhysicsStandard force helpers (F514-5), the CDrawAbilityButtons pair, the CDrawGuildSeal pair (three items only)

HP22 landed two units (agree_pdb 31,958):
- the CDraw2DText pair on a new `engine/NPlayerGui_CDraw2DText.h`, with its DeleteData and ClearPrimitivesIfNecessary rows;
- the CDrawQuickAccessIcons pair.

It proved F514-5's name mapping from three sources but generated nothing for it. Its hand-back is in
`rebuild/candidates/manual/pending/2026-11-30_hp22_handback/`; rulings RHP22-1..4 are in the batch brief.

**r449d's NPlayerGui mapping is live:** after building or changing a drawer header, count the landed rows `shared_header_redefinitions`
flags for it. A row with no other warning flips. Port it into the unit (HP21-1 identical object, or RHP22-2 self respell) or write it
down as a hold.

**One-PDB names (owner, 2026-11-30):** "One pdb, use the name but note that it is one". A self in one PDB set needs no descriptive line;
expect agree_pdb.

**UNITS.tsv:** the `unit` column is each row's own address (or, for a binder, its owner row's address), never the run name (RHP22-1).
**RESULTS.tsv:** a row whose self does not change puts that self in both the old and new columns, never `-`.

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
  row_sha1, witness501, self_symbols, pk_all, --leaf, FABLE_ROOT, /dev/null, ln -s, overlay, absolute, vftable, RESULTS.
- `rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md`: the top section, and the rulings from "NF487 (2026-11-29" to the end
  (through RHP22, R515, the one-PDB ruling and the r449d note).
- **HP22's hand-back:**
  - NOTES.md (item 3's route) and evidence/i3/IDENTITY.tsv (the three-source mapping);
  - UNITS/hp22_qai_dtor (the drawer pair form);
  - tools/, DEBT.tsv, HOLDS.tsv and NAME_FIXES.tsv.

  The landing READMEs are `batches/2026-11-30_landing_hp22_*/README.md`.
- **HP20's hand-back:** `pending/2026-11-30_hp20_handback/`: DRAWERS.tsv (the AbilityButtons and GuildSeal rows) and NAME_FIXES.tsv.
- **HP21's:** `pending/2026-11-30_hp21_handback/`: UNITS/hp21_health_dtor, and equiv_check and includer-proof usage in its NOTES
  item 1.
- Copy what you use into your folder and fix the hard-coded agent paths first.
- **Debt:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv`. **Holds:** `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`.
- **RTTI:** `rebuild/manifest/rtti-vtables-full.tsv`. **Layouts:** `ghidra_out/struct_layouts_egor.tsv`.

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP23/`, lock owner `HP23`.

**The naming agent beside you is NF516** (lock owner NF516). Its rows:
- 0x00443500, 0x00443820 and 0x00444670 (the Health / Perceivers DeleteData and Reset rows);
- 0x008C74F0 / 0x008C7D30;
- 0x00647AB4 / 0x00644644 (ClearEffects);
- 0x00856240.

Stay off those rows and its locks. A COORD lock is "come back later", not a hold.

**Locks:** lock only the rows you edit. A compile-only census, link set or pk read needs no lock. List your locks in LOCKS.txt.

**Sandbox roots:** make every symlink with `ln -sfn`. After building a root, run
`find /home/user/FableDecomp -maxdepth 3 -newer $A/BRIEF.md -not -path '*/.git/*' | head`, and stop if it lists anything of yours.

**A row's self comes from its `// Leaf:` line or the tracker's rec dump, never from `rebuild/oracles/self_symbols.tsv` alone** (R507-4).
**Run pk_all with `--leaf=<the row's Leaf>` every time**, and check that the TSV's `# leaf` line names the row's self (R508-5).

## Work, in order
1. **F514-5: the two CTCPhysicsStandard force helpers.** HP22 proved the mapping from three sources (research HOLDS line):
   - 0x008E5F00 -> `?ApplyGravitationalForces@CTCPhysicsStandard@@IAEXXZ`;
   - 0x008E5FB0 (which wrongly carries `?AddToRenderList@CThing@@QAEXXZ`) -> `?ApplyEnvironmentalForces@CTCPhysicsStandard@@IAEXXZ`.
   - Both are FableWin-only names, used as proven one-PDB names.
   - Add a new add-only opt-in in `engine/CTCPhysicsStandard.h` declaring both protected members, then port both rows.
   - Census both old spellings first. 0x004C7AC0 keeps `AddToRenderList`, and 0x008E5F00's current self
     `?PerformForceUpdates@CTCPhysicsStandard@@QAEXXZ` may belong to another address: find out which, and say so.
   - Run equiv_check over the header's includer closure.
2. **The CDrawAbilityButtons pair** (DRAWERS: 0x00441EE0 `??1`, stand-in self `??1CPrimitiveHandleSet_00441ee0@@QAE@XZ`, retail
   `??1CDrawAbilityButtons@NPlayerGui@@QAE@XZ`, FableWin; 0x00442F00 its `??_G`, a stand-in self).
   - The header (`engine/NPlayerGui_CDrawAbilityButtons.h`, opt-in FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONS_PASS23) declares a
     user `~CDrawAbilityButtons();`, but retail 0x00441EE0 stores no vptr, so the destructor is implicit.
   - Route: a new opt-in that drops the user declaration (e.g. `#ifndef ..._IMPLICIT_DTOR` around it). That is a body change to an
     existing header, so **prove its includers** (RHP14-1): equiv_check over the closure, with every includer that does not define the
     new macro byte- and symbol-identical to HEAD.
   - Then port the pair in hp22_qai_dtor's form. Every binder of the stand-in `??1` moves in the unit, each its own row in UNITS.tsv.
   - **Added gate (RHP20-1):** in a scratch 0x0043B570, AbilityButtons' DeleteData, `??1` and `??_G` copies read EQ.
   - **Stop rule:** if the includer proof fails, write the route and the failing includers, and skip item 3.
3. **The CDrawGuildSeal pair** by item 2's route (0x00444ED0 `??1`, agree_pdb; 0x00445390 its `??_G`, a stand-in self; header
   `engine/NPlayerGui_CDrawGuildSeal.h`, opt-in FABLE_RETAIL_NPLAYERGUI_CDRAWGUILDSEAL_PASS23, with a user-declared destructor that
   retail implies). Use the same gates.

**Not yours:**
- MiniMap's real-members header, and the MeleeActionButtonEffects and QuestInfo drawers;
- 0x0043B570 itself, and the drawer DeleteData / Reset rows (naming lane);
- 0x0064DA8A (the CDraw2DText ctor: naming lane after you);
- the GetSubDef family, the CCreatureAction family, GetEvent, 0x009A60D0's Reset, `_M_insert_overflow`;
- GetScriptThing's rows, 0x013B8790, the 10 r449d HOLDS rows, and NF516's rows.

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
