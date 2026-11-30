# HP24 (2026-11-30): the CDrawMeleeActionButtonEffects pair, a real-members MiniMap header with its pair, the `??_7` slot census (three items only)

HP23 landed three units (agree_pdb 31,964):
- the CTCPhysicsStandard force helpers;
- the CDrawAbilityButtons and CDrawGuildSeal pairs on `#ifndef ..._IMPLICIT_DTOR` header edits, with their includers proven.

The coordinator's re-witness found two DeleteData rows binding the drawer `??1` through local stand-ins the table never recorded
(R495-2), so 0x00441EE0 and 0x00444ED0 show split until the naming lane lands those rows. HP23's hand-back is in
`rebuild/candidates/manual/pending/2026-11-30_hp23_handback/`; rulings RHP23-1 / RHP23-2 are in the batch brief.

**r449d's NPlayerGui mapping is live:** after building or changing a drawer header, count the landed rows `shared_header_redefinitions`
flags for it, and port any that flip (HP21-1 / RHP22-2) or write them down as holds.
- The mapping applies only when no `engine/<Class>.h` exists. `engine/CDrawMiniMap.h` (generated, flat) exists today, so item 2's new
  header changes nothing in strict until that is settled.

**One-PDB names (owner, 2026-11-30):** "One pdb, use the name but note that it is one". A self in one PDB set needs no descriptive line;
expect agree_pdb.

**UNITS.tsv** is `address / unit / kind`, with the row's own address as its unit (RHP22-1). **RESULTS.tsv:** a row whose self does not
change puts it in both the old and new columns.

**A body change to an existing header** needs every includer recompiled HEAD v new: equal grades and objeq equal (RHP14-1, HP23).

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
  (through RHP23, R516, the one-PDB ruling and the r449d note).
- **HP23's hand-back:** NOTES.md, UNITS/hp23_ab_dtor (the drawer pair form), tools/, and evidence/ (the includer proof).
- **HP22's:** `pending/2026-11-30_hp22_handback/`: UNITS/hp22_2dtext_dtor (the new-header form).
- **HP20's:** `pending/2026-11-30_hp20_handback/`: DRAWERS.tsv (the MeleeActionButtonEffects and MiniMap rows) and NAME_FIXES.tsv.
- The landing READMEs are `batches/2026-11-30_landing_hp2{2,3}_*/README.md`.
- Copy what you use into your folder and fix the hard-coded agent paths first.
- **Debt:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv`. **Holds:** `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`.
- **RTTI:** `rebuild/manifest/rtti-vtables-full.tsv`. **Layouts:** `ghidra_out/struct_layouts_egor.tsv`.

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP24/`, lock owner `HP24`.

**The naming agent beside you is NF517** (lock owner NF517). Its rows:
- 0x008C74F0 / 0x008C7D30 and the GetTrollBattle copy at 0x008C78F0;
- the CDraw2DText ctor 0x0064DA8A;
- 0x00445120, 0x00443890 and 0x00444750.

Stay off those rows and its locks. A COORD lock is "come back later", not a hold.

**Locks:** lock only the rows you edit. A compile-only census, link set or pk read needs no lock. List your locks in LOCKS.txt.

**Sandbox roots:** make every symlink with `ln -sfn`. After building a root, run
`find /home/user/FableDecomp -maxdepth 3 -newer $A/BRIEF.md -not -path '*/.git/*' | head`, and stop if it lists anything of yours.

**A row's self comes from its `// Leaf:` line or the tracker's rec dump, never from `rebuild/oracles/self_symbols.tsv` alone** (R507-4).
**Run pk_all with `--leaf=<the row's Leaf>` every time**, and check that the TSV's `# leaf` line names the row's self (R508-5).

## Work, in order
1. **The CDrawMeleeActionButtonEffects pair** (0x004420D0 `??1`, agree_pdb; 0x00443010 its `??_G`, agree_descriptive today).
   - The header `engine/NPlayerGui_CDrawMeleeActionButtonEffects.h` is only partial: PMeleeAbilityDef exists only under
     FABLE_RETAIL_DEF_CLASS_BASE, and there is no size assert.
   - Put the size assert (Ego_r: 80 bytes; check the retail size from the `new` in 0x0043B570) and any ctor declaration in a **new**
     opt-in.
   - Port the pair in hp23_ab_dtor's form. If the `??_G` self lands a PDB name, its descriptive_names line goes (DESCRIPTIVE.tsv).
   - **Added gate (RHP20-1):** in a scratch 0x0043B570, Melee's DeleteData, `??1` and `??_G` copies read EQ.
2. **A real-members MiniMap header, and the MiniMap pair.**
   - The rows: 0x00443CF0 has the made-up self `?ClearPrimitiveHandles@@YIXPAVCMiniMapDisplay@@@Z`; retail is
     `??1CDrawMiniMap@NPlayerGui@@QAE@XZ` (FableWin, HP20 NAME_FIXES). 0x00444E90 is its `??_G`, a stand-in self.
   - Today's `engine/CDrawMiniMap.h` is generated, flat, global-namespace, opaque pads, with no CDrawBase base.
   - Build a new add-only `engine/NPlayerGui_CDrawMiniMap.h` from the Ego_r layout (`CDrawMiniMap`, 388 bytes, 22 fields): real
     members on CDrawBase, and a sizeof assert from the retail `new`.
   - Then port the pair, with its `??1` respell. Every binder of the made-up self moves in the unit, each its own UNITS.tsv row.
   - State which landed rows include the flat `engine/CDrawMiniMap.h`, and what retiring it would take. Do not retire it.
   - **Stop rule:** if the Ego_r members do not reproduce the landed `~CDrawMiniMap` 0x00443CF0 raw-equal, write the difference and
     go to item 3.
3. **The `??_7` slot census (count only; no generation, no locks).** Two R495-2 repairs came from vftable slots that the table never
   recorded (0x008C74F0, 0x0064DA8A). For every landed row whose object defines a `??_7`:
   - read each slot's DIR32 symbol (llvm-objdump .rdata relocations);
   - match the vftable to retail's (rtti-vtables-full.tsv: class, slot -> address);
   - count the slots whose symbol has no reloc_bindings line at that address, and those bound to a different address.

   Write VT_CENSUS.tsv (row, vftable, slot, symbol, retail address, table status) and a summary by status. Use HEAD objects; compile
   in batches of at most 200, one at a time.

**Not yours:**
- QuestInfo and 0x0043B570;
- the drawer DeleteData / Reset rows (the naming lane: 0x004439C0, 0x00444980, 0x004454E0, 0x00445520, 0x00445350, 0x00445400, ...);
- 0x00440770, the GetSubDef family, the CCreatureAction family, GetEvent, 0x009A60D0's Reset, `_M_insert_overflow`;
- GetScriptThing's rows, 0x013B8790, the 10 r449d HOLDS rows, and NF517's rows.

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
