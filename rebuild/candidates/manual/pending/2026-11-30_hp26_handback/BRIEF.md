# HP26 (2026-11-30): a vftable-slot reader for witness501, the MiniMap typed-class overrides and ctor 0x0064E83F, the Damage / HTC drawers (three items only)

HP25 landed (agree_pdb 31,982):
- the 0x0043B570 unit, with all twelve drawers on their headers, VSLOTS, and COUNTREF dropped (every drawer `??1` copy EQ);
- the CDrawQuestInfo pair;
- three waiting opt-ins.

Its slot-derive pilot found 4,135 candidate (symbol, target) vftable-slot pairs over 1,400 objects. The table never recorded vftable
slots as a class, and witness501's control reads leaf pairs only, so it cannot reproduce a slot line. RHP25-5: nothing from the pilot is
applied until the witness tool reads slots. HP25's hand-back is in `rebuild/candidates/manual/pending/2026-11-30_hp25_handback/`, and
rulings RHP25-1..5 are in the batch brief.

**RHP24-2:** before building any header, grep rebuild/include for every header and opt-in that already defines the class. Land on an
existing definition; never add a parallel one.

**r449d's NPlayerGui mapping is live:** after building or changing a drawer header, count the landed rows `shared_header_redefinitions`
flags for it, and port any that flip (HP21-1 / RHP22-2) or write them down as holds.

**One-PDB names (owner, 2026-11-30):** "One pdb, use the name but note that it is one". A self in one PDB set needs no descriptive line;
expect agree_pdb.

**UNITS.tsv** is `address / unit / kind`, with the row's own address as its unit (RHP22-1). **RESULTS.tsv:** a row whose self does not
change puts it in both the old and new columns.

**A body change to an existing header** needs every includer recompiled HEAD v new: equal grades and objeq equal (RHP14-1, HP23).
`FABLE_STATIC_ASSERT_AT(<HEAD line>)` pins keep asserts stable when you insert lines above them (HP23, HP25).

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
  row_sha1, witness501, self_symbols, pk_all, --leaf, FABLE_ROOT, /dev/null, ln -s, overlay, absolute, vftable, RESULTS, claim.
- `rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md`: the top section, and the rulings from "NF487 (2026-11-29" to the end
  (through RHP25, R518, the one-PDB ruling and the r449d note).
- **witness501:** `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/r28/nf501/rv/tools/witness501.py` (the
  coordinator's copy, read only) and how the coordinator drives it:
  `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/r29/nf509rw.sh` (lock / pre / one / release /
  derive / control).
- **HP25's hand-back:**
  - NOTES.md item 3;
  - tools/slot_derive.py and tools/slot_attrib.py;
  - evidence/i3 (SLOT_CANDIDATES.tsv, SLOT_NAME_FIXES.tsv, attribution.txt, derive_counts.txt);
  - UNITS/hp25_cplayergui_ctor (the drawer-include form).
- **HP24's hand-back:** `pending/2026-11-30_hp24_handback/`: UNITS/hp24_minimap_dtor/alt_typed (the MiniMap typed form), NOTES.md.
- **NF517's hand-back:** `pending/2026-11-30_nf517_handback/`: batches/K1 (the ctor-on-header form with both vftable slots).
- The landing READMEs are `batches/2026-11-30_landing_hp2{4,5}_*/README.md` and `batches/2026-11-30_landing_nf517_k1/README.md`.
- Copy what you use into your folder and fix the hard-coded agent paths first.
- **Debt:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv` (the RHP25-2 Damage / HTC and stat-bar lines). **Holds:**
  `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv` (the HP25-landing line for 0x0064E83F).
- **RTTI:** `rebuild/manifest/rtti-vtables-full.tsv`. **Layouts:** `ghidra_out/struct_layouts_egor.tsv`.

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP26/`, lock owner `HP26`.

**The naming agent beside you is NF519** (lock owner NF519). Its rows:
- the Melee / MiniMap DeleteData and Reset rows 0x00443AA0, 0x00444B40, 0x00445350 and 0x00445400;
- then 0x006541D1 (CDraw2DText::Draw).

Stay off those rows and its locks. A COORD lock is "come back later", not a hold.

**Locks:** lock only the rows you edit. A compile-only census, link set or pk read needs no lock. List your locks in LOCKS.txt.

**Sandbox roots:** make every symlink with `ln -sfn`. After building a root, run
`find /home/user/FableDecomp -maxdepth 3 -newer $A/BRIEF.md -not -path '*/.git/*' | head`, and stop if it lists anything of yours.

**A row's self comes from its `// Leaf:` line or the tracker's rec dump, never from `rebuild/oracles/self_symbols.tsv` alone** (R507-4).
**Run pk_all with `--leaf=<the row's Leaf>` every time**, and check that the TSV's `# leaf` line names the row's self (R508-5).

## Work, in order
1. **A vftable-slot reader for witness501 (a patch to your copy; nothing lands from this item but the tool).**
   - Extend the `one` / `derive` / `control` steps so that, for every `??_7` a row's object defines, they read the `.rdata` DIR32 slot
     symbols (llvm-objdump -r).
     - Resolve the vftable to its retail address through its reloc_bindings `??_7` line.
     - Take each slot's retail target from rtti-vtables-full.tsv.
     - Treat (slot symbol, target) as a pair, exactly as the leaf pairs are treated: derive emits missing pairs, and control reproduces
       slot lines.
     - Fold `??_E` / `??_G` aliases the way `normsym` already does.
   - **Controls (each must come out right):**
     - the known R495-2 slot lines must now REPRODUCE in `control`:
       - 0x0064DA8A `?ClearPrimitivesIfNecessary@CDraw2DText@NPlayerGui@@UAEXXZ` -> 0x00646567;
       - 0x008C74F0 `?GetActionStartRunningTimeSeconds@CCreatureActionBase@@MBEMXZ` -> 0x006923A0;
       - 0x004439C0 `??_ECEnginePrimitiveHandle@@UAEPAXI@Z` -> 0x0041C500;
       - 0x0064E83F `?v00@CDrawMiniMap@NPlayerGui@@UAEXXZ` -> 0x00643DE5;
     - a planted wrong slot line must come out NOT_REPRODUCED;
     - for HP25's 1,400-object range, `derive`'s new slot pairs must reconcile with HP25's SLOT_CANDIDATES.tsv counts (explain any
       difference).
   - Deliver the patched tool as `tools/witness501.py` plus a short diff summary in NOTES.md, and the control results in
     `evidence/i1/`. Run it only on rows from a list in your folder.
2. **The MiniMap typed-class overrides, then the ctor 0x0064E83F** (HOLDS line for 0x0064E83F; NF519's former item 2).
   - Today engine/CDrawMiniMap.h's `_TYPED_PASS26` class declares neither virtual override. Add an add-only new opt-in declaring both:
     - `?ClearPrimitivesIfNecessary@CDrawMiniMap@NPlayerGui@@UAEXXZ` (retail slot 0, 0x00643DE5);
     - `?ClearPrimitives@CDrawMiniMap@NPlayerGui@@UAEXXZ` (slot 1, 0x00644660).

     Mind CDrawBase's slot order: `..._VSLOTS` gives retail's.
   - Then port the ctor 0x0064E83F in NF517 K1's form:
     - its self becomes the PDB `??0CDrawMiniMap@NPlayerGui@@...` (HP25_DECLS declares it; check the spelling in both PDB sets);
     - its object emits `??_7CDrawMiniMap@NPlayerGui@@6B@` with both retail slots;
     - delete the R495-2 hand line `?v00@CDrawMiniMap@NPlayerGui@@UAEXXZ 00643de5 0064e83f` (re-derived GONE), and record a slot-1 line
       if the table lacks it.
   - The new opt-in lands with its first definer (this ctor, or the 0x00643DE5 / 0x00644660 rows if they need it; say which).
   - **Gates:** `??_7` definers with a planted control, the slots read against rtti-vtables-full.tsv, pk_all `--leaf`, a definer link,
     and the tracker (expected: 0x00643DE5 split_unknown -> agree_pdb, 0x0064E83F -> agree_pdb).
   - **Stop rule:** after two spellings that do not reproduce raw-equal, write the difference and go to item 3.
3. **The CDrawDamage and CDrawHighlightingTargetingCursor drawers** (RHP25-2 DEBT lines).
   - The rows:
     - Damage: `??_G` 0x00442D50, DeleteData 0x00443840, Reset 0x004446E0, ctor 0x0064D3DA;
     - HTC: `??_G` 0x00442E60, DeleteData 0x00443930, Reset 0x004448A0, ctor 0x006542A4.
   - Retail's DeleteData is 76 B. 0x0043B570's copies read NEQ 63 v 76 on today's headers (engine/NPlayerGui_CDrawDamage.h,
     engine/NPlayerGui_CDrawHighlightingTargetingCursor.h).
   - Find why: the member set, an inline destructor, or a missing base member. Fix it with an add-only opt-in, or a proven body change
     (RHP14-1), until a scratch 0x0043B570's Damage / HTC DeleteData copies read EQ 76.
   - Then port whichever of the rows above are needed to land the opt-in with a definer (the pair form), each its own UNITS.tsv row.
     The DeleteData / Reset respells stay with the naming lane unless the port needs them.
   - **Stop rule:** if no header form reproduces 76 B, hand back the per-copy difference table instead of a unit.

**Not yours:**
- NF519's rows (above);
- QuestInfo's DeleteData / Reset 0x00445370 / 0x00445470 and ctor 0x0064F659 (NF520);
- the four stat-bar DeleteData copies (after item 3);
- applying any slot-derive pairs to the table (RHP25-5);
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
