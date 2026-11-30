# HP30 (2026-11-30): screen the header_lane pairs, the stat-bar binders and copies, the CFadeInFadeOutBase ctor, then the *Def headers

**Rules:** read `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md` (one page) and follow it. The gates
and hand-back below are the header lane's. Look up a cited ruling in BRIEF_NF_BATCH.md only when a case needs it.

**HEAD is fe6059dcc9** (2026-11-30). Never run git, even read-only: three agents ran `git log` to find this hash. The working tree is HEAD.
The coordinator is landing NF523 (the stat-bar family, plus three headers: a new engine/NPlayerGui_CAutoPickupBar.h and implicit-dtor
opt-ins in NPlayerGui_CStatBar.h / NPlayerGui_CMultiStatBar.h) and then HP29 (CIntelligentPointer ??_G rows, CObjectFamilyDef /
CThingBaseDef GetSizeofClass, 0x0082A460, 0x00BE8920). You will get a "HEAD moved" message after each.

## Item 1 (no compile, start now): screen the header_lane pairs
HP28's `SLOT_PDB_CLASSES.tsv` (`/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-11-30_hp28_handback/`), kind
header_lane, generated_header n: 240 pairs. HP29 found that the CIntelligentPointer.h label was a text-heuristic miss: the header already
emitted the member.
- For each pair, check whether its engine header already declares the member **with the PDB signature**, unconditionally or under an
  existing opt-in.
- Write `HEADER_LANE_SCREEN.tsv` (pair, header, declared yes / opt-in / no, evidence). The "yes" lines go to the naming lane, so
  report their count.
- Also read 0x0045951B's slot order. HP29 held it because a `Transfer` symbol sits at slot 0, paired with a deleting-destructor self.
  Give a verdict.

## Item 2 (after the "HEAD moved" message for NF523): the stat-bar binders and copies (R523-1, RHP27-1)
- **Binders:** the stat-bar `??1` / `??_G` binder rows 0x00443190, 0x004431F0, 0x00443220, 0x00443C50 and 0x00443CA0 (NF523's
  BINDERS.tsv). Port them onto the stat-bar headers, using NF523's opt-ins.
- **Copies:** the four stat-bar DeleteData copies in 0x0043B570 (0x00444D90, 0x00444DD0, 0x00444E10, 0x00444E50 are NEQ 8 v 52 / 52 /
  60 / 60). Port them to EQ. The callees now have landed definers.
- **Hand-backs to read:** NF523 `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF523/`
  (NOTES, BINDERS.tsv, HEADERS/) and HP27 `pending/2026-11-30_hp27_handback/` (RULINGS_NEEDED R1's port sketch).

## Item 3 (after the "HEAD moved" message for HP29): 0x00436560 onto HP29's inline-ctor opt-in (RHP29-1)
- Port 0x00436560 (CFadeInFadeOutBase ctor, retail's row) onto `FABLE_RETAIL_CFADEINFADEOUTBASE_HP29_INLINE_CTOR`, with an emission
  harness, so the ctor link duplicate (R522-5) goes from 1 to 0. State that expectation before the run.
- T3 line nf295 names it: list it in T3_PULL.tsv.

## Item 4: the *Def headers that really need a declaration
Take the item 1 "no" lines in pair-count order, in HP28 / HP29's `_HP2x_DECLS` form (GetSizeofClass / Transfer / Copy ...). HP29's
resume notes are in its NOTES.md (`/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP29/`).

## Rulings in force
- **RHP29-2:** the vptr may replace an opaque `UnknownNN` / dummy field at +0x00 in an opt-in branch, when all of these hold:
  - the default branch is HEAD's text;
  - the size and offset asserts hold in both branches;
  - the PDB gives the virtual.
- **RHP29-3:** asserts pinned to their HEAD lines when an opt-in shifts them.
- **RHP28-4** for type swaps under an opt-in.
- **R522-6 / R522-8:** census every old spelling your TABLE_CHANGES drop, and rewitness rather than delete a live one.
- **Hand-back format:**
  - each UNITS.tsv row that needs another row shares its unit value;
  - one RESULTS.tsv header, with one line per row;
  - rewitnesses or adds witnessed outside the run go in HAND_TABLE_CHANGES.tsv.

## Setup
- Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP30/`. Lock owner `HP30`.
- Tools: HP29's and HP28's `tools/`. The slot reader is
  `/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/witness501s.py` (set `RV_A` to a work dir in your folder).
- **The other agent is NF524** (naming lane). Stay off its rows:
  - SLOT_QUEUE's 17 port_onto_header rows (incl. 0x00477288);
  - 0x0043CB60;
  - the CHoverable rows 0x0055BAE0 / 0x0055BBF0 / 0x0055BDE0;
  - 0x0056E3E0, 0x0069DF50, 0x007650D0;
  - the 8 `??_E` rows in NF523's SELF_TARGET_VERDICTS.tsv;
  - T1 lines 563 / 765 / 1328 / 1866.
- If a grade times out, rerun it alone once.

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
