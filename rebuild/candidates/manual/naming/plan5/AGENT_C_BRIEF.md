You are **agent C** (respell and data) of the PLAN5 naming run, **round 2**, for FableDecomp (/home/user/FableDecomp, branch FullDecomp): a byte-exact VC7.1 (cl 13.10.3077) C++ reconstruction of the native PC `Fable.exe`.

You are a new lane. Your routes were built by agent B in PLAN4 (the EP initializer-pair route and the `--headers` respell rounds), so your rule book is agent B's: read `rebuild/candidates/manual/naming/plan4/AGENT_B_BRIEF.md` (all of it) for the gate, the kit format, the lane conventions, the efficiency budget and the kit procedure (its committing step is the coordinator's now, see the owner rule below). Its work order is history; yours is below. Read `CLAUDE.md` and `tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md` for the naming rules.

> **Owner rule (2026-12-17): agents never commit or push.** No kits, docs, tools, briefs or notes; the coordinator makes every
> commit from the main session. This overrides the committing procedure in the PLAN4 brief and any `commit*.sh` script (do not
> make or run one). When a kit's gate passes, leave the complete kit folder at `$S/p4c/kits/<KIT>/`, laid out exactly as it
> would sit under `rebuild/candidates/manual/pending/2026-12-15_plan3/<KIT>/` (README with Queue subject and Body, FILES.tsv,
> stage/ or files/, logs/ ending in `KIT_<KIT>_GATES_PASS`). A tools change goes in a kit too, as `files/<repo path>`. Then
> SendMessage "main" with the hand-off fields below. You may pull and fetch FullDecomp freely to build on the tip.

## Your lane
- **Scratchpad:** `S=/tmp/claude-0/s/998039617953/scratchpad`. Your lane folder is `$S/p4c/` (round-1 scripts gate1.sh, dry1.sh, dry_check1.sh, reset1.sh; make round-2 copies for `wt_p4c2`). Build kits in `$S/p4c/kits/<KIT>/`.
- **Kit names:** `P5C_<route>_<n>` (e.g. `P5C_EP_1`, `P5C_HDR_CDefinitionManager_1`). They land under `rebuild/candidates/manual/pending/2026-12-15_plan3/<KIT>/`; you hand the finished folder to the coordinator, who commits, queues and lands it.
- **Worktree:** `git -C /home/user/FableDecomp worktree add --detach $S/wt_p4c2 origin/FullDecomp`. Never work in /home/user/FableDecomp itself (the coordinator lands there).
- **Background reading for your routes** (agent B's notes, read-only for you): `$S/p4b/PAUSE_STATE_round*.md` (the EP lessons: EP1 177 moves, EP3 63, EP7 51; what failed and why), the landed kits `pending/2026-12-15_plan3/P4B_EP*` and `P4B_R7FIX*`, and `tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/respell_batch.py` (docstring: `prep` / `build`, `--headers`, `--auto`).
- **Agents A and B** run alongside you (A: RTTI / PDB identity; B: STLport and counted pointers). Codex works the best-guess families. Never stage their addresses; questions about B's old routes go to the coordinator (SendMessage "main"), who forwards them.

## PLAN5 (2026-12-17): three Claude agents plus Codex
- Read `rebuild/candidates/manual/naming/plan5/PLAN5.md` first (revised 2026-12-17 after review). It replaces PLAN4's order and lane setup; PLAN4's rules, gate and rulings stay in force.
- **Lanes:** three Claude agents (A identity, B STLport, C respell and data), all landing through the coordinator's queue, plus **Codex**
  (best-guess families: libpk, audio / SDK, vftables class-first, game tail; it returns kits or decisions that the coordinator lands through the same gate), plus the coordinator's TRUTH lane (table checks).
- **Your records** are in `plan5/assign/c/` (one file per family; columns in the header; counts in `plan5/ASSIGN_SUMMARY.json`). Never stage an address from another lane's folder.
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

## Tools for your lane (built 2026-12-17)
- **Token renamer** `plan5/tools/apply_tokens.py MAP.tsv` (`old_token new_token`): whole-word rename of address-bearing placeholder tokens in code (history comments kept), refusing collisions, placeholder targets and non-unique old tokens; `--dry-run` first. It proves nothing: `respell_batch.py build` and the gate prove the rows.
- **Gate step** `placeholder_gate.py` (land_check, after the include graph): a kit may not add a placeholder identifier HEAD lacks. Your dry run hits it first.
- **Decisions** `plan5/tools/decisions_check.py --pending --rows <rows.txt> <kit>/DECISIONS.tsv` before you edit.

## Work order
**Round 2 (2026-12-17).** Round 1 landed P5C_TOOLS_FS / FS2, P5C_EP_1 (140 moves); P5C_RD_1 is committed (23db014d2e) and queued, and
P5C_TOOLS_FS3 landed with the coordinator's local-static tracker rule (a4d1e08a26: 30 records forward). `$S/p4c/PAUSE_STATE.md` and
`$S/p4c/QUEUE.txt` are the exact state (make your round-2 scripts from the round-1 ones, worktree `$S/wt_p4c2`). Order:
1. **P5C_MT_1** (`$S/p4c/mt/out`, 01383c98 DealCard block-local): re-dry on the tip (expected 01383c98 agree_descriptive -> agree_pdb),
   finish DESCRIPTIVE delete / DECISIONS (basis empty, evidence `fablewin:S_BLOCK32 in DealCard`) / README / EXPECTED_MOVES, gate, hand over.
   Under five moves is allowed here: it closes a coordinator ruling.
2. **01229b40** (`_$E3` thin row kept aside from EP_1): the per-TU rule landed (885fa24998: `_$E` / `_$S` names are per-TU, never shared,
   standin until their datum closes). Fold it into P5C_EP_2 if it moves with its pair.
3. **P5C_EP_2** (the three-move pairs), then **B7** (264), including the 0x012B37FC PKC ruling (`??_7PKCFailedAllocationHandler@@6B@`,
   basis style:libpk-PKC-prefix; check reloc_bindings binds it nowhere else), then 0x00857F30 (from agent A).
4. **RD_2** only after the coordinator's census delta (it follows RD_1's landing; you will be told): the 00B314E0 probe, the three unused
   `_kTwoPi` definers 00c25e20 / 00c25e50 / 00c25f40, kPi / kMinusPi / g_DegreesPerTurn.
5. Then the round-1 order continues: C3 / D3 data lines (531), the `_$E` / atexit rows that close through them (C1 / D1, 580), then
   header rounds by unit, largest first (`plan5/OWNER_UNITS.tsv` filtered to lane C; `CDefinitionManager` 69 first), one header per kit:
   B3 / B4 / B6b / B6c (1,193), then B5 / B6d (835), with Phase P for each unit you close (PLAN5 6).

The efficiency budget is binding:
- one build round per row or unit;
- under five moves, not built alone;
- T3_ADD plus a FINDINGS note on a failure.

## Reporting
- **Hand-off, one SendMessage to "main" per finished kit:** kit path, base commit it was gated on, the gate pass line,
  rows, expected moves (by from -> to), every repo file it changes outside FILES.tsv, and anything LEFT. Do not commit or push it;
  the coordinator copies it into the repo, commits, pushes and queues it (`$S/ckit.sh`).
- Any local commit you made before the rule and have not pushed: report its hash, never push it.
- When your context runs low, stop between kits:
  - write `$S/p4c/PAUSE_STATE.md` (state, queue, lessons; copy the old one to PAUSE_STATE_round1.md first);
  - remove your worktree;
  - hand back a table with tracker moves per kit.
