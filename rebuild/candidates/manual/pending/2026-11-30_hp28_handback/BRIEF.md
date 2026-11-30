# HP28 (2026-11-30): the QuestInfo override opt-in and ctor, SLOT_QUEUE's five header-lane items, the Damage / HTC ctors, then a slot-pair classification

**Rules:** read `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md` (one page) and follow it. The gates and
hand-back below are the header lane's. Look up a cited ruling in BRIEF_NF_BATCH.md only when a case needs it.

**HEAD:** 9d0d15f8bb or later (NF520 landed). The coordinator is landing HP27 now: the Damage / HTC drawers in 0x0043B570, plus
`engine/NPlayerGui_CDrawDamage.h` `_HP27_DECLS` / `_HP27_LIST_BASE_DTOR_DECL` and `engine/NPlayerGui_CDrawHighlightingTargetingCursor.h`
`_HP27_DECLS`. You will get a "HEAD moved" message when it is in. Start item 1; do not start item 3 before that message.

## Item 1: the QuestInfo override opt-in and ctor 0x0064F659 (R520-1)
- The ctor needs a `ClearPrimitivesIfNecessary` override declared on `engine/NPlayerGui_CDrawQuestInfo.h`. Retail vftable 0x0125A688
  slot 0 = 0x00644D0E. Without it, the ctor emits CDrawBase's slot-0 name.
- First read both retail slots of 0x0125A688, and 0x00644D0E's own `// Leaf:` line. The table binds the CDrawBase name there, and its
  self may be a stand-in (as 0x00643DE5's was, F519-1). If it is, port 0x00644D0E with the ctor, as HP26 did for the MiniMap.
- Add the opt-in in the MiniMap `_HP26_VIRTUALS` form (add-only, includers proven). Then port the ctor in NF517 K1's form (F520-1: the
  GuiMode typing, the 0x00655B33 list ctor). NF520's notes are in
  `/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-11-30_nf520_handback/NOTES.md`.

## Item 2: SLOT_QUEUE's five header_lane items
`/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-11-30_nf520_handback/SLOT_QUEUE.tsv`, route header_lane: CFrontEndDef,
CObjectFamilyDef, and three NUISystem::CHoverable.
- Each needs a declaration (usually `virtual`) on an engine header before the slot respell can land.
- Add each as an add-only opt-in, with includer proof. Port the rows that the opt-in serves.
- If an item needs a layout change, stop and write it up for a ruling instead.

## Item 3 (after the HEAD-moved message): the Damage / HTC ctors 0x0064D3DA and 0x006542A4
- Both are split_fixable rows in T3 with stand-in selves. Port them onto the new HP27 `_HP27_DECLS` opt-ins, in NF517 K1's form.
- Both are T3-held: list their T3 lines in T3_PULL.tsv; the coordinator pulls them at landing.
- HP27's notes: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP27/NOTES.md`.

## Item 4 (last, no compile): classify HP27's 1,283 pdb_name slot pairs
`/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP27/evidence/i3/` (SLOT_OTHER, kind
pdb_name). Sort them by NF520's SLOT_QUEUE kinds: same_scope, port_onto_header, header_lane, folded, not_respell, unclassified.
- Write `SLOT_PDB_CLASSES.tsv` with counts per kind.
- Then, if context remains, continue HP27's item 3 remainder: TO_COMPILE.txt batches 012-107, 19,192 rows. That is the prefilter's last
  1,151, then 18,041 `virtual`-text rows. HP27's NOTES says how to resume (`tools/next3.sh`, `tools/job_i3fin.sh <new tag>`, with a
  fresh tag). Output only; apply nothing (RHP25-5).

## Rulings for this round
- **RHP27-1:** no port may add references that no landed row defines. The stat-bar DeleteData copies wait for the naming lane's
  respell of 0x0043FD40 / 0x0043FD80 / 0x004407B0. Do not port them.
- **RHP27-2:** a self-target `??_E` slot that folds to the row's own `??_G` Leaf is skipped.

## Setup
- Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP28/`. Lock owner `HP28`.
- Tools: HP27's `tools/` and HP26's; the slot reader is `.../r28/nf501/rv/tools/witness501s.py` (copy it).
- **The other agent is NF522** (naming lane). Stay off its rows:
  - T1_BINDER_RESPELL.tsv pool orders 3, 27, 28, 29, 313, 563, 765, 907, 1789 (their binder rows);
  - 0x0043CB60 and 0x00444F20;
  - 0x00436560 and the CFadeInFadeOutBase ctor definers;
  - SLOT_QUEUE's 17 port_onto_header rows, including 0x00477288.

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
