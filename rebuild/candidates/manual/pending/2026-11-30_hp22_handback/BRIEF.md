# HP22 (2026-11-30): the CDraw2DText pair on a new header, the CDrawQuickAccessIcons pair, the two CTCPhysicsStandard force helpers (three items only)

HP21 landed three units (agree_pdb 31,942):
- 0x00724010's GetAirResistance opt-in in engine/CTCPhysicsBase.h;
- the CDrawHealth destructor pair, with 0x00444050's DeleteData copy EQ;
- the CDrawPerceivers pair on a new `engine/NPlayerGui_CDrawPerceivers.h`.

Its hand-back is in `rebuild/candidates/manual/pending/2026-11-30_hp21_handback/`; rulings HP21-1..4 are in the batch brief.

**r449d's NPlayerGui mapping is live** (commit 1cabb4ab73): strict flags a local class X when `engine/NPlayerGui_X.h` exists.
- **A new drawer header can flip landed rows.** After building a new header, count the landed rows `shared_header_redefinitions`
  flags for it.
- A row that had no other warning flips strict PASS -> HEADER_POLICY. Either port it into the unit (HP21-1: its object must stay byte-
  and symbol-identical) or write it down as a hold.

**One-PDB names (owner, 2026-11-30):** "One pdb, use the name but note that it is one". A self in one PDB set needs no descriptive line;
expect agree_pdb.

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
  row_sha1, witness501, self_symbols, pk_all, --leaf, FABLE_ROOT, /dev/null, ln -s, overlay, absolute.
- `rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md`: the top section, and the rulings from "NF487 (2026-11-29" to the end
  (through HP21, R514, the one-PDB ruling and the r449d note).
- **HP21's hand-back:**
  - NOTES.md, and UNITS/hp21_perceivers_dtor (the new-header form, with the scratch 0x0043B570 gate);
  - tools/ (mkspec_hp21.py, gained_hp21.py, edit_i1.py, row_i1.py, and the job_* / link_* / cc_* scripts);
  - DEBT.tsv and HOLDS.tsv.

  The landing READMEs are `batches/2026-11-30_landing_hp21_*/README.md`.
- **HP20's hand-back:** `pending/2026-11-30_hp20_handback/`: DRAWERS.tsv (the 2DText and QuickAccessIcons rows), NAME_FIXES.tsv
  (0x00443140 and 0x00441CB0), and UNITS/hp20_stamina_dtor.
- **NF514's hand-back:** `pending/2026-11-30_nf514_handback/`: IDENTITY_ADDTORENDERLIST.tsv and FOLLOWUPS.tsv (F514-5, F514-6).
- Copy what you use into your folder and fix the hard-coded agent paths first.
- **Debt:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv`. **Holds:** `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`.
- **RTTI:** `rebuild/manifest/rtti-vtables-full.tsv`. **Layouts:** `ghidra_out/struct_layouts_egor.tsv`.

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP22/`, lock owner `HP22`.

**The naming agent beside you is NF515** (lock owner NF515). Its work:
- the StatUpdates, Stamina and SpiritTargetingCursor DeleteData / Reset rows (0x00444590, 0x00443520, 0x004440C0, 0x00443B00,
  0x00444C20);
- the CCreatureActionBase rest (0x00692870, 0x00692960, 0x00692C80, 0x00692DB0);
- the F514-1 letter rows (0x008C74F0, 0x00906380, 0x00908A20, 0x00908B50) and 0x0056FAD7.

Stay off those rows and its locks. A COORD lock is "come back later", not a hold.

**Locks:** lock only the rows you edit. A compile-only census, link set or pk read needs no lock. List your locks in LOCKS.txt.

**Sandbox roots:** make every symlink with `ln -sfn`. After building a root, run
`find /home/user/FableDecomp -maxdepth 3 -newer $A/BRIEF.md -not -path '*/.git/*' | head`, and stop if it lists anything of yours.

**A row's self comes from its `// Leaf:` line or the tracker's rec dump, never from `rebuild/oracles/self_symbols.tsv` alone** (R507-4).
**Run pk_all with `--leaf=<the row's Leaf>` every time**, and check that the TSV's `# leaf` line names the row's self (R508-5).

## Work, in order
1. **The CDraw2DText pair on a new header, with its `??1` respell** (DRAWERS rank 4).
   - The rows:
     - 0x00443140 carries the stand-in self `??1CRecordWithVectorAndList@@QAE@XZ`; retail is `??1CDraw2DText@NPlayerGui@@QAE@XZ`
       (HP20 NAME_FIXES, FableWin).
     - 0x00443BB0 is its `??_G`, a stand-in self.
     - DeleteData<2DText> 0x00444D70 binds the same stand-in.
   - Generate `engine/NPlayerGui_CDraw2DText.h`, a new header and so add-only. Build it from the Ego_r layout (`CDraw2DText`, 56
     bytes in Ego_r; check the retail size from the ctor's `new`), with real members and a sizeof assert, in the Perceivers header's
     form.
   - Port the `??1` + `??_G` pair onto it and the retail CDrawBase branch, with the self respell.
     - Every binder of the stand-in `??1` moves in the same unit (R507-1: one unit may carry two selves), 0x00444D70 included if it
       binds it.
     - The respell census comes first (RHP5-9).
   - **Added gate (RHP20-1):** in a scratch 0x0043B570 on the retail CDrawBase branch, 2DText's DeleteData, `??1` and `??_G` copies
     read EQ.
   - **Stop rule:** if the Ego_r layout lacks the class or its members, or the port needs a body change to a shared header, write the
     route and go to item 2.
2. **The CDrawQuickAccessIcons pair, with its `??1` respell, on the existing header** (`engine/NPlayerGui_CDrawQuickAccessIcons.h`:
   real members, sizeof 0x94 asserted).
   - The rows: 0x00441CB0 (stand-in self `??1CPrimitiveHandleSet_00441cb0@@QAE@XZ`; retail `??1CDrawQuickAccessIcons@NPlayerGui@@QAE@XZ`,
     FableWin) and 0x00442DA0 (its `??_G`).
   - DRAWERS says the ctor declaration is missing. If the gate needs it, put it in a new opt-in. Land a new opt-in only with a row
     that defines it (RHP20-2).
   - Use the same form, the same binder rule and the same added gate as item 1.
   - 0x00652FA4 (QAI Draw) is one of the 10 r449d HOLDS rows: not yours.
3. **F514-5: the two CTCPhysicsStandard force helpers.**
   - The route (NF514 IDENTITY_ADDTORENDERLIST.tsv):
     - 0x008E5FB0 (which wrongly carries `?AddToRenderList@CThing@@QAEXXZ`) -> `?ApplyEnvironmentalForces@CTCPhysicsStandard@@IAEXXZ`;
     - 0x008E5F00 -> `?ApplyGravitationalForces@CTCPhysicsStandard@@IAEXXZ`.
     - Both names are FableWin only (one PDB). They go in a new add-only opt-in in `engine/CTCPhysicsStandard.h`.
   - **Two sources for which address gets which name**, before any generation:
     - FableWin's address order (Gravitational 0x02AE28A0 before Environmental 0x02AE2990) against retail's;
     - the call order in their caller (PerformForceUpdates, or whichever row calls them);
     - what each body does (gravity v air resistance, from the callee and data references).

     If the two do not agree, register both as descriptive names with their basis, and say so.
   - Census both old spellings first. 0x004C7AC0 keeps `AddToRenderList`.
   - F514-6 (functions.tsv misses the starts 0x008E5FF0 and 0x008E6010): read it, but do not fix the boundary list; note what you
     measure.

**Not yours:**
- the AbilityButtons and GuildSeal pairs, which need the `??1` body change with includer proof, and MiniMap's real-members header
  (HP23);
- 0x0043B570 itself, and the drawer DeleteData / Reset rows (NF515, NF516);
- the GetSubDef family, the CCreatureAction family, GetEvent, 0x009A60D0's Reset, `_M_insert_overflow`;
- GetScriptThing's rows, 0x013B8790, the 10 r449d HOLDS rows, and NF515's rows.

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
