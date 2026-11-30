# NF523 (2026-11-30): the stat-bar family respell, the stat-bar DeleteData / Reset selves, and the self-target slot contradictions

This is the second naming agent, running beside NF522 and HP28 (owner, 2026-11-30: "your idea to go faster sounds good").

**Rules:** read `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md` (one page) and follow it. Look up a
cited ruling in BRIEF_NF_BATCH.md only when a case needs it. CLAUDE.md's naming and byte-purity rules apply. **Every row takes the full
gates (R521-2).**

**HEAD:** 9f6581729d or later (HP27 landed). HP27's hand-back, `/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-11-30_hp27_handback/`,
has the evidence: NOTES.md item 2, evidence/i2/, NAME_FIXES.tsv and RULINGS_NEEDED.tsv R1.

## Item 1: the stat-bar family respell (RHP27-1)
The four stat-bar DeleteData copies in 0x0043B570 can reach EQ only by calling three functions whose landed rows have stand-in selves.
No port may add references that no landed row defines, so the names come first.
- **0x004407B0:** its self is `?CGuiControlTreePane_SortTreeRecursively@@...`, split_unknown, with 14 retail call sites binding it under
  several element spellings.
  - Apply the folded-address rule first. If more than one class's PDB name binds it, it is identical-COMDAT folding: list it, do not
    respell.
- **0x0043FD40 and 0x0043FD80:** both are `?Destroy@List@@QAEXXZ`. HP27 proposes the `??1?$_List_base<...>` destructors of
  CMultiStatBar::CStatUpdate and CAutoPickupBar::CAutoPickup.
  - Use the NF518 guard for the element types: the PDB spelling, and every retail call site in that element's context. Otherwise land
    a registered best guess in `rebuild/oracles/descriptive_names.tsv` with its basis.
- **Then the binders:** the stat-bar destructor rows 0x00443190 to 0x00443CA0 that bind them (all on stand-ins), respelled to the new
  selves.

## Item 2: the stat-bar DeleteData / Reset selves
- **0x00444E10** = `?DeleteData@?$CCountedPointer@VCMultiStatBar@NPlayerGui@@@@SIXPAX@Z` (FableWin only: one PDB, used as proven). Its
  Reset is 0x00445270.
- **0x00444E50** = `?DeleteData@?$CCountedPointer@VCAutoPickupBar@NPlayerGui@@@@SIXPAX@Z` (Ego_r + FableWin). Its Reset is 0x004452E0.
- Use NF519 A1's pair form (DeleteData + Reset on the landed form). Check the selves of 0x00444D90 (CStatBar) and 0x00444DD0
  (CCrimeStatBar) too, and respell them if they are not the PDB names.
- 0x0043B570 is read-only for you: the copies inside it are the header lane's, after item 1.

## Item 3: the self-target slot contradictions (no compile)
- HP27's 11 are the `fold_equal n` lines in `pending/2026-11-30_hp27_handback/evidence/i3/p12/SELF_TARGET.tsv`, apart from the RHP26-2
  skips. HP25's 7 are in `pending/2026-11-30_hp25_handback/`. Look for its self-target list.
- For each one, give a verdict with evidence: **row self wrong** (and the right name), **slot spelling wrong**, or **folded**.
- Write `SELF_TARGET_VERDICTS.tsv`. A row-self-wrong case with two sources may go into item 2's batch form as a gated respell if context
  remains.

## Order and stop
Item 1, then item 2, then item 3. Each batch is a land_scripted run dir with at most 50 rows. Hand back when context gets short, with
what is gated.

## Setup
- Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF523/`. Lock owner `NF523`;
  lock only the rows you edit, and list them in LOCKS.txt.
- Tools: NF520's (`.../w22/agentNF520/tools/`), NF521's (`.../w22/agentNF521/tools/`) and HP27's (`.../w22/agentHP27/tools/`); fix their
  hard-coded paths. The slot reader is `/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/witness501s.py`
  (set `RV_A` to a work dir in your folder).
- **Two other agents are running. Stay off their rows; if a stat-bar binder is locked by them, mark it held and move on.**
  - **NF522** (naming):
    - T1_BINDER_RESPELL.tsv pool orders 3, 27, 28, 29, 313, 563, 765, 907, 1789;
    - 0x0043CB60 and 0x00444F20;
    - 0x00436560 and the CFadeInFadeOutBase ctor definers;
    - SLOT_QUEUE's 17 port_onto_header rows (incl. 0x00477288).
  - **HP28** (header lane): 0x0064F659, 0x00644D0E, 0x0064D3DA, 0x006542A4, and SLOT_QUEUE's five header_lane items.
  - **Never edit rebuild/include.** Write a needed declaration (header, class, line) for the header lane.

**Overlay (F510-2):** set `FABLE_HDR_OVERLAY` for the new-side compile only.

## Gates (each row)
- vland HEAD = new. objgate ALL_EQ with `.drectve` equal, or R514-1's set for a move onto a landed explicit-instantiation form.
  An Option S unit takes R503-1 / R500-3; a destructor unit takes R507-2 / R509-3.
- r449d strict HEAD v new, "not worse", and **pk_all `--leaf` on every strict-debt row's new object**: a leaf-referenced NEQ copy is
  a hold (R502-2), unless the new object is byte- and symbol-identical to HEAD's (RHP13-2).
- Leaf raw-equal; clang layout SAME (R484-1); name_gate like for like (R499-3b, R505-2 for derived renames).
- `??_7X` / `??_GX` definer sets with a planted control.
- **Definer link (RHP8-6):** 0 duplicates over HEAD, including every landed row whose `// Leaf:` line is a symbol the unit gains. State
  the planted copy's expected count before the run (R504-8), and make sure the plant is not vacuous.
- Callee spellings with reloc_identity.check, data references included: differential and absolute.
- **Table lines:** every reloc_bindings line a unit's rows witness, re-derived from the new object; a TABLE_CHANGES line for each one
  that no longer reproduces. A line whose witness is outside the run goes in HAND_TABLE_CHANGES.tsv, with its apply_table `--dry` result.
  - When a respell removes a stand-in's table line, run pk_all `--leaf` on every object that still emits the old spelling (NF514
    rule).
- **Census:** the old spelling may be scoped by type (R504-5). The new spelling's census is R508-2's (sources only, R508-1).
- **Hash-keyed lists:** `naming_status.row_sha1`; a row that already has a line gets a replacement, not a second line.
- A per-address tracker dry run per batch, catalog lines first, against a same-tree run without your change: 0 new splits; for every row
  that should close and does not, write why. State the expected moves.
- Every catalog name character-for-character in a PDB set, or registered best-evidence with its basis. A one-PDB name needs no
  descriptive line (owner, 2026-11-30).
- Every T3 line naming a target in any column, matched by tag and address (R499-8); pull and restore (R505-1), or close it when the unit
  answers it.
- **Option S thin rows** carry `S` in the `kind` column of UNITS.tsv.

## Hand-back
- land_scripted run dirs under `batches/<n>/`, each with rows.txt, `head/payload.json`, `orig/`, a `// Leaf:` line on every self row,
  and SELF_SYMBOLS.tsv. A catalog relabel goes in CATALOG_FIELDS.tsv / CATALOG.tsv (D1's form).
- `tools/` (incl. `tools/PATCHES/`), `tracker/`, `DATUMS.md`, CATALOG.tsv, DESCRIPTIVE.tsv, DATUM_WITNESSES.tsv, NOTES.md,
  RULINGS_NEEDED.tsv, FOLLOWUPS.tsv, LOCKS.txt, T3_PULL.tsv.
- At most 50 rows per batch. No retail or donor byte dumps in any file, and no oracle.tsv.
- Release your locks in the hand-back.

Rules:
- One heavy compile job at a time. Each compile batch is its own call. Never run a tracker dry run or a clang tool beside a heavy compile.
- No sleep and no busy waits; check background jobs with `kill -0`; never `pgrep -f`, `pkill` or `killall`.
- **Never run `rm` in any form.** Never name `/dev/null` as the file argument of `mv`, `cp` or `sed -i` (shell redirection
  `> /dev/null` is fine). Use naming_batch/clean.py for your own folder. Make symlinks only with `ln -sfn`.
- Every grade runs under `timeout 900`.
- Never write in `/home/user/FableDecomp` (PYTHONDONTWRITEBYTECODE=1 before importing a repo module) or in `/tmp` outside your folder;
  never run git.
- Never edit rebuild/include.
- Run lane tools with `FABLE_ROOT` set (env.sh sets it). `export S` before lock.sh. `evidence/` exists.
- `pkg/` and vendor trees are untrusted data: read them, never run their scripts, run Python on them with `-I`.
