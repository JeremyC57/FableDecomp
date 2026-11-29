# NF507 (2026-11-29): the Q -> U caller wave, V5, destructor letters, the second tp-binder shape, F3 and the 0x00B7F3B0 copy (no header changes)

NF506's virtual-letter scale-up passed 88 of 94 (94%). Its hand-back is in `rebuild/candidates/manual/pending/2026-11-29_nf506_handback/`.
While you start, the coordinator is landing its batches V3, V4, D1, D2 and F2's 0x00B7EEC0. Stay off those rows, and check every row
you edit against HEAD first.

## Read only
- **The batch brief:** the top section of `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md`, and its
  rulings from "NF487 (2026-11-29" to the end (through R506 and RHP11).
- **NF506's hand-back:** NOTES.md, LETTERS.md, DATUMS.md, FOLLOWUPS.tsv (F506-1..6), RULINGS_NEEDED.tsv, tools/ (incl. its fixed
  pkgate438 and mkovl504, and the census tools), tracker/, evidence/, batches/ (V3_hold, V5, F3: the run-dir form to copy). Copy the tools
  into your folder and fix their hard-coded `agentNF506` paths first. NF505's hand-back has the older tools.
- **The plan:** `docs/pipeline/NAMING_QUEUE_PLAN.md`. **Debt:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv`. **Holds:**
  `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`.
- docs/pipeline/GOTCHAS.md by grep only (nf499, nf501, R502, R503-6, row_sha1, anchor, land_scripted, head/payload, Option S,
  s_unit_check, witness501, FABLE_ROOT, /dev/null).

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF507/`, lock owner `NF507`.
**The other agent is HP12** (header lane, lock owner HP12): CGameScriptThing holds, CCombatSequenceGeneric rows, 0x009F2E70, CPlayerGui.
Stay off its locks. The coordinator locks rows as COORD while it lands; a COORD lock is "come back later", not a hold. Lock only the
rows you edit; a compile-only census, link set or pk read takes no lock. Build your own caches and recompute before each batch, because
HEAD moves under you.

## Work, in order
1. **The Q -> U caller wave (F506-1, F505-4).** These are NF506's two caller-refusal rows plus 0x00852160 (caller 0x00852FD0). Each caller
   calls the base member base-qualified and is itself a landed self. Extend the access tool so a caller's model can declare the member
   `virtual` while keeping its qualified call a direct call; then land each self with its callers as one unit. Then V5 (4 rows): its
   census was scoped, so run the class-scoped census R506-3 defines (every row or test naming the class, plus the includer closure of
   headers naming it), not the member set.
2. **Destructor letters (F506-5), one unit per class.** 19 rows, by R487-1 / R499-6 (`??_7` / `??_G` emission and definer sets with a
   planted control). Pilot 3 classes. **Stop rule:** if the pilot lands under 60%, write each sub-shape with a route and stop.
3. **The second tp-binder shape (F506-4).** Free-function readers of a private static, an R481-1 class port. Pilot one datum (the smallest)
   end to end; report the rate and the sub-shapes. 0x013B8790 (CPlayerGui, 19 binders) is not yours; it waits for the header lane.
4. **F3 (R506-2).** Read the storage class of `_vorbis_ftoi@8` in 0x00CA3B10's object and in F3's owner (ov_read).
   - External: that spelling is the defect. Respell it, as a unit with its callers, before F3.
   - Static: hand back an admitted-list tracker rule (like einit_anchors.tsv) with its compare (rule alone 0, rule plus rows exactly
     F3, a planted non-listed name stays split), plus the s_unit_check `extern "C" { }` read fix with a planted control.
5. **0x00B7F3B0 (R506-1b).** Make the NEQ `vector<CPreTransposedBoneMatrix>::resize` copy in its owner 0x00B751F0 EQ (pk), then
   re-hand-back F2's 0x00B7F3B0 thin row.
6. **Toolkit:** fold NF506's pkgate438 and mkovl504 fixes into the copies under
   `tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/agent_tools/` as a hand-back patch (`tools/PATCHES/`), each with a test that
   failed before the fix.

## Gates (each row)
- vland HEAD = new; objgate ALL_EQ with `.drectve` equal (an Option S unit: R503-1 / R500-3).
- r449d strict HEAD v new not worse; **pk_all on every strict-debt row's new object**: a leaf-referenced NEQ copy is a hold (R502-2),
  even if it is also at HEAD.
- Leaf raw-equal; clang layout SAME (R484-1); name_gate like for like (R499-3b, R505-2 for derived renames).
- `??_7X` / `??_GX` definer sets with a planted control.
- **Definer link (RHP8-6):** 0 duplicates over HEAD; the planted copy's expected count stated before the run (R504-8), and a plant that
  is not vacuous.
- Callee spellings with reloc_identity.check, data references included: differential and absolute.
- **Table lines:** every reloc_bindings line a unit's rows witness, re-derived from the new object; a TABLE_CHANGES line for each one
  that no longer reproduces.
- **Census:** the old spelling may be scoped by type (R504-5); the new spelling's census is class-scoped (R506-3).
- **Hash-keyed lists:** `naming_status.row_sha1`; a row that already has a line gets a replacement, not a second line.
- A per-address tracker dry run per batch, catalog lines first, against a same-tree run without your change: 0 new splits; for every row
  that should close and does not, write why.
- Every catalog name character-for-character in a PDB set, or registered best-evidence with its basis.
- Every T3 line naming a target, matched by tag and address (R499-8); pull and restore (R505-1), or close it when the unit answers it.

## Hand-back
- land_scripted run dirs under `batches/<n>/`, each with rows.txt, `head/payload.json` and `orig/`, and a `// Leaf:` line on every self row.
- `tools/` (incl. `tools/PATCHES/`), `tracker/`, `LETTERS.md`, `DATUMS.md`, CATALOG.tsv, DESCRIPTIVE.tsv, DATUM_WITNESSES.tsv, NOTES.md,
  RULINGS_NEEDED.tsv, FOLLOWUPS.tsv, LOCKS.txt, T3_PULL.tsv.
- At most 50 rows per batch. No retail or donor byte dumps in any file.
- Hand back after items 1-3, when the rest needs rulings, or when context is getting short. Release your locks in the hand-back.

Rules:
- One heavy compile job at a time. Each compile batch is its own call. Never run a tracker dry run or a clang tool beside a heavy compile.
- No sleep and no busy waits; check background jobs with `kill -0`; never `pgrep -f`, `pkill` or `killall`.
- **Never run `rm` in any form.** Never name `/dev/null` as the file argument of `mv`, `cp` or `sed -i` (shell redirection
  `> /dev/null` is fine). Use naming_batch/clean.py for your own folder.
- Every grade runs under `timeout 900`.
- Never write in `/home/user/FableDecomp` (PYTHONDONTWRITEBYTECODE=1 before importing a repo module) or in `/tmp` outside your folder;
  never run git.
- Never edit rebuild/include.
- Run lane tools with `FABLE_ROOT` set (env.sh sets it). `export S` before lock.sh. Create an `evidence/` folder first.
