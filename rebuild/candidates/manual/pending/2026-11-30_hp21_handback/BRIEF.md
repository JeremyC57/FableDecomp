# HP21 (2026-11-30): 0x00724010's GetAirResistance opt-in, the CDrawHealth pair with 0x00444050, the CDrawPerceivers pair (three items only)

HP20 landed the CDrawStamina and CDrawSpiritTargetingCursor destructor pairs and 0x0056FAD7's LowerBound copy (commit 0a77a1ea07,
agree_pdb 31,934). Its hand-back, with the 11-drawer table DRAWERS.tsv, is in `rebuild/candidates/manual/pending/2026-11-30_hp20_handback/`.
Rulings RHP20-1..3 are in the batch brief.

**r449d's NPlayerGui mapping is live** (commit 1cabb4ab73): strict now flags a local class X when `engine/NPlayerGui_X.h` exists.
- 68 landed rows flipped strict PASS -> HEADER_POLICY (list: `pending/2026-11-29_research/R449D_LIVE.tsv`).
- Compute every strict HEAD side fresh, after that commit.
- A drawer row you port off its local model is exactly what clears these lines.

**One-PDB names (owner, 2026-11-30):** "One pdb, use the name but note that it is one". A self in one PDB set needs no descriptive
line; expect agree_pdb.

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
  (through RHP20, R513, the one-PDB ruling and the r449d note).
- **HP20's hand-back:**
  - NOTES.md and DRAWERS.tsv (the rank column; `# ` comment lines explain each column);
  - UNITS/: the run-dir form for items 2 and 3;
  - HOLDS.tsv, DEBT.tsv, NAME_FIXES.tsv, HEADERS/ (the STC ctor opt-in that waits; do not land it), evidence/ and tools/.

  The landing READMEs are `batches/2026-11-30_landing_hp20_*/README.md`. Copy what you use into your folder and fix the hard-coded
  agent paths first.
- **NF513's hand-back:** `pending/2026-11-30_nf513_handback/`: NOTES.md item 3, FOLLOWUPS.tsv F513-1, and batches/G1 (the respell
  and its census). CENSUS_CCA.tsv is the CCreatureAction family census; it is NF514's, so read it for context only.
- **Debt:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv`. **Holds:** `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`.
- **RTTI:** `rebuild/manifest/rtti-vtables-full.tsv`. **Layouts:** `ghidra_out/struct_layouts_egor.tsv`.

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP21/`, lock owner `HP21`.

**The naming agent beside you is NF514** (lock owner NF514). Its work:
- the seven CCreatureActionBase stand-in slot selves;
- 0x004437C0's DeleteData self;
- the AddToRenderList identity table.

Stay off its locks. A COORD lock is "come back later", not a hold.

**Locks:** lock only the rows you edit. A compile-only census, link set or pk read needs no lock. List your locks in LOCKS.txt.

**Sandbox roots:** make every symlink with `ln -sfn`. After building a root, run
`find /home/user/FableDecomp -maxdepth 3 -newer $A/BRIEF.md -not -path '*/.git/*' | head`, and stop if it lists anything of yours.

**A row's self comes from its `// Leaf:` line or the tracker's rec dump, never from `rebuild/oracles/self_symbols.tsv` alone** (R507-4).
**Run pk_all with `--leaf=<the row's Leaf>` every time**, and check that the TSV's `# leaf` line names the row's self (R508-5).

## Work, in order
1. **0x00724010's GetAirResistance (F513-1, R513-2).**
   - 0x00724010 binds `?GetAirResistance@CTCPhysicsStandard@@QAEMXZ` through the `float GetAirResistance();` in its local
     `struct CTCPhysicsStandard : public CTCPhysicsBase`. The PDB spelling is `?GetAirResistance@CTCPhysicsBase@@QBEMXZ`, which
     0x006AFDE0 now defines (NF513 G1).
   - Route: add a new add-only opt-in `FABLE_RETAIL_CTCPHYSICSBASE_GETAIRRESISTANCE` to engine/CTCPhysicsBase.h, in the GETMASS
     opt-in's form on both branches, declaring `float GetAirResistance() const;` in CTCPhysicsBase.
   - 0x00724010 defines it beside its existing opt-ins (above the first include, RHP14-4), drops the local declaration and calls the
     member, so its UND becomes the PDB spelling.
   - One unit, with the reloc_bindings line re-derived (TABLE_CHANGES). Expected: the research HOLDS line for 0x006AFDE0 (R513-2) closes, and
     0x006AFDE0 goes T1 -> agree_pdb if no other binder remains (state it).
2. **The CDrawHealth pair, with 0x00444050's copy** (DRAWERS rank 3; research HOLDS / DEBT lines for 0x00444050).
   - Port 0x00441800 (`??1CDrawHealth`) and 0x00442960 (its `??_G`, self stand-in) onto engine/NPlayerGui_CDrawHealth.h (opt-in
     FABLE_RETAIL_NPLAYERGUI_CDRAWHEALTH_PASS28) and the retail CDrawBase branch, in hp20_stamina_dtor's form.
   - Give 0x00444050 (Reset<CDrawHealth>) CDrawHealth complete, so its leaf-referenced DeleteData<CDrawHealth> copy (8 v 23 at
     0x00443500) reads EQ (pk_all `--leaf`).
   - DRAWERS says the ctor declaration is missing. If the gate needs it, put it in a new opt-in.
   - **Added gate (RHP20-1):** in a scratch 0x0043B570 on the retail CDrawBase branch, Health's DeleteData, `??1` and `??_G` copies read EQ.
   - **Stop rule:** if the port needs a body change to a shared header, write the route and go to item 3.
3. **The CDrawPerceivers pair** (rank 5: 0x00441C20 `??1`, agree_pdb; 0x00442D30, its `??_G`, self stand-in).
   - Rank 4 (2DText) is skipped: its `??1` self is a stand-in that NF515 respells (HP20 NAME_FIXES), and GuildSeal (rank 6) needs a
     body change.
   - Perceivers has no header. Generate `engine/NPlayerGui_CDrawPerceivers.h`, a new header and so add-only, from the Ego_r layout,
     with real members and a sizeof assert in the CDrawStamina header's form.
   - Then port the pair, with the same added gate as item 2.
   - **Stop rule:** if the Ego_r layout lacks the class or its members, write what is missing and stop.

**Not yours:**
- 0x0043B570 itself, which lands after the drawers;
- the 2DText, QuickAccessIcons, AbilityButtons and MiniMap `??1` respells and 0x00443B00's binding (NF515);
- the GetSubDef family, the CCreatureAction family (NF514), GetEvent, 0x009A60D0's Reset, `_M_insert_overflow`;
- GetScriptThing's rows, 0x013B8790, the 10 r449d HOLDS rows, and NF514's rows.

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
