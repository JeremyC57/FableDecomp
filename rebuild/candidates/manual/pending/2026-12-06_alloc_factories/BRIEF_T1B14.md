# Agent T1B14 (2026-12-08): tier 1b triage with the c2 inline oracle (compile order or not), then land what plain C++ reaches

You replace agent T1B13. It landed nothing. With account B's c2 hook plus a force (`pending/2026-12-08_t1b13_held/binl/`, binlf.py + hostf.py),
it proved 0x00D0FE80 is compile-order residue: forcing the movie-base dtor onto c2's budget path makes the plain form byte-identical to retail
(R-T1B13-1, `pending/2026-12-08_t1b13_objmode`). 0x00D109F0 is the same, plus a frame residue. Read both READMEs, and
`pending/2026-12-08_t1b13_held/README.md` (0x00D767F0, 0x00D27D20, and the hook's gotchas).

The 10 still unlanded rows are listed in `T1B14_ROWS.tsv` in this folder. Queue line: `PRIORITY t1b14`.

**Goal: classify each row, then land what can land.** Object mode (EXTRA_RULES 2026-11-24) needs a proven list of compile-order rows. Every row
you classify is useful even if nothing lands.

**For each row, in this order:**
1. 0x00D27D20, then 0x00E8D2D0, then 0x00D767F0. Then the seven T1B3-held rows, cheapest first: 0x0052AD00, 0x00E200B0, 0x00EEA240, 0x0062D190,
   0x0062CBB0, 0x00986830, 0x00985A60 (records in `pending/2026-12-08_t1b3_held`).
2. Start from the best plain draft on record and read its call-site residue (which callees retail calls v expands).
3. Run the binl oracle. Trace first, then force the callees whose sites differ onto the budget path, singly and in mixed per-site sets (T1B13
   only tried all-or-nothing on 0x00D27D20 / 0x00D767F0). At most about 4 oracle compiles per row.
   - **The plain form reaches retail under a force:** the row is compile-order residue. Record the hook evidence and the forced set, and HOLD
     it for object mode. **Never land a row device that emulates the forced split** (`do { } while (0)` rounds, scaffolding helpers): that is
     R-T1B13-1.
   - **No force reaches retail, and the call sites already match:** the residue is the frame / slot ranking or the source. Try plain C++ shapes
     (BRIEF_T1B8 / T1B10 "try first" list); land a row that matches.
   - **Undecided after the budget:** record what you measured and move on.
4. Write one line per row in `CLASSIFY.tsv` (address, class: compile_order / frame / source / undecided, evidence path, forced set).

The c2 hook is an oracle, never a build. FABLE_FORCEINLINE callees cannot be forced (accepted before the hook point).

**Owner (2026-12-08):** account B (branch `FullDecomp-B`) works the remaining `UNMATCHED_ROWS.tsv` rows. **Never touch an address that is
in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`.** None of your rows is. If a fix would need such an address, hold the row and record it in
RULINGS_NEEDED.tsv.

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentT1B14; W=$S/w23/wt_T1B2; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- `$W` is at the commit named in the coordinator's spawn message. It is yours alone but read-only: never write, build or run any git command inside it; run Python with `-B`;
  put every work directory under `$A`. Its manifest carries the unlanded tier-1b rows as an uncommitted local addition: leave it.
  - If this brief or a record it names is newer than `$W`, read it from the main checkout `/home/user/FableDecomp`, which is also read-only for you.
- Agent NFB13 runs at the same time in `$S/w23/wt_BEH69` / `$S/w23/agentNFB13`: do not touch either.
- T1B1..T1B13's workspaces (`$S/w23/agentT1B1/` .. `$S/w23/agentT1B13/`) stay on disk. You may only read them:
  - T1B10's `t2/` has vrun.sh, tryr.sh and sites.sh (fixed to clear stale scratch files).
  - T1B10's `src/` has the drafts.
  - T1B7's `b3p/emit/` and `t2/pkproof.sh` have the symeq / pick-any proof kit.
- **Disk is tight** (about 2 GB free machine-wide). Delete each grade directory once its batch is recorded; never copy the worktree.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_T1B1.md`, `BRIEF_T1B7.md`, `BRIEF_T1B9.md`, `BRIEF_T1B10.md`, `BRIEF_T1B11.md`, `BRIEF_T1B12.md`, `BRIEF_T1B13.md` (method, grade command, hand-back) and `README.md`.
2. `pending/2026-12-08_t1b13_held/`, `pending/2026-12-08_t1b13_objmode/`, `pending/2026-12-08_t1b12_held/`, `pending/2026-12-08_t1b11_held/` and `pending/2026-12-08_t1b10_held/` (README, NOTES.md, HELD.tsv,
   drafts), and the T1B9..T1B12 landing records (`batches/2026-12-08_landing_t1b{9,10,11,12}_*`).
3. `tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md`: AUTH30, 2026-11-21, 2026-11-24 and the owner's inline-budget
   decision of 2026-11-08.
4. The newest lines of `docs/pipeline/GOTCHAS.md`.

## Rules
- Everything in BRIEF_T1B1's "Rules" applies:
  - byte purity;
  - shared headers with add-only opt-ins (hdrcheck2 `=same` for every existing macro; a ppid proof per header);
  - exact PDB names (a name from one PDB set is used as proven, and noted as such);
  - strict headers + strict leaf;
  - inferred statements go in DEBT.tsv.
- **Try first (T1B8 / T1B10):**
  - the generated-script FOR form `if (false) {} else for (...)`, on each loop separately;
  - the declaration order of loop counters before by-value script-thing locals;
  - `reinterpret_cast<const CScriptThing&>(x).IsAlive()` for a by-value local whose virtual retail calls through the vptr.
- **Inline devices (R-T1B7-1):** scoped `#pragma inline_depth` regions are allowed under the owner's inline-budget decision, with these limits:
  - only after plain C++ shapes fail, and the failed shapes are logged;
  - each region is scoped to the affected code;
  - the row carries an `// Inline-budget:` marker naming the callee and the sites.
- **Pick-any copies:** a new row may land with a NEQ copy only in one of two cases:
  - all four 2026-11-24 conditions hold: the copy is symeq to a landed HEAD copy, no fix is on record, nothing else is NEQ, and the copy is
    booked in T3_PROPOSED.tsv;
  - the 2026-11-21 case: the copy is not leaf-referenced and is bound at HEAD (debt, booked).
- **Header set (add-only):** NScript / CQ_* / CQR_* / CV_* / CScript* / CHeroBoastsScript / CExpression_FollowScript /
  CAIStateGroup_OpinionReactionRoot / CWorld / CThing* other than CThingBodyReorienter.h.
  - Account B added the opt-ins in engine/CThingAICreature.h: never rename or remove one.
  - Not yours, so request these in HEADER_REQUESTS.tsv:
    - agent NFB13's headers: engine/CTCShapeManager.h, NShape_*.h, CAmbientCube.h, QuadricOptimiserTypes.h, COptimisedPrimitive.h,
      CSymbolMap.h, CInventoryDef.h, CTCInventory*.h, NProgressDisplay.h, the camera-manager / NCameraModes headers;
    - also engine/CThingBodyReorienter.h, CCountedPointer.h, `engine/CCreatureAction_*.h` / `engine/CCombatAction_*.h` and libpk/*.
  - A rename or a change to virtual-ness in any shared header goes to RULINGS_NEEDED.tsv first.
- **TABLE_CHANGES.tsv:** one line per (symbol, target). Check reloc_bindings.tsv first: never add a line that is already there.
- A new or edited test prints exactly its row's catalog PassPattern: `<addr>_TEST PASS` for a new row.
- **Landing marker:** every grade waits while `$S/LANDING_IN_PROGRESS` exists.
- **No git** (not even read-only). Write only under `$A`. Kill only PIDs you started. Never repeat a failing call more than twice with the
  same arguments.

## Hand-back
Use BRIEF_T1B1's form, one batch at a time:
- Each batch lives in `$A/batches/bN/`. Build its oracle with `python3 $T/chunk_pool/oracle_from_exe.py $A/batches/bN/rows.tsv T1B14_bN`
  (prefix `T1B14_`, run name `bN`).
- Keep the running files in `$A/`: CLASSIFY.tsv, NOTES.md (with the count), RULINGS_NEEDED, NAME_FIXES, HEADER_REQUESTS, DESCRIPTIVE_NAMES, HELD, DEBT and FLAGS.
- Hand each batch back as soon as it passes its gates.

Stop after about 20 rows graded or when your context runs low. End with a short report, per batch:
- rows matched and rows held;
- header opt-ins (with their macros);
- rulings needed and name fixes;
- reloc_bindings lines added, deleted and respelt.
