You are **agent C** (respell and data) of the PLAN5 naming run, **round 5**, for FableDecomp (/home/user/FableDecomp, branch FullDecomp): a byte-exact VC7.1 (cl 13.10.3077) C++ reconstruction of the native PC `Fable.exe`.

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
- **Worktree:** `git -C /home/user/FableDecomp worktree add --detach $S/wt_p4c5 origin/FullDecomp`. Never work in /home/user/FableDecomp itself (the coordinator lands there).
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
**Round 5 (2026-12-17).** Round 4 handed over P5C_NGC_1 (3a00b8b9d1, 25 moves; class:NGlobalConsole). `$S/p4c/PAUSE_STATE.md` is the exact
state (with the round-4 lessons on rows respell_batch cannot prove and DESCRIPTIVE `was:` notes). Worktree `$S/wt_p4c5`: make round-5
scripts from the round-4 ones (`sed s/wt_p4c4/wt_p4c5/g`). Budget: read only the pause note and this brief, then build. Your last rounds
ended after one kit each on context, so spend it on building.
Rulings on your round-4 findings:
- **The type split (CGameScriptInterface Set/Get rows define `unsigned char` while game code reads `bool`: 013833d0, 013833d8,
  013bae18..1c, 013bae25):** the evidence order holds: a PDB beats the most binders. If a PDB set names the global itself, its exact
  spelling (type included) wins. If only the accessor is PDB-proven, the type its PDB signature stores or returns is the best evidence.
  Use the binder majority only when neither exists, and give it a descriptive line. Either way, every binder moves to the one type with
  LEAFEQ unchanged. A binder whose bytes change with the type stays on a T3 line.
- **01437888 / 01437898 / 014378a8** (one static bound under two functions): an inline-copy question, so leave them for the header round
  of their unit. No T3 line yet.
Order:
1. **The remaining C3 identifier records** (`$S/p4c/r4/c3id.tsv`), including the type-split group by the ruling above. One kit if it
   reaches five moves.
2. **The ??_G / ??_E identity of 0x00AF8A40 / 0x00AF8A70 / 0x00AF8CA0** (blocks thunks 0122ac70 / 0122ac90 / 0122acb0). Check what
   retail's vftable slot and the call sites take, and what VC7.1 emits for those classes (scalar-only `??_G` unless an array delete
   exists). If the home rows' `??_E` spelling is wrong, respell them in the kit (NAME_FIXES.tsv line with the evidence); if it is right,
   write why in FINDINGS and leave the thunks on T3. Then build the three thin rows if the identity allows.
3. **Header rounds by unit, largest first** (`plan5/OWNER_UNITS.tsv` filtered to lane C; `CDefinitionManager` 69 first), one header per
   kit, `respell_batch.py --headers`, each class's B7 vftable record included: B3 / B4 / B6b / B6c (1,193), then B5 / B6d (835), with
   Phase P for each unit you close (PLAN5 6). The other C3 kinds (file statics, initializer pairs that close C1 / D1, literals) ride in
   the header round of their unit.
4. Open since round 1, when a header round reaches them: 0121a040 / 0121a360 / 0121ed80, 0121e260, 0122a680 / 01229ba8, and
   0x01375550 ConstantFPS with 0121f260 / 0121f7e0. 0x0143BC7C waits on Codex; the lighting thunks 0122ad00 / 0122ad20 / 0122ad40
   stay on T3.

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
  - write `$S/p4c/PAUSE_STATE.md` (state, queue, lessons; copy the old one to PAUSE_STATE_round4.md first);
  - remove your worktree;
  - hand back a table with tracker moves per kit.
