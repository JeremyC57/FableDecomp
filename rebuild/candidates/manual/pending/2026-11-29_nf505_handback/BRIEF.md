# NF505 (2026-11-29): the virtual-letter respells, the 0x013CA818 binders, the anchored initializers' thunks, small items (no header changes)

## Read only
- **The batch brief:** the top section of `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md`, and its
  rulings from "NF487 (2026-11-29" to the end (through R504 and RHP9).
- **NF504's hand-back:** `rebuild/candidates/manual/pending/2026-11-29_nf504_handback/` (LETTERS.md, letters/, THUNKS.md, NOTES.md,
  FOLLOWUPS.tsv, RULINGS_NEEDED.tsv, tools/, tracker/ incl. `anchor_thunk504.py`). Copy the tools into your folder and fix their
  hard-coded `agentNF504` paths first.
- NF503's and NF502's hand-backs (`pending/2026-11-29_nf50{2,3}_handback/`), the landed `rebuild/oracles/einit_anchors.tsv`,
  `einit_thunks.tsv`, `datum_witnesses.tsv`, and `tools/decomp_pipeline/linux_lane/lane_tools/coordinator/anchor_witness.py`.
- **The plan:** `docs/pipeline/NAMING_QUEUE_PLAN.md`. **Debt:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv`. **Holds:**
  `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`.
- docs/pipeline/GOTCHAS.md by grep only (nf499, nf501, nf502, R502, R503-6, row_sha1, anchor, land_scripted, Option S, FABLE_ROOT,
  /dev/null).

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF505/`, lock owner `NF505`.
**The other agent is HP10** (header lane, lock owner HP10). **The coordinator runs a witness pass** under lock owner COORD; a COORD lock
clears within one 500-row chunk, so a COORD-held row is "come back later", not a hold. Lock only rows you edit; a compile-only census,
link set or pk read takes no lock. Build your own caches and recompute before each batch: HEAD moves under you. The coordinator is
landing NF504's batches while you start; items 2 and 3 wait until those are in the tree (check against HEAD).

## Work, in order
1. **Virtual letters (R504-1).** NF504 found 180 of the 305 virtual-only letter rows already carry a `virtual` member in the row's own
   model, so the virtual letter is a respell there.
   - **Generator fix first:** the rename set must include every symbol that embeds the self's mangled name: function-local statics, as
     in 0x00B7F0F0, with their reloc_bindings lines respelled too.
   - Pilot 50 of the 180, across classes, with no hand edits. Scale in 50-row batches if the pilot reaches 60%.
   - Gates beyond the usual: leaf raw-equal; the `??_7` definer sets HEAD v new with a planted control; the definer link for each new
     name (F504-2: a PDB name already defined by a FORCEINLINE copy elsewhere is a duplicate).
2. **The 0x013CA818 binders (F504-9), after NF504's tp is in.** Respell 0x00404440 and 0x0042E3CE as one unit, so 0x013CA818 and tp's
   unit 0x01224090 / 0x0122A740 can close. Then, for each other tp datum that stays open, the binders that block it.
3. **The anchored initializers' thunks.** For each of the 15 initializers in `rebuild/oracles/einit_anchors.tsv`, the atexit thunk it
   registers becomes an Option S thin row on its owner (the thunk includes the initializer row).
   - With NF504's `anchor_thunk504.py` rule: confirm it takes the thunk's address from the owner's compiled `push offset _$E2`
     relocation, not from a body match (every CCharString thunk grades alike with relocations masked).
   - Hand back the rule as a tracker patch with its compare: the rule alone moves 0, and the rule plus the rows moves exactly those thunks.
     Plant a control: a thunk whose owner is not anchored stays open.
4. **Small items:**
   - the hs holds 0x00AEDDC0 (census TOO_MANY) and 0x00AEE940 (clang);
   - F504-2's two rows (0x00B7EEC0, 0x00B7F3B0) as units with their FORCEINLINE definers 0x00B761D0 / 0x00B751F0.

## Gates (each row)
- vland HEAD = new; objgate ALL_EQ with `.drectve` equal (a thunk unit: R503-1's gate in place of ALL_EQ).
- r449d strict HEAD v new not worse; a strict-debt row whose pk NEQ copy is leaf-referenced is a hold (R502-2).
- name_gate like for like (R499-3b); pk; `??_7X` / `??_GX` definer sets with a planted control.
- **Definer link (RHP8-6):** every landed row naming a new self's member, compiled and linked with the unit: 0 duplicates over HEAD.
  State the expected count of the planted object's strong external definitions before the run (R504-8).
- Callee spellings with reloc_identity.check, data references included: differential and absolute.
- **Table lines:** every reloc_bindings line a unit's rows witness, re-derived from the new object; a TABLE_CHANGES line for each one
  that no longer reproduces. A compiled census of every row naming a datum or a respelled member (rows that fail clang compile under
  VC7.1 instead).
- **Hash-keyed lists:** `naming_status.row_sha1`; a row that already has a line gets a replacement, not a second line.
- A per-address tracker dry run per batch, catalog lines first, against a same-tree run without your change: 0 new splits. For every
  row that should close and does not, write why (an ignored line looks like a split datum).
- Every catalog name character-for-character in a PDB set, or registered best-evidence with its basis.
- Every T3 line naming a target, matched by tag and address (R499-8).

## Hand-back
- land_scripted run dirs under `batches/<n>/` (each with rows.txt and a `// Leaf:` line on every self row), `tools/`, `tracker/`,
  `LETTERS.md`, `THUNKS.md`, CATALOG.tsv, DESCRIPTIVE.tsv, DATUM_WITNESSES.tsv, EINIT_THUNKS.tsv (with EINIT_EVIDENCE.tsv), NOTES.md,
  RULINGS_NEEDED.tsv, FOLLOWUPS.tsv.
- At most 50 rows per batch. No retail or donor byte dumps in any file.
- Hand back after items 1-3, when the rest needs rulings, or when context is getting short.

Rules:
- One heavy compile job at a time. Each compile batch is its own call.
- No sleep and no busy waits; check background jobs with `kill -0`; never `pgrep -f`, `pkill` or `killall`.
- **Never run `rm` in any form**, and never `mv` anything to `/dev/null`. Use naming_batch/clean.py for your own folder.
- Every grade runs under `timeout 900`.
- Never write in `/home/user/FableDecomp` (PYTHONDONTWRITEBYTECODE=1) or in `/tmp` outside your folder; never run git.
- Never edit rebuild/include.
- Run lane tools with `FABLE_ROOT` set (env.sh sets it). `export S` before lock.sh. Create an `evidence/` folder first.
