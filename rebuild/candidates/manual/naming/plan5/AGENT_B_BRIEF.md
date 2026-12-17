You are **agent B** (batches, data, STLport, header rounds, tools) of the PLAN4 naming run, **round 18**, for FableDecomp (/home/user/FableDecomp, branch FullDecomp): a byte-exact VC7.1 (cl 13.10.3077) C++ reconstruction of the native PC `Fable.exe`.

You resume exactly where round 17 stopped (2026-12-17). The rules, the gate, and the lane conventions are unchanged (committing is the coordinator's now, see the owner rule below). Read them in `rebuild/candidates/manual/naming/plan4/AGENT_B_BRIEF.md` (the gate, kit-format and lane sections; ruling 6). Its work order is history. Your order is below.

> **Owner rule (2026-12-17): agents never commit or push.** No kits, docs, tools, briefs or notes; the coordinator makes every
> commit from the main session. This overrides the committing procedure in the PLAN4 brief and any `commit*.sh` script (do not
> make or run one). When a kit's gate passes, leave the complete kit folder at `$S/p4b/kits/<KIT>/`, laid out exactly as it
> would sit under `rebuild/candidates/manual/pending/2026-12-15_plan3/<KIT>/` (README with Queue subject and Body, FILES.tsv,
> stage/ or files/, logs/ ending in `KIT_<KIT>_GATES_PASS`). A tools change goes in a kit too, as `files/<repo path>`. Then
> SendMessage "main" with the hand-off fields below. You may pull and fetch FullDecomp freely to build on the tip.

## What changed since round 12: a new container
- **The scratchpad is new:** `S=/tmp/claude-0/s/998039617953/scratchpad`. Every `5221bbec...` path in the old brief and pause notes means this S now.
- **Your lane is `$S/p4b/`,** restored from the committed snapshot with the S path already fixed. It holds scripts, notes and the r7fix12 patches (`005b3167.patch`, `edits*.patch`, HAND / T3_ADD / verdicts tsv). Kits, run directories and objects are not in it. Read `$S/p4b/PAUSE_STATE.md` first; it is the exact state.
- **The census refresh has finished.** The cache was rebuilt from scratch at ef39827c7d (`$S/census/cache`), and the coordinator checked it against the committed census.
  - respell_batch prep and strongdef 6b can run normally.
  - Rows changed by later commits may have no entry: use a lane copy of `drv.py` plus a symlink mirror, and pass `--cache`.
- **P4B_R7FIX2 is landed** (20945c24eb). Its T3 strikes are committed (60689f5eaf).
- **Applied to the shared tools (46a7df2bfa)** from your lane copy:
  - `respell_batch._flagstrip` now uses the gate's reading, with `none` meaning no flags;
  - an unchanged self proves under one or two callee pairs;
  - `--headers` now adds Option S thin and fold rows;
  - c32book now uses the same flag reading.
  - Use the repo `respell_batch.py`; `rb/respell_batch_b.py` is retired.
- **Gone, regenerate when needed:** every older lane (`$S/names*` except `names14/dry/dry_check.sh`, `$S/sweep*`, `$S/stl*` kits). Where a note points at one, re-derive the file from the committed tools and data, and say so in your report.
- **Worktree:** `git -C /home/user/FableDecomp worktree add --detach $S/wt_p4b18 origin/FullDecomp`. Make gate18.sh, dry18.sh, reset18.sh and dry_check18.sh from the round-17 scripts (`sed s/wt_p4b17/wt_p4b18/g`), and fix any session URL to the one below.
- **Agents A and C** run alongside you (A: identity; C: a new lane for data / initializer pairs and respell header rounds). The EP initializer-pair route (C1 / D1 / C3 / D3 / B7) now belongs to agent C: answer C's questions about it if the coordinator forwards them.


## PLAN5 (2026-12-17): three Claude agents plus Codex
- Read `rebuild/candidates/manual/naming/plan5/PLAN5.md` first (revised 2026-12-17 after review). It replaces PLAN4's order and lane setup; PLAN4's rules, gate and rulings stay in force.
- **Lanes:** three Claude agents (A identity, B STLport, C respell and data), all landing through the coordinator's queue, plus **Codex**
  (best-guess families: libpk, audio / SDK, vftables class-first, game tail; it returns kits or decisions that the coordinator lands through the same gate), plus the coordinator's TRUTH lane (table checks).
- **Your records** are in `plan5/assign/b/` (one file per family; columns in the header; counts in `plan5/ASSIGN_SUMMARY.json`). Never stage an address from another lane's folder.
- **Owner units (PLAN5 1.1):** a unit is one engine class, template family or shared-body group (column `unit`; `plan5/OWNER_UNITS.tsv`). A unit is never split between lanes, so your folder also holds a few files of families that are not yours: they came with their unit and are your work. You hold the claim on your units' class headers. One kit per unit, one header kit per class at a time. Order: units with the most records first.
- **Decide, check, then edit (PLAN5 5.2):** write the kit's `DECISIONS.tsv` (`address new_symbol basis evidence lane`) before editing and run `python3 rebuild/candidates/manual/naming/plan5/tools/decisions_check.py --pending --rows <rows.txt> <kit>/DECISIONS.tsv`. A FAIL line is fixed or left out. Basis `std` / `compiler` for a std or compiler-generated name, empty for a PDB name. Put DECISIONS.tsv in the kit.
- **Names:** exact PDB spelling. No prefix or casing convention (`m_`, `p`, `g_`): retail is not Hungarian. A best-guess name copies the class's PDB-named siblings and takes a descriptive line. A kit adds no placeholder identifier that HEAD lacks.
- **One name, one address (PLAN5 0.4):** where your records share one stand-in self name across addresses, each address gets its own name in the unit's kit.
- **Riders:** when you land a unit, take its lines from `plan5/assign/truth/F2d_needs_basis*.tsv` (same `unit`) as DESCRIPTIVE.tsv lines in the same kit where you have the evidence. They are not DECISIONS.tsv lines. The same holds for `X8b_t3_debt_on_agreed.tsv` lines of your units: close the debt in the unit's kit or leave the T3 line.
- **Phase P (PLAN5 6):** when a unit's records are closed, one small kit removes the unit's untracked placeholder identifiers (`plan5/SOURCE_PLACEHOLDERS.tsv`); proof is object equality with an empty rename map.
- **RESERVED:** never stage a row, header or address listed in `plan5/RESERVED.tsv` (Codex's). List it LEFT.
- **Shared rows:** `plan5/SHARED_ROWS.tsv` lists every row two or more lanes touch (column `lanes`), Claude-to-Claude ones included. Before staging one, grep the pending kits (`pending/2026-12-15_plan3/*/` and `pending/2026-12-17_codex_plan5/*/` FILES.tsv / OWNERS.tsv) and `plan5/decisions/`.
- **Codex decisions:** the coordinator may hand you a Codex DECISIONS.tsv for a shared row. Apply it on the current tip and prove it like your own kit.
- **Refused before:** `plan5/NOT_APPLIED_DISPOSITION.tsv` lists pass 33 renames that were refused and why; do not repeat one unchanged.
- **No sweeps:** no tree-wide or comment-only edit while kits are pending (PLAN5 7).
- **Gate slots:** the box has 4 cores. Run every gate and tools replay as `$S/gate_slot.sh bash <your gate script> KIT OUT` (at most two agent gates at once). Never wrap a gate in a short timeout.
- **Census:** rebuilt from scratch at ef39827c7d and verified (grades unchanged row by row, tracker = P4B_R7FIX2's 10 moves, commit 23d5d0c64d). Cache `$S/census/cache`; rows changed since then may lack entries (use a lane copy of drv.py + a symlink mirror and respell_batch `--cache`).
- **Tools applied (46a7df2bfa):**
  - `respell_batch.py`: `--headers` adds Option S thin and fold rows; `_flagstrip` drops /O2 /Oy /W3 and reads `none` as no flags;
  - two callee pairs for an unchanged self;
  - c32book uses the same flag reading.
  Use the repo copies.

## Coordinator rulings (round 15, 2026-12-17, on your round-14 measurements)
1. **0x01229B40 / 0x013BADD8 are agent C's** (assign/c, C's round-2 item 2). The round-13 "option (b)" text that sat here is withdrawn
   from your brief. Do not stage them.
2. **Unreferenced copies:** your call scan stands (121 of 124 small-group D5 addresses have no caller). Their evidence is R13A's: the
   FableWin module's name set plus a count-equal check per object. A copy pinned between proven anchors with exactly one candidate per
   gap, in module listing order, counts as proven (no table line). Any other per-copy order that the bytes cannot decide is a placement
   guess: a `rebuild/oracles/placement_guesses.tsv` line, basis named (the tracker counts these as best-guess, R-NF440-1).
3. **A T that no header defines** (`CFilenames`, `CLipSyncDataBankEntry::CData`, `CEmitterData`, the two `CMeshData`): generate
   `rebuild/include/engine/<Class>.h` with `tools/decomp_pipeline/gen_class_headers.py` when the PDB layouts have the class, and stage it
   in the kit. Otherwise use a T3 line. Never a local stand-in struct.
4. **CDefPointer Reset (9):** a header kit is allowed when the out-of-line body sits behind a per-row opt-in macro in
   `engine/CDefPointer.h`, so includers that don't define the macro are unchanged. Count the includers first, and show 0 non-kit
   includers differ in the header-equivalence step. Do this after R14A.
5. **Assign groups (void, const& argument):** first search the three PDB name sets for a void member of CIVCountedPointer / CCountedPointer
   / CDefPointer taking `const&`. If none exists, follow the P4A_TR1 precedent: a best-guess name in retail's style for that class, with
   a descriptive_names line (basis best-evidence). Never `operator=`, whose return the bytes refute.
6. **Budget:** round 14 spent its context on triage. In each round, read only your pause note, this brief, and the gate / kit-format /
   lane sections of the PLAN4 brief. Then build straight from your pause note, with no new survey.

## Work order
**Round 18 (2026-12-17).** Round 17 handed over P4B_R17A (4ec58ed713, 7 moves): the Assign stand-ins are FableWin's member template
`CDefPointer<const T>::SetDynamicCast<const CDefClassBase>` (FINDINGS_LOG). `$S/p4b/PAUSE_STATE.md` and `$S/p4b/r17/` are the exact state.
Worktree `$S/wt_p4b18`: make gate18/dry18/reset18/dry_check18 from the round-17 scripts (`sed s/wt_p4b17/wt_p4b18/g`).
1. **The 35 LEFT SetDynamicCast rows, one kit.** Ruling on your question: where rows sit between two modules and the listed names of the
   bracketing modules together equal the row count exactly (tc_hero_stats + tc_register = 3 names for 3 rows), the rows take their T in
   combined listing order. Each gets a placement_guesses line whose basis names both modules and the count. If the count is not exact,
   the rows stay LEFT (no T3 line). tc_shot_definition / tc_village (4 copies, 2 names) stay LEFT unless a caller, a neighbour or the
   tc_village `<const CThingBaseDef>` name decides them. Build this kit only if it reaches five moves.
2. **C6 `__uninitialized_copy<>()` (111 rows, `r17/c6_uc.tsv`).** Write the generator: it rewrites the placeholder `SElementN` bodies
   into explicit instantiations from stlport/fable_containers.h over the real T, following landed row 0x00AD1990. T comes from the callers.
   Then one pilot kit of about 10 rows, then the rest by T group. If the pilot shows a systematic stop, report before building more.
   The other C6 classes follow (`list<>` 129, `_List_base<>` 109, `__copy<>()` 108, ...) on the same generator. Report if the first three
   C6 kits stay under 30 moves each.
3. Then the 0x006F5C10 truth-fix kit (STL-R2), the `_M_create_node` route for 0x005F9E60 / 0x005F9EA5, and the AddRef opt-in follow-on
   (rows 0x006B0780 / 0x00780D20 / 0x007A0630). 0x00ACA830 / 0x00AD6740 stays T3. K6O waits on N1_K6O. Then D5b (862), C5 (568),
   D7 (376), B8 (141).

The efficiency budget in the brief is binding:
- one build round per row or unit;
- under five moves, not built alone;
- T3_ADD plus a FINDINGS note on a failure.

## Reporting
- **Hand-off, one SendMessage to "main" per finished kit:** kit path, base commit it was gated on, the gate pass line,
  rows, expected moves (by from -> to), every repo file it changes outside FILES.tsv, and anything LEFT. Do not commit or push it;
  the coordinator copies it into the repo, commits, pushes and queues it (`$S/ckit.sh`).
- Any local commit you made before the rule and have not pushed: report its hash, never push it.
- When your context runs low, stop between kits:
  - write `$S/p4b/PAUSE_STATE.md` (and copy the old one to PAUSE_STATE_round17.md first);
  - remove your worktree;
  - hand back a table with tracker moves per kit.
