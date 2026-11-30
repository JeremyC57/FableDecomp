# NF528 (2026-11-30): 0x004784E4, the NF526-1 harness probe, then HP30's 161 opt-in pairs by macro (PLAN2 package P1)

You replace NF526, which has finished. **NF527 is the other naming agent**, working PLAN2 P2: the port_onto_header candidates, by header.
**If a row is in both your sets, you keep it** (NF527's brief says the same). Check NF527's LOCKS.txt
(`.../w22/agentNF527/LOCKS.txt`) before you lock anything.

**Rules:** read `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md` (one page) and follow it. **Every row
takes the full gates (R521-2).** The plan is `rebuild/candidates/manual/naming/plan2/PLAN.md`; you are its package P1.

**HEAD is 3bcc8fb6b4 or later.** Never run git, even read-only. The coordinator is landing NF526's A1 (0x0046EF6B, 0x0046F483,
0x0046F760, 0x00477943, 0x00478512) and A3 (0x004431C0, 0x00443BD0, 0x00443C10). You will get a "HEAD moved" message. Those 8 rows are
not yours.

**Input:** NF526's folder, `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF526/`.
- NOTES.md, ITEM1_YIELD.tsv, RULINGS_NEEDED.tsv, FOLLOWUPS.tsv, HOLDS.tsv, `tools/`, and `batches/A1` (the `??_G` harness form).
- HP30's screen: `.../r29/HEADER_LANE_SCREEN_hp30.tsv`. HP30's folder is `.../w22/agentHP30/` (tools/hl_screen.py, NOTES.md).
- Copy anything you need into your own folder. Do not edit theirs.

## Item 1: 0x004784E4, first
- 0x00478512's new object (NF526 A1, landing now) binds `?Transfer@CAppearanceModifierScalingDef@@UAEXAAVCPersistContext@@@Z` to
  0x004784E4, whose self is a stand-in. That name is in Ego_r and FableWin.
- Respell 0x004784E4's self to it, with the full gates. The line for that pair lands with this respell, not before (NF526-3, RHP25-5),
  so put it in your TABLE_CHANGES as an add witnessed by 0x00478512 (a HAND line, since the witness is outside your run).
- Wait for the "HEAD moved" message before you grade.

## Item 2: the NF526-1 probe (15 `no_vftable_emission` rows in NF526's ITEM1_YIELD.tsv)
- These classes have only an out-of-line user-declared constructor, so `delete new T` cannot be written. The `p->T::~T()` harness
  emits no `??_7` / `??_G`, because VC7.1 drops the vfptr store.
- **Ruling NF526-1:** the implicit copy constructor (for example `new T(*p)` in the anonymous-namespace harness) is allowed only if:
  - the leaf stays raw-equal;
  - every gained copy reads `leafref n` / `reach n`, or EQ (R524-1);
  - the definer link adds 0;
  - the harness never defines a constructor the header only declares.
- **Probe one row with VC7.1 first.** If it fails, or the class is not copyable, those rows wait for their constructor row's port
  (PLAN2 P7): list them in FOLLOWUPS and move on.

## Item 3: HP30's 161 opt-in pairs, by macro (RHP30-3)
- **Selector:** HEADER_LANE_SCREEN_hp30.tsv, `declared` = `opt-in`. Group by `opt_in_macro_kind` and the macro set in `evidence`,
  largest groups first (FABLE_RETAIL_CTCBASE about 23, FABLE_RETAIL_DEF_CLASS_BASE about 21).
- **One VC7.1 probe per macro before you batch the group.** A base-class macro switches the whole base branch for the TU. HP30's
  screen was clang, so the VC7.1 probe decides. Compare the signature with the PDB spelling first.
- Batches of 30 to 50 rows. **Stop rule:** a full batch that yields fewer than 15 ported rows stops the recipe. Write the reasons in
  NOTES.md.
- **Write `MACRO_YIELD.tsv`:** macro, pairs, probed, gated, held, and the reason for each miss. PLAN2's P1 estimate is unmeasured, so
  this table is the measurement.

## Not yours
- **The 14 `abstract_on_screen_config` rows** in NF526's ITEM1_YIELD.tsv.
- **NF526's holds:** 0x004E0D62, 0x009AC870, 0x0087FEA0.
- **The false pair 0x00834CC0.**
- **0x00454F7C** and anything else in `rebuild/candidates/manual/naming/HEADER_QUEUE.tsv`.
- **The 3 `leaf_differs` rows** in ITEM1_YIELD.tsv. List them in FOLLOWUPS with what the header lacks.
- **NF527's rows:** NF525's PORT_SCREEN candidates, 0x004B6AA0, 0x009A6B70, 0x0043B570, the 8 `??_E` rows, 0x0069B790, 0x008571A0,
  and the namespace rows 0x0056E3E0, 0x0069DF50, 0x007650D0.
- Never edit rebuild/include. A row that needs a header change goes to FOLLOWUPS with the change.

## Rulings in force
- **R524-1:** a gained pick-any copy reading `leafref n, reach n` may land; a `reach y` copy must read EQ.
- **R525-1:** a NEQ pick-any copy in a landed row your run does not edit is debt, not a hold.
- **R525-2:** never make a symbol two-target; multi-target 21 must stay 21.
- **R522-6 / R522-8:** the old-spelling census. A spelling another landed object still emits is rewitnessed in HAND, never deleted.
- **NF526-2:** a test that no longer links must change with its row. Model a replaced test on HP29's landed harness rows' tests.

## Hand-back shape
- Units come from the UND sets: a `??_G` and the `??1` it calls share one unit value.
- RESULTS.tsv has one header line.
- Lines witnessed outside the run go in HAND_TABLE_CHANGES.tsv.
- Catalog relabels go in CATALOG.tsv, applied in your tracker overlay **before** the tracker run. Use the label form of HP29's landed
  `??_G` rows.
- Write `EXPECTED_MOVES.tsv` (address, from, to) from your tracker run.
- Run name_gate on every row.

## Setup
- **Folder:** `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF528/`.
- **Locks:** lock owner `NF528`. Lock only the rows you edit, and list them in LOCKS.txt.
- **Slot reader:** `/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/witness501s.py`. Set `RV_A` to a work
  dir in your folder.
- Write only in your own folder, including redirects. NF527 is compiling on this machine, so run one heavy job at a time.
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
