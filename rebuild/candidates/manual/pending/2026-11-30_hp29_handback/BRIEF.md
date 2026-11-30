# HP29 (2026-11-30): header-lane slot declarations by header (CIntelligentPointer first, then the *Def headers), the CFadeInFadeOutBase inline-ctor opt-in, the CTemporaryBuffer model

**Rules:** read `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md` (one page) and follow it. The gates and
hand-back below are the header lane's. Look up a cited ruling in BRIEF_NF_BATCH.md only when a case needs it.

**HEAD:** 3f768d1f82 or later. The coordinator is landing HP28 now. HP28 touches five headers:
- engine/NPlayerGui_CDrawQuestInfo.h
- engine/CFrontEndDef.h
- engine/CObjectFamilyDef.h
- engine/CTBaseSingletonNoDefaultAlloc.h
- engine/CTCHaste.h

**Do not edit those five until the coordinator's "HEAD moved" message.** HP28's hand-back:
`/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP28/`. Read NOTES.md (its item 2 is the
form to follow), SLOT_PDB_CLASSES.tsv and tools/.

## Item 1: header_lane slot pairs, by header (HP28 item 2's form)
SLOT_PDB_CLASSES.tsv `kind = header_lane` with `generated_header = n`: 240 pairs over 219 headers. Each needs a declaration on its
engine header before the slot respell lands. That declaration is usually the virtual member with its PDB spelling, as an add-only
`_HP29_DECLS` opt-in with includer proof. Then port the row the opt-in serves, and add its slot line (HAND_TABLE_CHANGES, witnessed by
the vftable emitter, confirmed with the slot reader).
- **First, `engine/CIntelligentPointer.h`** (15 pairs).
- **Then the `*Def` headers in pair-count order**, in HP28's CFrontEndDef / CObjectFamilyDef form (GetSizeofClass / Transfer / Copy /
  ...): CCameraManagerDef, CThingBaseDef, CCarrySlotDef, CVillagePeopleDef, the three CCombatAbilityBlock*Def, NUISystem_CUIMiscThingsDef,
  and others down the list. After HEAD moves you may also do CObjectFamilyDef's other pairs.
- **Units:** one unit per header, with at most 50 rows per batch.
- **Read the `bucket` column before acting on a line.** `self_free_function` means the row's self is a free function where the PDB has
  a member, so the row moves into the class. HP28 warns that the classes are text heuristics.
- **A layout change stops the header:** write it up for a ruling instead.

## Item 2: the CFadeInFadeOutBase inline-ctor opt-in (R522-5)
`??0CFadeInFadeOutBase@@QAE@XZ` is defined by 0x00436560 (retail's row) and by 0x0082A460 (a local class with an inline ctor), which
is a link duplicate. Add an inline-ctor opt-in on engine/CFadeInFadeOutBase.h (HP26 added `_HP26_CTOR` there) so 0x0082A460 can stop
defining its own. Port 0x0082A460 onto it if that is a header-model swap with the leaf raw-equal; otherwise hand back the opt-in alone.

## Item 3: the CTemporaryBuffer model (R522-6)
0x00BE8920, a DIFFER row, still emits `??1CTemporaryBuffer@@QAE@XZ` through include/candidates/landscape_background_patch_compressed.h.
The PDB dtor is virtual (`UAE`). Make that model declare the virtual dtor (add-only opt-in, or the checkable reason why not), so that
the last QAE binder goes. The row is DIFFER: compare it HEAD v new by object (objgate / objeq), not by grade. State the table line's
fate: delete it when no landed object emits QAE.

## Rulings for this round (the coordinator, via the advisor)
- **RHP28-2:** the three NUISystem::CHoverable slots are not a header round. They go to the naming lane as local-model respells.
- **RHP28-3:** a declaration that cannot change in place add-only takes an opt-in; the default line stays as debt.
- **RHP28-4:** a type swap under an opt-in is accepted only when all of these hold: the default branch is HEAD's line verbatim, the
  size assert holds in both branches, the PDB layout gives the member that type, and the type is defined once under rebuild/include.

## Setup
- Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP29/`. Lock owner `HP29`.
- Tools: HP28's and HP27's `tools/`. The slot reader is
  `/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/witness501s.py` (set `RV_A` to a work dir in your
  folder).
- **The other agent is NF523** (naming). Stay off its rows: 0x0043FD40, 0x0043FD80, 0x004407B0, the stat-bar dtor rows 0x00443190 to
  0x00443CA0, 0x00444D90, 0x00444DD0, 0x00444E10, 0x00444E50, 0x00445270 and 0x004452E0.
- If a grade times out, rerun it alone once before treating it as a failure.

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
