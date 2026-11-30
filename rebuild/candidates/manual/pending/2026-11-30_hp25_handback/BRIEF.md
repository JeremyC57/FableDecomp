# HP25 (2026-11-30): the CDrawQuestInfo pair, the 0x0043B570 unit (RHP19-3), a `??_7` slot-derive pilot (count only) (three items only)

HP24 landed 4 rows (agree_pdb 31,976):
- the CDrawMeleeActionButtonEffects pair, on a new add-only opt-in `FABLE_RETAIL_NPLAYERGUI_CDRAWMELEEACTIONBUTTONEFFECTS_HP24`;
- the CDrawMiniMap pair, on engine/CDrawMiniMap.h's existing `_TYPED_PASS26` class. HP24's briefed new header was a parallel
  definition of the same class, so it did not land (RHP24-2).

Its hand-back is in `rebuild/candidates/manual/pending/2026-11-30_hp24_handback/`, and rulings RHP24-1 / RHP24-2 are in the batch brief.

**RHP24-2:** before building any header, grep rebuild/include for every header and opt-in that already defines the class. Land on an
existing definition; never add a parallel one.

**r449d's NPlayerGui mapping is live:** after building or changing a drawer header, count the landed rows `shared_header_redefinitions`
flags for it, and port any that flip (HP21-1 / RHP22-2) or write them down as holds.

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
  (through RHP24, R517, the one-PDB ruling and the r449d note).
- **HP24's hand-back:**
  - NOTES.md;
  - UNITS/hp24_melee_dtor (the drawer pair form);
  - evidence/i1/pk (the scratch-0x0043B570 pk TSVs, with and without COUNTREF);
  - VT_CENSUS.tsv, VT_CENSUS_SUMMARY.tsv, DEBT.tsv and tools/.
- **HP24's objects:** `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP24/work/vtc/obj/`
  (read only, for item 3).
- **HP23's hand-back:** `pending/2026-11-30_hp23_handback/`: UNITS/hp23_ab_dtor (the pair form) and evidence/i2 (the
  scratch-0x0043B570 form).
- **HP20's:** `pending/2026-11-30_hp20_handback/`: DRAWERS.tsv (the QuestInfo row).
- The landing READMEs are `batches/2026-11-30_landing_hp2{3,4}_*/README.md`.
- Copy what you use into your folder and fix the hard-coded agent paths first.
- **Debt:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv`. **Holds:** `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`
  (line 68: 0x0043B570).
- **RTTI:** `rebuild/manifest/rtti-vtables-full.tsv`. **Layouts:** `ghidra_out/struct_layouts_egor.tsv`.

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP25/`, lock owner `HP25`.

**The naming agent beside you is NF518** (lock owner NF518). Its rows:
- the AbilityButtons / GuildSeal DeleteData and Reset rows 0x004439C0, 0x00444980, 0x004454E0 and 0x00445520;
- 0x00440770 and 0x00655B4E (std list selves) and their binders;
- 0x0043E420 / 0x00438230.

Stay off those rows and its locks. A COORD lock is "come back later", not a hold.

**Locks:** lock only the rows you edit. A compile-only census, link set or pk read needs no lock. List your locks in LOCKS.txt.

**Sandbox roots:** make every symlink with `ln -sfn`. After building a root, run
`find /home/user/FableDecomp -maxdepth 3 -newer $A/BRIEF.md -not -path '*/.git/*' | head`, and stop if it lists anything of yours.

**A row's self comes from its `// Leaf:` line or the tracker's rec dump, never from `rebuild/oracles/self_symbols.tsv` alone** (R507-4).
**Run pk_all with `--leaf=<the row's Leaf>` every time**, and check that the TSV's `# leaf` line names the row's self (R508-5).

## Work, in order
1. **The CDrawQuestInfo pair, in hp23_ab_dtor's / hp24_melee_dtor's form.** It is the last drawer on HOLDS line 68.
   - **The rows:**
     - 0x00443D70 `??1CDrawQuestInfo@NPlayerGui@@QAE@XZ` (agree_pdb), today on a local model;
     - 0x00444EB0, its `??_G`, today the stand-in self `?VecDel@T@@QAEPAXI@Z`.
   - **The existing definition (checked by the coordinator, RHP24-2):** `engine/NPlayerGui_CDrawQuestInfo.h` defines
     `NPlayerGui::CDrawQuestInfo` on CDrawBase.
     - It is ungated: real members, with `sizeof == 0x5c` asserted.
     - It declares no user destructor, so the destructor is implicit, as retail's.
     - Its ctor is under `FABLE_RETAIL_CDRAWQUESTINFO_CTOR_PASS23`, and other opt-ins add declarations only.
     - `engine/CPlayerGui.h` only forward-declares the class.
     - 38 landed rows include the header. Land the pair on it, and confirm there is no other definition first.
   - **If the header needs a change:** an add-only new opt-in. A body change needs RHP14-1's includer proof.
   - Port the pair. Every binder of the stand-in `??_G` / `??1` spellings moves in the unit, each its own row in UNITS.tsv. If the
     `??_G` self lands a PDB name, any descriptive_names line for it goes (DESCRIPTIVE.tsv).
   - **Added gate (RHP20-1, RHP24-1):** in a scratch 0x0043B570, QuestInfo's DeleteData, `??1` and `??_G` copies read EQ. A NEQ whose
     cause is a TU-wide define of 0x0043B570's own is RHP24-1's case: diff the with / without-define pk TSVs and report.
   - **Stop rule:** if the header members do not reproduce the landed `~CDrawQuestInfo` 0x00443D70 raw-equal, write the difference and
     go to item 2.
2. **The 0x0043B570 unit (RHP19-3; HOLDS line 68).**
   - Build a scratch 0x0043B570 (`??0CPlayerGui@@...`) with:
     - all nine drawers on their landed headers and opt-ins (Health, 2DText, Perceivers, GuildSeal, Melee, MiniMap `_TYPED_PASS26`, QAI,
       AbilityButtons, and QuestInfo after item 1);
     - `FABLE_RETAIL_CDEFPOINTER_RELEASE_COUNTREF` dropped or scoped (RHP24-1);
     - CDrawBase's `FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_VSLOTS` opt-in, for the retail slot order. HP24's census found `??_7CDrawNPCName`
       slots 0 / 1 swapped on the default branch.
   - **Gate:**
     - the leaf is raw-equal, with 0 leaf-referenced NEQ;
     - a pk_all `--leaf` diff against HEAD's 0x0043B570 object over every copy, with nothing going EQ -> NEQ;
     - definer link 0 new duplicates; r449d strict HEAD v new "not worse";
     - vftable slots read against rtti-vtables-full.tsv.
   - If the gate passes, hand it back as a unit (UNITS/hp25_cplayergui_ctor).
   - **Stop rule:** if any leaf-referenced NEQ remains, hand back a per-copy table (copy, size v size, cause) instead of a unit.
3. **Slot-derive pilot, count only (no new compiles, no locks, nothing lands).**
   - Read HP24's existing objects in `work/vtc/obj` (above).
   - For every `??_7` whose vftable resolves through a reloc_bindings `??_7` line (vftable symbol -> retail vftable address), emit the
     candidate (symbol, target) pairs per slot from rtti-vtables-full.tsv. Key them as apply_table keys them, (symbol, target), and
     skip pairs already recorded.
   - Split the candidates whose symbol differs from the target's landed self into two groups:
     - (a) placeholder virtuals of a local model (`?v00`-style, row-local classes): header debt, not name fixes;
     - (b) real spelling differences in the same class hierarchy: name fixes.

     Count each group, and list (b) in SLOT_NAME_FIXES.tsv.
   - Run a sandbox tracker before and after (the candidate lines applied to a copy of reloc_bindings in your folder), and report the
     agree_pdb change and the moves by status.

**Not yours:**
- NF518's rows (above);
- NF519's rows: 0x00443AA0, Melee's Reset, 0x00445350, 0x00445400, the MiniMap ctor 0x0064E83F, and QuestInfo's DeleteData / Reset
  rows (0x00445370, 0x00445470);
- the GetSubDef family, the CCreatureAction family, GetEvent, 0x009A60D0's Reset, `_M_insert_overflow`;
- GetScriptThing's rows, 0x013B8790, and the 10 r449d HOLDS rows other than 0x0043B570.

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
