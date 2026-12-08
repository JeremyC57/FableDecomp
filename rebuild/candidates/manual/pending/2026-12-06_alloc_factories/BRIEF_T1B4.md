# Agent T1B4 (2026-12-08): tier 1b after T1B3 (the two ports that free held rows, then the large script rows)

You replace agent T1B3, which matched none of its 30 rows (`pending/2026-12-08_t1b3_held/`: README, AGENT_NOTES.md with its findings and round
summary, AGENT_HELD.tsv, held/ with the best sources). The 30 rows are still `T1B3_ROWS.tsv` in this folder (also `$S/t1b3_rows.tsv`).

**Do these first, in order:**
1. **Run `p4379a0`** (land_scripted form): port 0x004379A0's landed row from the made-up `?Run@T@@QAEXXZ` to
   `?OnEventUnsheatheWeapon@CPlayerGui@@QAEXXZ` (Ego_r.pdb 0x0044A680 + FableWin.pdb 0x01A80740) with every landed binder; then grade 0x0062B8E0
   (EAControlledCreatureUnsheatheMeleeWeapon; retail has a /GS cookie, so compile it with /GS) in batch `b1` on that run's overlay, and say
   that b1 lands after p4379a0.
2. **Run `p0d72160`**: port 0x00D72160's landed ctor from `??0CHTG_Audience` to
   `??0CHTG_Audience@CQ_HangingTreeGoodScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z` (`PRIORITY beh70`) onto
   engine/CQ_HangingTreeGoodScript.h; then grade 0x00D720E0 (its Alloc) on that overlay.
3. **The two one-register near misses** 0x0062D190 (`al` v `dl`) and 0x0062CBB0 (`esi` kept for ResetPosition): at most two new spellings each
   from T1B3's best sources; if neither flips, leave them held. Do not reopen 0x00EEA240 / 0x00E200B0 / 0x00985A60 / 0x00986830 / 0x0052AD00.
4. **The 21 larger script rows**, smallest first.

**Owner (2026-12-08):** account B (branch `FullDecomp-B`) works the remaining `UNMATCHED_ROWS.tsv` rows. **Never touch an address that is
in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`.** None of your rows is. If a fix would need such an address, hold the row and record it in
RULINGS_NEEDED.tsv.

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentT1B4; W=$S/w23/wt_T1B2; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- `$W` (at a8ff8f3295) is yours alone but read-only: never write, build or run any git command inside it; run Python with `-B`; every work
  directory under `$A`. Its manifest carries the 30 rows as an uncommitted local addition: leave it.
- T1B1's, T1B2's and T1B3's workspaces (`$S/w23/agentT1B1/`, `$S/w23/agentT1B2/`, `$S/w23/agentT1B3/`: NOTES.md with build recipes, tools/, HEADERS/, scratch/) stay on
  disk. Read them only.
- **Disk is tight** (a few GB free machine-wide). Delete each `$A/lvw*` grade directory once its batch is recorded; never copy the worktree.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH3.md`, `BRIEF_T1B1.md`, `BRIEF_T1B2.md`, `BRIEF_T1B3.md` (method, grade command, hand-back) and `README.md`.
2. `rebuild/candidates/manual/batches/2026-12-08_landing_t1b1_b1/README.md` and its AGENT_NOTES.md: the form models for script members
   (out of class, through a shared-header declaration opt-in; RT1B-1) and nested Allocs (in-class form).
3. `tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md`, especially AUTH30 and 2026-11-24.

## Rules
- Everything in BRIEF_T1B1's "Rules": byte purity, shared headers with add-only opt-ins (hdrcheck2 `=same` for every existing macro),
  exact PDB names, strict headers + strict leaf, inferred statements listed in DEBT.tsv.
- **Header set:**
  - Yours: `engine/NScript*.h`, `engine/CQ_*.h`, `engine/CQR_*.h`, `engine/CV_*.h`, `engine/CScript*.h`, `engine/CHeroBoastsScript.h`,
    `engine/CExpression_FollowScript.h`, `engine/CAIStateGroup_OpinionReactionRoot.h`, the headers of the helper classes in your list, and
    `engine/CWorld.h` / `engine/CThing*.h` (add-only opt-ins only; list every macro you add in NOTES.md).
  - **Not yours:** the headers of agent NFB5's classes (CCountedPointer / CFaction, the CRC headers, libpk/CFader.h and the libpk ramped-parameter headers), the DEF lane's headers (`engine/CTCIdleScheduler.h`,
    `engine/CTCInventory*.h`, `engine/CTCFishing.h`, `NUISystem_*.h`, the def headers), `engine/NCreatureMode*.h`,
    `engine/CLevelScriptNoMasterBase.h`, and B's recent headers (`engine/CCombatAction_*.h`, `engine/CCreatureAction_*.h`,
    `fable_user_profile.h`). Request changes in HEADER_REQUESTS.tsv.
  - A rename or a change to virtual-ness in any shared header goes to RULINGS_NEEDED.tsv first.
- **TABLE_CHANGES.tsv:** one line per (symbol, target), and never an add that is already in reloc_bindings.tsv (check first).
- **Landing marker:** every grade waits while `$S/LANDING_IN_PROGRESS` exists.
- **No git** (not even read-only). Write only under `$A`. Kill only PIDs you started. Never repeat a failing call more than twice with the
  same arguments.

- **The two ports:** `engine/CPlayerGui.h` and `engine/CQ_HangingTreeGoodScript.h` are yours for them (add-only). Hand each back as a
  land_scripted run `$A/runs/<run>/` in BRIEF_DEF59's form (RESULTS, SELF_SYMBOLS, TABLE_CHANGES with every binding it respells, relabel, rows/,
  tests/, orig/, head/, EXPECTED_MOVES), separate from the batches; a batch whose rows need a run says it lands after that run.

## Order and size
Smallest first, in batches of about 8 to 12 rows named `b1`, `b2`, .... The larger rows take longer: stop after about 20 rows graded
(matched or held), or when your context runs low. Keep tool output short.

## Hand-back
As BRIEF_T1B1 (per batch `$A/batches/bN/`, oracle `python3 $T/chunk_pool/oracle_from_exe.py $A/batches/bN/rows.tsv T1B4_bN`, prefix
`T1B4_`, run name `bN`), with the running files in `$A/`. End with a short report: rows matched / held per batch, header opt-ins added (with
macros), rulings needed, name fixes, reloc_bindings lines added / deleted / respelt.
