# NF509 (2026-11-29): 0x00B7F3B0, the CLoadingMemoryFailureHandler destructor unit, the CTCPhysicsBase letters, the vorbis_ftoi unit (no header changes)

NF508's census control passed, and its sound-list census made the tavern unit cheap (293 rows instead of 9,429). Its TAV, V6 and P4 batches
are landing now: stay off 0x005EA010, 0x007D0850, 0x007D4410, 0x007D5730, 0x007D6F70, 0x007D8AB0, 0x008EA220 and 0x00406E30. Its
hand-back is in `rebuild/candidates/manual/pending/2026-11-29_nf508_handback/`. Rulings R508-1..5 are in the batch brief.

## Read only
- **The batch brief:** the top section of `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md`, and its
  rulings from "NF487 (2026-11-29" to the end (through R508 and RHP14).
- **NF508's hand-back:** NOTES.md, CENSUS.md, LETTERS.md, DATUMS.md, FOLLOWUPS.tsv (F508-1..8), RULINGS_NEEDED.tsv, tools/ (cen508 /
  the sound-list census, ctl508.sh, lgen507 / access507, the census drivers), tracker/, evidence/, batches/ (D8_hold, TAV: the run-dir form
  to copy). NF507's and NF506's hand-backs hold the older tools (`pending/2026-11-29_nf50{6,7}_handback/`). Copy the tools into your folder
  and fix their hard-coded agent paths first.
- **The plan:** `docs/pipeline/NAMING_QUEUE_PLAN.md`. **Debt:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv`. **Holds:**
  `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`.
- docs/pipeline/GOTCHAS.md by grep only (nf499, nf501, R502, R503-6, row_sha1, anchor, land_scripted, head/payload, Option S,
  s_unit_check, witness501, self_symbols, pk_all, --leaf, FABLE_ROOT, /dev/null).

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF509/`, lock owner `NF509`.

**The other agent is HP15** (header lane, lock owner HP15): the four CCombatSequenceDef rows (0x00461D50, 0x0046C6F0, 0x006EC4F0,
0x0044C72B), the R502-2 copies of the 16 held rows, the MiniMap rest, and 0x007232E0's direct call. Stay off its locks and those rows.

The coordinator locks rows as COORD while it lands; a COORD lock is "come back later", not a hold. Lock only the rows you edit; a
compile-only census, link set or pk read takes no lock. Build your own caches and recompute before each batch, because HEAD moves under you.

**A row's self comes from its `// Leaf:` line or the tracker's rec dump, never from `rebuild/oracles/self_symbols.tsv` alone** (R507-4).
**Run pk_all with `--leaf=<the row's Leaf>` every time**, and check that the TSV's `# leaf` line names the row's self (R508-5).

## Work, in order
1. **0x00B7F3B0 (R506-1b).** This item has been dropped twice: do it first.
   - Make the NEQ `vector<CPreTransposedBoneMatrix>::resize` copy in its owner 0x00B751F0 EQ (pk_all `--leaf`).
   - Then hand back F2's 0x00B7F3B0 thin row (Option S on its FORCEINLINE definer, R505-4; NF506's F2 batch has the form).
   - **Stop rule:** after two spellings, write the difference between our copy and retail (sizes, the first differing instruction class,
     no bytes) and go on.
2. **The CLoadingMemoryFailureHandler destructor unit (F508-3; R507-2, R508-3, R508-4).**
   - The unit is an Option S unit owned by the dtor row 0x009D5EE0, with the `??_G` row 0x009D8140 as its thin row, plus NF508's
     slot-1 completion.
   - Gates: NF508's D8 gates plus the Option S gates (R500-3 / R503-1, s_unit_check). Slot 1's retail target needs a landed row whose
     Leaf is HandleFailedAllocation, and that row goes in the link set (R508-3).
   - Name HEAD's 3 definer-link duplicates before the run. The unit must not exceed them.
   - Do not start a second destructor class until this one lands.
3. **The held letters that derive from CTCPhysicsBase.** engine/CTCPhysicsBase.h now has `FABLE_RETAIL_CTCPHYSICSBASE_VIRTUALS`
   (4d9a92e37c). With `FABLE_RETAIL_CTCBASE` defined beside it, above the first include (RHP14-4), the four HP14 rows landed by the same
   script.
   - Count the held letter rows in LETTERS.md (NF505 / NF506 / NF507 / NF508) whose class derives from CTCPhysicsBase. If there are
     fewer than five, write the list and leave them.
   - Otherwise generate them by script in 50-row batches, with the letter gates. Stay off 0x007232E0 (HP15).
4. **The vorbis_ftoi unit (F507-2, F508-4).** Retail has the body at 0x00C89BE0 and 0x00CA3B10, and an external name has one address. With
   os.h's MSVC branch (quoted in `rebuild/include/libvorbis/vorbis_ftoi.h`: `static __inline int vorbis_ftoi(double f)`), that decides
   `static`.
   - The unit: the four external definers (0x00CA3B10, 0x00C8BB20, 0x00C8BEE0, 0x00CA4570), 0x00C89BE0 (whose made-up self `_FtoL@8`
     becomes the static `vorbis_ftoi`) and F3's thin row (NF506's F3 batch).
   - Then R506-2's static branch: an admitted-list tracker rule (like einit_anchors.tsv) with its compare: rule alone 0, rule plus rows
     exactly F3, and a planted non-listed name stays split. Add the s_unit_check `extern "C" { }` read fix with a planted control.
   - Hand back the tracker rule as a patch under `tools/PATCHES/`; do not edit naming_status.py in the repo.

**Not yours:** 0x013CAA68, the MULTI_TARGET respells, 0x009A60D0 (needs a header-lane Reset body), 0x007498E0 (its GetDef stub: header
lane).

## Gates (each row)
- vland HEAD = new; objgate ALL_EQ with `.drectve` equal (an Option S unit: R503-1 / R500-3; a destructor unit: R507-2).
- r449d strict HEAD v new not worse; **pk_all `--leaf` on every strict-debt row's new object**: a leaf-referenced NEQ copy is a hold
  (R502-2), unless the new object is byte- and symbol-identical to HEAD's (RHP13-2).
- Leaf raw-equal; clang layout SAME (R484-1); name_gate like for like (R499-3b, R505-2 for derived renames).
- `??_7X` / `??_GX` definer sets with a planted control.
- **Definer link (RHP8-6):** 0 duplicates over HEAD, including every landed row whose `// Leaf:` line is a symbol the unit gains. State
  the planted copy's expected count before the run (R504-8), and make sure the plant is not vacuous.
- Callee spellings with reloc_identity.check, data references included: differential and absolute.
- **Table lines:** every reloc_bindings line a unit's rows witness, re-derived from the new object; a TABLE_CHANGES line for each one
  that no longer reproduces. A line whose witness is outside the run goes in HAND_TABLE_CHANGES.tsv, with its apply_table `--dry` result.
- **Census:** the old spelling may be scoped by type (R504-5). The new spelling's census is R508-2's (sources only, R508-1).
- **Hash-keyed lists:** `naming_status.row_sha1`; a row that already has a line gets a replacement, not a second line.
- A per-address tracker dry run per batch, catalog lines first, against a same-tree run without your change: 0 new splits; for every row
  that should close and does not, write why. State the expected moves.
- Every catalog name character-for-character in a PDB set, or registered best-evidence with its basis.
- Every T3 line naming a target in any column, matched by tag and address (R499-8); pull and restore (R505-1), or close it when the unit
  answers it.

## Hand-back
- land_scripted run dirs under `batches/<n>/`, each with rows.txt, `head/payload.json`, `orig/`, a `// Leaf:` line on every self row,
  and SELF_SYMBOLS.tsv.
- `tools/` (incl. `tools/PATCHES/`), `tracker/`, `LETTERS.md`, `DATUMS.md`, CATALOG.tsv, DESCRIPTIVE.tsv, DATUM_WITNESSES.tsv, NOTES.md,
  RULINGS_NEEDED.tsv, FOLLOWUPS.tsv, LOCKS.txt, T3_PULL.tsv.
- At most 50 rows per batch. No retail or donor byte dumps in any file, and no oracle.tsv.
- Hand back when items 1-4 are done or each has a written blocker, when the rest needs rulings, or when context is getting short.
  Write each item's result into NOTES.md as you finish it. Release your locks in the hand-back.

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
