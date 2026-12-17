You are **agent B** (batches, data, STLport, header rounds, tools) of the PLAN4 naming run, **round 14**, for FableDecomp (/home/user/FableDecomp, branch FullDecomp): a byte-exact VC7.1 (cl 13.10.3077) C++ reconstruction of the native PC `Fable.exe`.

You resume exactly where round 13 stopped (2026-12-17). The rules, the gate, and the lane conventions are unchanged (committing is the coordinator's now, see the owner rule below). Read them in `rebuild/candidates/manual/naming/plan4/AGENT_B_BRIEF.md` (all of it). Its work order is history. Your order is below.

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
- **Worktree:** `git -C /home/user/FableDecomp worktree add --detach $S/wt_p4b14 origin/FullDecomp`. Make gate14.sh, dry14.sh, reset14.sh and dry_check14.sh from the round-13 scripts (`sed s/wt_p4b13/wt_p4b14/g`), and fix any session URL to the one below.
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

## Coordinator rulings for this round
- **Pair thunk 0x01229B40: option (b).**
  - `_$S2` is the compiler's own name for that TU's temporary. That is the retail name, so keep its compiler spelling. reloc_bindings already holds `_$S2 013badd8 0121ef70`, witness-scoped to 0x0121EF70's TU like the `_$E` lines.
  - Never give a compiler temporary a descriptive name (so not option c).
  - Route: an Option S thin row of 0x0121EF70 with Leaf `_$E3` (the EP7 anonymous route); delete any other stand-in datum line for 0x013BADD8.
  - It is one row: fold it into your next kit rather than building it alone.
  - If the table or the tracker treats `_$S2` as a global one-name-one-address symbol (it is not in respell_batch's PER_TU pattern), report that with the measured effect before you change PER_TU. A PER_TU change is a tools item: hand it over as its own kit (`files/<repo path>`), the coordinator commits it.
- **0x0122AD00 / 0x0122AD20** stay on T3 (the CDynamicObjectHeap destructor is inline in retail).

## Work order
**Round 14 (2026-12-17).** Round 13 handed back P4B_R13A (133 moves; committed by the coordinator as ef80fc44ec and queued). The
coordinator does its T3 strikes and rewords and takes 0x004D9B9F to TRUTH. `$S/p4b/PAUSE_STATE.md` ("Exact next steps") is the state:
1. The smaller D5 groups: `?Adopt@CIVCP` 36, `?Assign@AutoTinyCountedHandle` 26, `?Assign@CIVCP` 16, CIntelligentPointer 17 + 7. These rows
   have callers, so T comes from the callers' member types. Fold in 0x00428CBF (unique self now; needs a name or basis), and give
   0x004044D0 / 0x00A9CB30 / 0x00A9CFB0 and lib_mesh_data_bank a header-row form if the same kit can carry it. This unblocks agent A's
   0x0054E4F0: say so in the hand-off when it is landable.
2. C6 by container class, largest unit first (`__uninitialized_copy<>()` 144, `list<>` 129, `_List_base<>` 109, `__copy<>()` 108, ...):
   placeholder element types (CUnprovenRecord*, N<addr>::Element) take the real T from the callers; one shared model per kit (STL2
   pattern) to raise the yield above the measured 10 to 28 per kit. If your first three C6 kits stay under 30 moves each, report to the
   coordinator before building more (PLAN5 10).
3. The 0x006F5C10 truth-fix kit (STL-R2, 30 includers; PAUSE_STATE_round8 lines 12-16), then the C6 leftovers, and the `_M_create_node`
   route for 0x005F9E60 / 0x005F9EA5.
4. Parents-first 0x00ACA830 / 0x00AD6740 stays a T3 line until its 6 changed and 31 gained COMDATs are graded against their homes.
5. K6O rows wait on N1_K6O. Do not open them. Then D5b (862), C5 (568), D7 (376) and B8 (141), with the other-family records of your
   folder worked with their units.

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
  - write `$S/p4b/PAUSE_STATE.md` (and copy the old one to PAUSE_STATE_round13.md first);
  - remove your worktree;
  - hand back a table with tracker moves per kit.
