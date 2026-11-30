# NF524 (2026-11-30): NF520's 17 port_onto_header slot rows, then the rows unblocked by HP28 / NF522, then the namespace and `??_E` slot rows

**Rules:** read `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md` (one page) and follow it. Look up a cited
ruling in BRIEF_NF_BATCH.md only when a case needs it. CLAUDE.md's naming and byte-purity rules apply. **Every row takes the full gates
(R521-2).**

**Git is refused, even read-only** (`git log`, `git show`, `git status`): two earlier agents ran `git log` by mistake. To read HEAD, use
the working tree, which is HEAD; to read history, ask the coordinator.

**HEAD:** 3f768d1f82 or later. The coordinator is landing HP28 (QuestInfo, Def slots, drawer ctors) and NF523 (stat-bar family) now.
You will get "HEAD moved" messages.

## Item 1: NF520's 17 port_onto_header rows (start here; they calibrate this recipe)
`/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-11-30_nf520_handback/SLOT_QUEUE.tsv`, route port_onto_header, including
0x00477288 (CEngineLocalDetailGeneratorDef::Copy onto engine/CDefClassBase.h, R520-2 ii).
- Each row moves from its row-local model onto the engine header, with its PDB slot self, plus its slot line (HAND_TABLE_CHANGES,
  witnessed by the vftable emitter, confirmed with the slot reader).
- If the header lacks a declaration, write the declaration (header, class, line) for the header lane and move on.
- Report the yield: ported / needs a header declaration / held. It decides whether the 532 port_onto_header pairs in HP28's
  SLOT_PDB_CLASSES.tsv become the next recipe.

## Item 2 (after the "HEAD moved" message for HP28)
- **0x0043CB60** -> `??_G?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@UAEPAXI@Z` (R522-3; one PDB, used as proven), on HP28's
  `FABLE_RETAIL_SINGLETON_INLINE_DTOR` opt-in. Re-read 0x0043B570 and its slot pairs first.
- **T1 pool line 563** (`naming/recipes/T1_BINDER_RESPELL.tsv`), on HP28's `FABLE_RETAIL_CTCHASTE_HP28_GETACTIONSPEEDMULTIPLIER_CONST`.
- **The three NUISystem::CHoverable slots** 0x0055BAE0, 0x0055BBF0 and 0x0055BDE0, as local-model respells with a DEBT line
  (RHP28-2). The flat generated engine/CHoverable.h with no base headers is the checkable reason R520-2 (ii) asks for.

## Item 3
- **T1 orders 765, 1328 and 1866:** respells inside an existing row-local model (R522-7: rename only if there is no new member, vfptr
  or layout change).
- **The three row-self-wrong namespace cases** from NF523's `SELF_TARGET_VERDICTS.tsv`: 0x0056E3E0 and 0x0069DF50 (NCameraModes),
  0x007650D0 (NShape).
  - **R523-3:** moving a class into a namespace changes defined symbols, so this is a port. Put it on the engine header if one exists;
    otherwise do a local-model respell with debt.
- **The 8 slot-spelling-wrong `??_E` rows** in the same file (0x0052E2F0, 0x0053FC30, 0x0055C8D0, 0x00739EE0, 0x0079BDF0, 0x007A50F0,
  0x009EA230, 0x00ABECF0): port_onto_header (R520-2).
- NF523's hand-back: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF523/`.

## Old-spelling census (R522-6 / R522-8)
For every respell that drops a spelling, census every landed object outside your run that still emits the old spelling. A spelling
still emitted keeps its table line, rewitnessed in HAND_TABLE_CHANGES.tsv (the lander drops a TABLE_CHANGES line witnessed outside the
run); it is never deleted.

## Order and stop
Item 1, then 2, then 3. Each batch is a land_scripted run dir with at most 50 rows. Pair rows that need each other into one unit in
UNITS.tsv (same unit column). Hand back when context gets short, with what is gated.

## Setup
- Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF524/`. Lock owner `NF524`;
  lock only the rows you edit, and list them in LOCKS.txt.
- Tools: NF522's and NF523's `tools/`. The slot reader is
  `/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/witness501s.py` (set `RV_A` to a work dir in your
  folder).
- **The other agent is HP29** (header lane: CIntelligentPointer.h, the `*Def` headers, CFadeInFadeOutBase.h, the CTemporaryBuffer model
  in include/candidates/landscape_background_patch_compressed.h). Stay off rows it ports. If a row's header is one HP29 is editing,
  write it down and move on.
- Never edit rebuild/include. If a grade times out, rerun it alone once.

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
