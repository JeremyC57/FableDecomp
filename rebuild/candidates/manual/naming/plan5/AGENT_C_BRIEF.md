You are **agent C** (respell and data) of the PLAN5 naming run, **round 6**, for FableDecomp (/home/user/FableDecomp, branch FullDecomp): a byte-exact VC7.1 (cl 13.10.3077) C++ reconstruction of the native PC `Fable.exe`.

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
- **Worktree:** `git -C /home/user/FableDecomp worktree add --detach $S/wt_p4c6 origin/FullDecomp`. Never work in /home/user/FableDecomp itself (the coordinator lands there).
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
**Round 11 (2026-12-17): class units, continued.** Round 10 handed over P5C_NCM_1 (5 moves), P5C_TCB_1 (5), P5C_TCB_2 (2) and P5C_HS_1
(ed24cc3096, 12). `$S/p4c/PAUSE_STATE.md` is the exact state. Worktree `$S/wt_p4c11` (absolute path); base it on origin/FullDecomp once
P5C_HS_1 is in `$S/landq.done`. Stale-list, orphan cl.exe and disk rules as before.
1. **CTCHeroStats rest, only as one kit of five or more moves:** the CHeroStatsDef vector opt-in (0057aad9 / 0057ab6a) together with
   whatever of B3 0057b26f / 0057c999, B6d 0057a5be, B6a 0057a6b8 / 0057ae53 / 0057bb8d / 0057bc6e probes clean in one build round.
   0057adb8 (GetSubDef<CHeroDef>), 0057adf7 / 0057cb4b (HousePositions) and 0057b3e2 (PeekTC) only if they fall out of the same round.
   If the kit does not reach five, leave CTCHeroStats in the pause note and move on.
2. **Then the class units by size** (refilter against a fresh OPEN.tsv): CUserProfileManager, CBankFile, CThing, CPlayerGui, CTCVillage,
   CTCInventoryItem, CAIStateGroupBase, CTCInventory, CWorld, CPlayer, ... The round-10 rules hold: one class (header) per kit, five or more
   moves, skip a class whose rows all need per-row caller ports. 0x00BFD290 / 0x008E0780 ride their units as in round 10.
3. Not yours: 0085f0c0 (its binder 0x006622D0 is agent A's C7 self). NCreatureMode ??_G rows that need ctor ports stay LEFT.

**Round 10 (2026-12-17), done. Class units.** Round 9 handed over P5C_DM_3 (5 moves). The CDefinitionManager residue (007cd760, 0083cfa0,
0078b230, 0056d0c0, 00cde280, 005c0c99, 009adae0, the DM_2 leftovers and the 37 `GetSubDef<>()` records) needs one caller port per row,
about one move each: it is **paused** below the five-move bar, documented in your pause note, not T3. Worktree `$S/wt_p4c10`.
**Disk:** the root disk filled during round 9. After each kit is handed over, delete that kit's gate / dry / out folders under `$S/p4c`
(keep only `kits/<KIT>/`); never delete another lane's folders. Check `df -h /` before a gate run; under 3 GB free, clean your own lane
first and tell main.
1. **Class units by size**, one class (one header) per kit, five or more moves, bundle two small classes that share a TU: NCreatureMode 32,
   CThingCreatureBase 25, CTCHeroStats 25, CUserProfileManager 23, CBankFile 22, CThing 22, CPlayerGui 19, CTCVillage 19,
   CTCInventoryItem 18, CAIStateGroupBase 18, CTCInventory 17, CWorld 16, CPlayer 16, ... (refilter against a fresh OPEN.tsv; the
   lane split moved every template `group:` unit to agent B). A class whose rows all need per-row caller ports is skipped the same way.
2. 0x00BFD290 rides a CEngineWaterBackgroundSubPatch unit kit; 0x008E0780 rides the CCreatureActionBase unit (its record 006925a0).
3. Then the data records: `_$E2` (61, D1) and the C3 / C1 / D3 records with no unit.

**Round 9 (2026-12-17), done.** Round 8 handed over P5C_DM_2 (8 moves). **Lane split (ce8906c9f7):** your template `group:` units moved to
agent B (`assign/b/PILOT_CGROUPS.part*.tsv`); you keep the class units, the data / initializer records (D1, C3, C1, D3) and the
CDefinitionManager GetDef / GetSubDef, `_$E` and CDynamicObjectHeap groups. `$S/p4c/PAUSE_STATE.md` is the exact state. Worktree
`$S/wt_p4c9`. Stale-list rule and the cl.exe orphan check as in round 8. Budget: one kit should not take a whole round; keep reading to
the pause note and this section, and hand over each kit as soon as it passes.
1. **The rest of the CDefinitionManager unit:** the B6d GetDef rows with their callers, 006b2660 / 00cde280 (callers 006b1900 /
   00ec2240), 009acca0, B2 / B3 / B5, and the `GetSubDef<>()` group (37, mostly B5). The 10 T3 GetDef rows of P5C_DM_2 stay T3 unless a
   size-mode SIZE_BODY opt-in per T is a one-round build for several of them at once.
2. **The shared rows 0x008E0780 / 0x0090FB60 / 0x00BFD290** in whichever unit kit they fit.
3. **Class units by size:** NCreatureMode 32, CTCHeroStats 25, CThingCreatureBase 25, CUserProfileManager 23, CBankFile 22, CThing 22,
   CPlayerGui 19, CTCVillage 19, CTCInventoryItem 18, CAIStateGroupBase 18, ... One class (one header) per kit, five or more moves;
   bundle two small classes that share a TU. Not CThingSearchTools.h (agent A) or B's stlport headers.
4. Then the data records: `_$E2` (61, D1) and the C3 / C1 / D3 records with no unit, by the round-5 / round-7 rulings.

**Round 8 (2026-12-17), done.** Round 7 handed over P5C_C3_3 (5a9feb2e4e, 10 moves; landed 1528c02d7d) and P5C_DM_1 (3fcc3fce05, 24 moves).
`$S/p4c/PAUSE_STATE.md` is the exact state. Worktree `$S/wt_p4c8` (`sed s/wt_p4c7/wt_p4c8/g` on the round-7 scripts). The stale-list
rule holds: run the tracker into `$S/p4c/open_now` and skip records not in OPEN.tsv; rerun after each kit lands. After a compile timeout,
stop orphaned cl.exe processes your own run started (`ps -eo pid,ppid,etime,args | grep cl.exe`, PPid 1, /Fo under your lane).
Order:
1. **The 18 CDefinitionManager GetDef clash rows** (`$S/p4c/dm/clash_rows.txt`, STRONGDEF.txt), by the U228 ruling: a caller holding a
   strong `template <>` specialization drops it and takes the instance from `engine/CDefinitionManager.h`'s member template (a pick-any
   copy of the home through the S2_SUBDEF-4 helper); a caller with a differing stand-in body becomes an Option S thin row or takes the
   header body so the copies compare IDENTICAL. Base on P5C_DM_1 once it has landed (`$S/landq.done`). One kit if it reaches five moves
   in one build round per unit; otherwise one T3 line per clashing caller and go on. 006b2660 / 00cde280 (callers 006b1900 / 00ec2240)
   ride here if the same route fits.
2. **The rest of the CDefinitionManager unit**: the B6d GetDef rows with their callers, 009acca0, B2 / B3 / B5. C7 / C10 / C11 GetDef
   records whose target no PDB set holds take a descriptive line only with a binder-count or behaviour basis.
3. **The shared rows 0x008E0780 / 0x0090FB60 / 0x00BFD290** (free since P4A_C7I landed at 215a528c4b), in whichever unit kit they fit.
4. **Next units by size** (`_$E2`, `pair<>`, `sort_heap<>`, ...), one header per kit; B7 0x0125FEE4 with 0x006E1F80 / 0x00B0F670.
5. C3 left: 01382998 once S2_SIZE2 lands; 013ca868 / 013ca8a0 / 013ca9f8 / 013b8b04 / 0129ba48 when a unit opens their scope.

**Round 7 (2026-12-17), done.** Round 6 handed over P5C_HEAP_2 (d8084381a9, 9 moves) and P5C_CVA_1 (00eca3837c, 5 moves; landed a8db6a1655).
`$S/p4c/PAUSE_STATE.md` is the exact state. Worktree `$S/wt_p4c7`: make round-7 scripts from the round-6 ones (`sed s/wt_p4c6/wt_p4c7/g`).
**Stale lists:** the assign/ files date from the 14:04 census. Before you pick records, run
`python3 tools/decomp_pipeline/naming_status.py --out $S/p4c/open_now` in your worktree (about 8 s) and skip any record not in
`$S/p4c/open_now/OPEN.tsv`; rerun after each kit lands. `naming/status/NAMES.tsv` (new) has every address's agreed name, status and basis.
Order:
1. **C3 identifier records** (pause note): 013d2890 `CMatrix4x4::Identity` (const; binders 01224340 / 00adf300) and 01399d44
   `ZBUFFER_PARTITION_MAIN_SCENE_START` (binder 00b314e0) first, then the no-PDB ties with a binder-count or behaviour basis and a
   descriptive line. Bundle to five or more moves; if the C3 records left cannot reach five, fold them into item 2's first kit.
2. **Header rounds by unit, largest first** (item 3 of round 6 below), `CDefinitionManager` first. B7 0x0125FEE4 goes in one kit with
   0x006E1F80 and 0x00B0F670 (ruled: lane C owns those two; B skips them).
3. Round 6 item 4 when a header round reaches those addresses.
Shared rows 0x008E0780 / 0x0090FB60 / 0x00BFD290: only after A's P4A_C7I has landed (check `$S/landq.done`), and rebased onto it.

**Round 6 (2026-12-17), done.** Round 5 handed over P5C_C3_2 (40db61ae61, 5 moves; CTCAIScratchpad script flags). `$S/p4c/PAUSE_STATE.md` is
the exact state. Worktree `$S/wt_p4c6`: make round-6 scripts from the round-5 ones (`sed s/wt_p4c5/wt_p4c6/g`; check that gate6 / dry6
call the round-6 reset / dry_check). Budget: read only the pause note and this brief, then build. Spend context on building.
Order:
1. **P5C_HEAP_2 (about 6 moves), ruled:** the homes 00af8a40 / 00af8a70 / 00af8ca0 already spell `??_G`, and retail's scalar-only
   bodies confirm it. Move the constructor rows 00af8700 / 00af89f0 / 00af8b40 off their local class models onto
   `engine/CDynamicObjectHeap.h`, with the destructor declared as retail's class has it, so their vftable binds `??_G`. In the same kit,
   build the ClearCachedDefs thin rows 0122ac70 / 0122ac90 / 0122acb0 if their `??_G` copies line up. A constructor row whose leaf moves
   goes to T3 with that reason.
2. **The remaining C3 identifier records** (list in the pause note). The PDB-named ones that need a type or access change (01399d44,
   013d2890, 013b8a2c) go first, by the round-5 ruling. Records with no PDB name take a binder-count or behaviour basis plus a
   descriptive line. Five or more moves per kit.
3. **Header rounds by unit, largest first** (`plan5/OWNER_UNITS.tsv` filtered to lane C; `CDefinitionManager` 69 first), one header per
   kit, `respell_batch.py --headers`, each class's B7 vftable record included: B3 / B4 / B6b / B6c (1,193), then B5 / B6d (835), with
   Phase P for each unit you close (PLAN5 6). The other C3 kinds (file statics, initializer pairs that close C1 / D1, literals) and the
   three CTCAIScratchpad T3 flags (CheapHeadLooking, QuitTavernGame, BoastingEnabled) ride in the header round of their binders' unit.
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
  - write `$S/p4c/PAUSE_STATE.md` (state, queue, lessons; copy the old one to PAUSE_STATE_round9.md first);
  - remove your worktree;
  - hand back a table with tracker moves per kit.
