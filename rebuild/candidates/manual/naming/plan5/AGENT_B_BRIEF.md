You are **agent B** (batches, data, STLport, header rounds, tools) of the PLAN4 naming run, **round 20**, for FableDecomp (/home/user/FableDecomp, branch FullDecomp): a byte-exact VC7.1 (cl 13.10.3077) C++ reconstruction of the native PC `Fable.exe`.

You resume exactly where round 19 stopped (2026-12-17). The rules, the gate, and the lane conventions are unchanged (committing is the coordinator's now, see the owner rule below). Read them in `rebuild/candidates/manual/naming/plan4/AGENT_B_BRIEF.md` (the gate, kit-format and lane sections; ruling 6). Its work order is history. Your order is below.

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
- **Worktree:** `git -C /home/user/FableDecomp worktree add --detach $S/wt_p4b20 origin/FullDecomp`. Make gate20.sh, dry20.sh, reset20.sh and dry_check20.sh from the round-19 scripts (`sed s/wt_p4b19/wt_p4b20/g`), and fix any session URL to the one below.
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
**Round 24 (2026-12-17): template-group units, continued.** Round 23 handed over P4B_R23A (b40b0bfd8b, 5 moves) and P4B_R23B (8629f2786c,
5 moves). `$S/p4b/PAUSE_STATE.md` and `$S/p4b/r23/` are the exact state. Worktree `$S/wt_p4b24` (absolute path); base it on origin/FullDecomp
once P4B_R23B is in `$S/landq.done`. Stale-list, orphan cl.exe and disk rules as before.
1. **CIntelligentPointer<> leftovers:** probe B4 0x004A96F0 / 0x0050F380 and B5 0x00655145; bundle them into the next kit that reaches
   five moves. The five B3 copy ctors whose binders are Codex C11 `CRetailList` Buynode rows stay LEFT (FINDINGS line; a Codex
   decision first). The 22 B7 vftable data records and 0x01237F1C stay LEFT unless an existing data route covers them.
2. **Then the units largest first:** `NInventory::CTCInventoryBase` (33), `GFSerialiseMapBinaryOut<>()` (27), the `__pop_heap<>()` /
   `pair<>` sort TUs, `NGraphicAppearance::CTCGraphicAppearance` (16), `CCharString` (15), `FindMostRecentMessage<>()` (14), then the
   rest by size. Codex riders (binding only) go in the README and are copied into `plan5/codex/RIDERS.tsv` by main.

**Round 23 (2026-12-17), done.** Round 22 handed over P4B_R22A (landed 1498524be1, 8 moves), P4B_R22B
(3e2cea7568, 5 moves) and P4B_R22C (e288fbdb6f, 5 moves). `$S/p4b/PAUSE_STATE.md` and `$S/p4b/r22/` are the exact state. Worktree
`$S/wt_p4b23` (absolute path, `sed s/wt_p4b22/wt_p4b23/g`); base it on origin/FullDecomp after R22C has landed (`$S/landq.done`).
Stale-list rule, orphan cl.exe check and disk rule as before (delete your own gate/dry/out folders after each hand-off; under 3 GB
free, clean your own lane and tell main).
1. **Coordinator ruling, 0x004CBED0:** drop it again (LEFT, FINDINGS line). land_check does not get a gain-only EXPECTED_MOVES mode for one
   row. Build the small kit from your `r22/c/probe/` bodies: 0x00680750 with the Codex `_Push_heap` records 0x00680460 / 0x004CFD80 as
   listed riders (no Codex source changed; mark them riders in the README), plus 0x00A5A580 and 0x00A20750.
2. **Then the units largest first:** `CIntelligentPointer<>` (36), `NInventory::CTCInventoryBase` (33), `GFSerialiseMapBinaryOut<>()` (27),
   the `__pop_heap<>()` / `pair<>` sort TUs, `NGraphicAppearance::CTCGraphicAppearance` (16), `CCharString` (15),
   `FindMostRecentMessage<>()` (14), then the rest by size (`r22/scope.tsv`). The round-22 header rules, B-family-first order and
   one-failed-round skip rule hold.

**Round 22 (2026-12-17), done. Template-group units moved from lane C.** Round 21 handed over P4B_R21B (11 moves, landed 88c30542cf) and
P4B_R21D (8 moves). Lane B's own families are spent or closed: D5b and D7 placeholder-T instances stay documented stand-ins, C5's 359
folded variants stay open without a build, C6 stays paused. Lane C had 1,370 open records in template `group:` units; 1,288 of them
(every `group:` unit except the CDefinitionManager GetDef / GetSubDef, `_$E` initializer and CDynamicObjectHeap groups) are now yours:
`assign/b/PILOT_CGROUPS.part1.tsv` / `.part2.tsv` (same 16 columns; column `unit`). Lane C keeps its class units and data records.
Worktree `$S/wt_p4b22` (`sed s/wt_p4b21/wt_p4b22/g`). Stale-list rule as before (tracker into `$S/p4b/open_now`, skip what is not open).
After a compile timeout, stop orphaned cl.exe processes your own run started (PPid 1, /Fo under your lane).
1. **Units largest first:** `pair<>` 43, `sort_heap<>()` 39, `CIntelligentPointer<>` 38, `NInventory::CTCInventoryBase` 33,
   `GFSerialiseMapBinaryOut<>()` 27, `NGraphicAppearance::CTCGraphicAppearance` 16, `CCharString` 15, `FindMostRecentMessage<>()` 14,
   then the rest. One unit (one header or template family) per kit, five or more moves; bundle two small units that share a header.
   Your stlport / fable_containers headers are yours; an `engine/<Class>.h` opt-in is allowed under the standing grant (guarded, add-only,
   off by default, kit rows only) but not CDefinitionManager.h / CDynamicObjectHeap.h (lane C) or CThingSearchTools.h (lane A, round 23).
2. Per unit, the B-family rows (binder / self respells onto the PDB spelling) first; C6 / C5 / D5b rows of the unit only where the unit's
   PDB T evidence pins them (the D5b rules hold: never guess a T).
3. Skip a unit after one failed build round (T3_ADD plus a FINDINGS note).
Rulings standing from round 21: `_M_allocate_and_copy` stays open (no tie-break); `iter_swap` 0x006B8E70 keeps its swap identity unless
a second source names it iter_swap.

**Round 21 (2026-12-17), done.** Round 20 handed over P4B_R20A (landed 0e60746c94, 24 moves), P4B_R20B (a001167f11, 22 moves) and P4B_R20C
(091ee18f60, STL-R2 truth fix, 0 moves). D5b `~CCountedPointer<T>` is stopped: the ~520 placeholder dtors stay documented stand-ins.
`$S/p4b/PAUSE_STATE.md` is the exact state. Worktree `$S/wt_p4b21` (`sed s/wt_p4b20/wt_p4b21/g` on the round-20 scripts).
**Stale lists:** before you pick records, run `python3 tools/decomp_pipeline/naming_status.py --out $S/p4b/open_now` in your worktree
(about 8 s) and skip any record not in `$S/p4b/open_now/OPEN.tsv`; rerun after each kit lands. `naming/status/NAMES.tsv` has every
address's agreed name, status and basis.
1. **`_M_create_node` route, 0x005F9E60 / 0x005F9EA5.** `stlport/fable_map.h` and `fable_containers.h` are your lane's headers; a header
   kit there is yours (guarded, add-only, off by default; step 4b over every includer). Base it on P4B_R20C once it has landed
   (`$S/landq.done`), because R20C selects a fable_map.h body. If the route needs a header outside your lane, ask main first.
2. **AddRef opt-in follow-on:** rows 0x006B0780 / 0x00780D20 / 0x007A0630. Bundle with item 1 if together they reach five moves.
3. **Then C5 (568), D7 (376), B8 (141), largest proven-T group first.** Before building, scope each with one generator, as you did for
   D5b, and report the per-kind yield. Stop a route below 5 moves a kit. The rules from the D5b ruling apply: count-equal single and
   pinned rows are proven (one PDB is enough); k-in-k placement guesses take a placement_guesses line that cites the module-order check;
   a single-T count-equal name must pass 6b (the 0x007E7130 lesson); never guess a T no source ties to an address.
4. The ~90 non-dtor `CCountedPointer` members and the other D5b groups only if a quick scope shows a pinned route.
Not yours: 0x006E1F80 / 0x00B0F670 (agent C), RESERVED rows (Codex).

**Round 20 (2026-12-17), done.** Round 19 handed over P4B_R18C (aa72e2ece2, 5 moves) and P4B_R19A (69c788502b, 6 moves). C6 yields 5 to 15 moves
a kit, so it is paused: no new C6 T groups. `$S/p4b/PAUSE_STATE.md` and `$S/p4b/r19/` are the exact state. Worktree `$S/wt_p4b20`: make
the round-20 scripts from the round-19 ones (`sed s/wt_p4b19/wt_p4b20/g`). Budget: read only the pause note and this brief, then build.
1. **D5b `CCountedPointer<>` identify_template_argument (660 of 862 records; `assign/b/D5b_template_placeholder_arg.part*.tsv`):** each
   `CUnprovenPointee_<addr>` placeholder takes its real T.
   - Scope how T is proven: the caller's member type (the owning class's field in `ghidra_out/struct_layouts_egor.tsv` / the PDB), the
     PDB function list for that class, or a call from a row whose class is agree_pdb.
   - Identical-COMDAT folding: where one retail body serves several T, the name follows the PDB or the caller evidence for that address;
     if two T are equally supported, use a placement_guesses line or leave it LEFT.
   - One generator, then a pilot of 15 or more rows; report the pilot's yield before scaling.
2. Then scale D5b by T evidence kind, 15 or more moves per kit. The other D5b groups (`_Rb_tree<>` 104, `swap<>()` 15, `vector<>` 12,
   `CIVCountedPointer<>` 12) follow on the same generator where it fits.
3. Then the 0x006F5C10 truth-fix kit (STL-R2), the `_M_create_node` route for 0x005F9E60 / 0x005F9EA5, and the AddRef opt-in follow-on
   (rows 0x006B0780 / 0x00780D20 / 0x007A0630). 0x00ACA830 / 0x00AD6740 stays T3. K6O waits on N1_K6O. Then C5 (568), D7 (376), B8 (141).
   The C6 rows already probed byte-equal ride in D5b kits when they fit. 0x006E1F80 / 0x00B0F670 wait for a joint kit with agent C.
   Later kits that retire a generated stand-in name need the RESIDUAL_OK line for the "Was the generated stand-in" comments.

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
  - write `$S/p4b/PAUSE_STATE.md` (and copy the old one to PAUSE_STATE_round21.md first);
  - remove your worktree;
  - hand back a table with tracker moves per kit.
