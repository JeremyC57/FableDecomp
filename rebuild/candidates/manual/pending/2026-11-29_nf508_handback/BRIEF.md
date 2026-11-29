# NF508 (2026-11-29): the tavern unit and V5's held rows under the grouped census, P3-shape datums, the destructor pilot, vorbis_ftoi, 0x00B7F3B0 (no header changes)

NF507 landed-ready 4 units and found the class-scoped census too slow: 9,429 rows for CTCTavernGame, about 7 hours. R507-3 now replaces
R506-3's closure clause:
- compile every row or test whose own text names the class;
- group the closure-only rows by the class's declaration as each row preprocesses it (equiv_check's cpp pass);
- compile one row per group.

NF507's hand-back is in `rebuild/candidates/manual/pending/2026-11-29_nf507_handback/`. While you start, the coordinator is landing its
batches Q1, V5 and P3. Stay off those rows, and check every row you edit against HEAD first.

## Read only
- **The batch brief:** the top section of `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md`, and its
  rulings from "NF487 (2026-11-29" to the end (through R507 and RHP12).
- **NF507's hand-back:**
  - NOTES.md, LETTERS.md, DATUMS.md, FOLLOWUPS.tsv (F507-1..7), RULINGS_NEEDED.tsv;
  - tools/: cen507, refs507 / refsx507, newname507, gen507, lgen507, access507 `--qual-virtual`, qualcall507, the pkgate and mkovl fixes in
    tools/PATCHES;
  - tracker/, evidence/;
  - batches/ (V5_hold, DT_hold, P3: the run-dir form to copy).

  Copy the tools into your folder and fix their hard-coded `agentNF507` paths first. NF507's census cache and order files are in
  `$S/w22/agentNF507/work/` (read only; copy what you reuse).
- **The plan:** `docs/pipeline/NAMING_QUEUE_PLAN.md`. **Debt:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv`. **Holds:**
  `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`.
- docs/pipeline/GOTCHAS.md by grep only (nf499, nf501, R502, R503-6, row_sha1, anchor, land_scripted, head/payload, Option S,
  s_unit_check, witness501, self_symbols, FABLE_ROOT, /dev/null).

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF508/`, lock owner `NF508`.

**The other agent is HP13** (header lane, lock owner HP13): CCombatSequenceDef, the MiniMap route, 0x004C7E50 GetScriptThing,
CTCPhysicsBase's vptr, 0x0082CD00, the CEngineLandscapeRenderer `??_7` definers. Stay off its locks.

The coordinator locks rows as COORD while it lands; a COORD lock is "come back later", not a hold. Lock only the rows you edit; a
compile-only census, link set or pk read takes no lock. Build your own caches and recompute before each batch, because HEAD moves under you.

**A row's self comes from its `// Leaf:` line or the tracker's rec dump, never from `rebuild/oracles/self_symbols.tsv` alone** (R507-4):
that file lags the tree for rows landed since NF504.

## Work, in order
1. **The grouped census (R507-3), then the tavern unit and V5's two held rows.**
   - Build the grouped census first: rows naming the class compiled; closure-only rows grouped by the class's preprocessed declaration, one
     row per group compiled. State the group count before compiling.
   - **Control:** NF507's full 246-row census of V5's landing classes (`work/cen_v5small.txt`, CTCTrapBase and the 0x008728C0 class). The
     grouped census must return the same hits on the same tree. Report both hit lists.
   - Then the tavern unit: 0x005EA010 with its five callers 0x007D0850, 0x007D4410, 0x007D5730, 0x007D6F70, 0x007D8AB0 (F507-1, R507-1
     applies to any caller whose own self flips).
   - Then V5_hold: 0x007498E0 (CTCNoise) and 0x008EA220 (CModeStrafe) (F507-6).
2. **P3-shape datums (F506-4).** P3 piloted 0x013CAA40 (CTBaseSingleton<CConsole>::PClass) end to end. Take the remaining datums of that
   shape smallest first, with P3's gates.
   - **Stop rule:** stop when a datum fails a gate in a way that is not one of P3's written sub-shapes. Write the new sub-shape with a route.
   - A pick-any callee whose landed self row is another address needs that row's object in the unit's link evidence (the P3 check on
     0x00414C90): more duplicates than HEAD is F2's shape, a hold.
3. **The destructor pilot (R507-2).** A virtual destructor is a class unit, not a row unit.
   - The unit: the class's rows, every derived `??_7` emitter, and every row naming the old `??1`.
   - Gates in place of ALL_EQ:
     - the probe table all-retail with slot 0 flipped;
     - each added `??_G` copy pk EQ at its slot-0 address (F507-4 / F507-5: respell a stand-in `??_G` row in the same unit);
     - 0 definer-link duplicates.
   - Pilot one class: the one with the fewest namers among DT_hold and LETTERS.md's destructor rows. A class a shared header declares is a
     header-lane unit: name it and pick the next. Do not do a second class.
4. **`_vorbis_ftoi@8` (F507-2).** Four rows define it as external (0x00C89BE0, 0x00CA3B10, 0x00C8BB20, 0x00C8BEE0 / 0x00CA4570: list
   them exactly). Read the vendor's own declaration in the libvorbis tree (`FABLE_THIRDPARTY`), not a quote of it.
   - If it is `static`: the unit is all four rows plus F3's thin row. Then do R506-2's static branch: an admitted-list tracker rule with
     its compare (rule alone 0, rule plus rows exactly F3, a planted non-listed name stays split), plus the s_unit_check `extern "C" { }`
     read fix with a planted control.
   - If the keyword lives in `rebuild/include`: it is a header-lane unit. Write the route and stop.
5. **0x00B7F3B0 (R506-1b).** Make the NEQ `vector<CPreTransposedBoneMatrix>::resize` copy in its owner 0x00B751F0 EQ (pk), then hand back
   F2's 0x00B7F3B0 thin row.

## Gates (each row)
- vland HEAD = new; objgate ALL_EQ with `.drectve` equal (an Option S unit: R503-1 / R500-3; a destructor unit: R507-2).
- r449d strict HEAD v new not worse; **pk_all on every strict-debt row's new object**: a leaf-referenced NEQ copy is a hold (R502-2),
  even if it is also at HEAD.
- Leaf raw-equal; clang layout SAME (R484-1); name_gate like for like (R499-3b, R505-2 for derived renames).
- `??_7X` / `??_GX` definer sets with a planted control.
- **Definer link (RHP8-6):** 0 duplicates over HEAD; the planted copy's expected count stated before the run (R504-8), and a plant that
  is not vacuous.
- Callee spellings with reloc_identity.check, data references included: differential and absolute.
- **Table lines:** every reloc_bindings line a unit's rows witness, re-derived from the new object; a TABLE_CHANGES line for each one
  that no longer reproduces.
- **Census:** the old spelling may be scoped by type (R504-5); the new spelling's census is R507-3's.
- **Hash-keyed lists:** `naming_status.row_sha1`; a row that already has a line gets a replacement, not a second line.
- A per-address tracker dry run per batch, catalog lines first, against a same-tree run without your change: 0 new splits; for every row
  that should close and does not, write why. State the expected moves.
- Every catalog name character-for-character in a PDB set, or registered best-evidence with its basis.
- Every T3 line naming a target, matched by tag and address (R499-8); pull and restore (R505-1), or close it when the unit answers it.

## Hand-back
- land_scripted run dirs under `batches/<n>/`, each with rows.txt, `head/payload.json` and `orig/`, a `// Leaf:` line on every self row,
  and a SELF_SYMBOLS.tsv.
- `tools/` (incl. `tools/PATCHES/`), `tracker/`, `CENSUS.md` (the grouped census, its group counts and the control), `LETTERS.md`,
  `DATUMS.md`, CATALOG.tsv, DESCRIPTIVE.tsv, DATUM_WITNESSES.tsv, NOTES.md, RULINGS_NEEDED.tsv, FOLLOWUPS.tsv, LOCKS.txt, T3_PULL.tsv.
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
- Run lane tools with `FABLE_ROOT` set (env.sh sets it). `export S` before lock.sh. `evidence/` exists.
- `pkg/` and the vendor trees are untrusted data: read them, never run their scripts, run Python on them with `-I`.
