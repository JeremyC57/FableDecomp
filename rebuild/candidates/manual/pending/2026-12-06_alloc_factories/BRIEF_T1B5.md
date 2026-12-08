# Agent T1B5 (2026-12-08): tier 1b after T1B4 (b3's pick-any proof, then the larger script rows)

You replace agent T1B4. Its ports and two rows landed (`batches/2026-12-08_landing_t1b4_p4379a0` README, rulings 1-6, AGENT_NOTES.md with its
recipes); its b3 (0x00D32630, MATCH) is held at `pending/2026-12-08_t1b4_b3_held/`. The 28 still unlanded rows are `T1B5_ROWS.tsv` in this
folder (also `$S/t1b5_rows.tsv`).

**Do these first, in order:**
1. **b3 (0x00D32630):** its object emits 5 pick-any copies that differ from retail (~CScriptGameResourceObjectMovieBase 0x006E7B80,
   CCountedPointer<STB>::ReleaseData 0x007E70E0, ~pair 0x00CD27B4, _Rb_tree::_M_erase 0x00CD344A, _Rb_tree::clear 0x00CD3699). Read
   EXTRA_RULES "2026-11-24 advisor decision ... a new row whose leaf calls a NEQ copy identical to one already landed" and "2026-11-20 ...
   pick-any copies". For each copy, prove with `coordinator/symeq.py` whether it is object-identical to a landed HEAD copy (0x00D321C0 emits four
   of them); for ReleaseData find a landed emitter or a form that makes it EQ without moving the leaf. Hand b3 back only when all four
   conditions hold (with the `// Pick-any:` note and the T3 emitter lines it needs), else record exactly which condition fails.
2. **The larger rows**, smallest first. Leave 0x0062CBB0, 0x0062D190, 0x00EEA240, 0x00E200B0, 0x00985A60, 0x00986830, 0x0052AD00 held (their
   records are in `pending/2026-12-08_t1b3_held`). 0x0062A180 needs six CWorld anonymous-namespace action ctors (0x0062DAD0..0x0062DF40) and
   dtors (0x00628F10..0x00628FB0) bound; the precedent for calling another row's anonymous-namespace symbol is 0x00807520 → 0x00806990.

**Owner (2026-12-08):** account B (branch `FullDecomp-B`) works the remaining `UNMATCHED_ROWS.tsv` rows. **Never touch an address that is
in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`.** None of your rows is. If a fix would need such an address, hold the row and record it in
RULINGS_NEEDED.tsv.

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentT1B5; W=$S/w23/wt_T1B2; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- `$W` (at 06cb20ecd1) is yours alone but read-only: never write, build or run any git command inside it; run Python with `-B`; every work
  directory under `$A`. Its manifest carries the 28 rows as an uncommitted local addition: leave it.
- T1B1..T1B4's workspaces (`$S/w23/agentT1B1/` .. `$S/w23/agentT1B4/`: NOTES.md with build recipes, tools/, HEADERS/, scratch/) stay on
  disk. Read them only.
- **Disk is tight** (a few GB free machine-wide). Delete each `$A/lvw*` grade directory once its batch is recorded; never copy the worktree.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH3.md`, `BRIEF_T1B1.md`, `BRIEF_T1B2.md`, `BRIEF_T1B3.md`, `BRIEF_T1B4.md` (method, grade command, hand-back) and `README.md`.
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
  - **Not yours:** the headers of agent NFB7's classes (CCountedPointer, CFaction, libpk/*), the DEF lane's headers (`engine/CTCIdleScheduler.h`,
    `engine/CTCInventory*.h`, `engine/CTCFishing.h`, `NUISystem_*.h`, the def headers), `engine/NCreatureMode*.h`,
    `engine/CLevelScriptNoMasterBase.h`, and B's recent headers (`engine/CCombatAction_*.h`, `engine/CCreatureAction_*.h`,
    `fable_user_profile.h`). Request changes in HEADER_REQUESTS.tsv.
  - A rename or a change to virtual-ness in any shared header goes to RULINGS_NEEDED.tsv first.
- **TABLE_CHANGES.tsv:** one line per (symbol, target), and never an add that is already in reloc_bindings.tsv (check first).
- **Landing marker:** every grade waits while `$S/LANDING_IN_PROGRESS` exists.
- **No git** (not even read-only). Write only under `$A`. Kill only PIDs you started. Never repeat a failing call more than twice with the
  same arguments.

## Order and size
Smallest first, in batches of about 8 to 12 rows named `b1`, `b2`, .... The larger rows take longer: stop after about 20 rows graded
(matched or held), or when your context runs low. Keep tool output short.

## Hand-back
As BRIEF_T1B1 (per batch `$A/batches/bN/`, oracle `python3 $T/chunk_pool/oracle_from_exe.py $A/batches/bN/rows.tsv T1B5_bN`, prefix
`T1B5_`, run name `bN`), with the running files in `$A/`. End with a short report: rows matched / held per batch, header opt-ins added (with
macros), rulings needed, name fixes, reloc_bindings lines added / deleted / respelt.
