# Agent DEF3 (2026-12-06): the def lane after DEF2

You replace agent DEF2 (context ran out; its getdatapackage run and b2 landed, commit e7ac4d786b = your worktree HEAD). Read, in order:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF2.md` (this folder; `<YOU>` = `DEF3`). Workspace `$S/w23/agentDEF3` (write only there);
   worktree `$S/w23/wt_DEF3` (FABLE_ROOT, read-only; its manifest carries the unlanded pool + tier-1 + tier-1b rows).
2. Read-only, copy what you use: `$S/w23/agentDEF2/` (NOTES.md, runs/previousselected, runs/showwarning, batches/b1, tools),
   `$S/w23/agentDEF/NOTES.md` + gen/ + tools/ + t1b/.
3. `rebuild/candidates/manual/batches/2026-12-06_landing_def2_getdatapackage/README.md` (the rulings on DEF2's three questions) and the
   other `2026-12-06_landing_def*` records; `rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md`.

## Rulings you inherit
- **RN-DEF2-1:** `NUISystem::CList::GPreviousSelected` is the protected static `?GPreviousSelected@CList@NUISystem@@1V?$list@...@A` (Ego_d)
  with FableWin's public fastcall accessor `GetPreviousSelected`; engine/NUISystem_CList.h models both under
  `FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT`. The public `@@2V` form is not a PDB spelling.
- **RN-DEF2-2:** the VC7.1 `.drectve` `/alternatename:` line for a declaration-only `__destroy_aux<T*>` is accepted.
- **RN-DEF2-3 / RN-W2B-1:** a leaf-referenced NEQ copy holds a row even when HEAD has it.
- Header sets as in BRIEF_DEF2 (DEF2's additions CTCInventoryQuests.h, CCategory.h, CGameEventDataPackage.h are yours). BEH5 runs at the same
  time and owns CCreatureAction*.h, CCombatAction*.h, CAIStateGroup*.h, CTCWife.h and the script headers. R1 holds inline-ctor Allocs.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **The 0x013B8A98 unit** (`PRIORITY def7` in NAME_FIXES_QUEUE.tsv). The table binds 12 spellings at that address. First verify, from the
   retail bytes, which emitters really address the CList::GPreviousSelected list (some stand-in names, e.g. g_BoastList, MenuStack, may be a
   different reading of the same global or a wrong address: report, do not guess). Then one land_scripted run (or a few, by unit) moving every
   true emitter onto the PASS22 form: DEF2's previousselected rows 0x00621C80 / 0x00621720 (redo), 0x0059C8AE DeleteComponents (landed with 2V),
   0x005E41E0, 0x0047E07F ~CTCInGameMenu, 0x00625ED0 CTCQuickAccessMenu::GlobalUpdate, and the rest. TABLE_CHANGES deletes the stand-in lines
   whose last emitter goes (old-spelling census over every landed object; a spelling still emitted is rewitnessed, never deleted); lines
   witnessed outside a run go in HAND_TABLE_CHANGES.tsv. Goal: one spelling at 0x013B8A98, or a list of what still blocks it.
2. **showwarning (0x0059DABB) + 0x0062B3F0:** find a form whose LowerBound 0x0040F020 copy reads EQ (compare with the landed 0x0059F304 and with
   landed rows whose LowerBound copy is EQ), then resubmit the run and the BEST AFTER batch.
3. **CWorld rows now unblocked:** 0x0062A9C0 EAControlledCreatureLearnExpression (BEH4's ctorref landed the LearnExpression ctor); then
   0x0062A920 / 0x006296B0 / 0x006297B0 / 0x0062A7F0 once BEH5 lands the CCreatureAction_Talk / ThrowGameObject / GiveItemToThing headers
   (check the repo; do not write those headers).
4. **The held tier-1b rows behind stand-in callees** (DEF t1b/HELD.tsv): 0062aa70 / 0062ab00 (0x00746EB0), 0062a050 / 0062c570 (CPlayerGui
   +0xF6 / +0xFD, add-only), and those whose stand-ins are in your set. Stand-ins in BEH5's set: list in HEADER_REQUESTS / NAME_FIXES.
5. **The 6 unreached rows:** 0099d5b0, 008f5d40, 008f5e00, 0056e974, 00636b70, 0062cbb0.

Rules as in BRIEF_DEF2 (strict grades, relocation-symbol check, pk_all, hdrcheck2 `=same`; land_check pre run by you; no git; write only under
`$A`; kill only your own PIDs; wait while `$S/LANDING_IN_PROGRESS` exists). Hand back per run and per batch with NOTES.md,
RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv. End with a short report.
