# Agent DEF2 (2026-12-06): continue agent DEF's queue

You replace agent DEF, whose context ran out after six rounds (its rows and runs landed as `batches/2026-12-06_landing_def*`).
Read, in order:
1. `BRIEF_COMMON.md` and `BRIEF_DEF.md` (this folder). `<YOU>` = `DEF2`; workspace `$S/w23/agentDEF2` (write only there); worktree
   `$S/w23/wt_DEF2` (FABLE_ROOT, read-only; HEAD 4ee81c6689, its manifest carries the unlanded pool + tier-1 + tier-1b rows).
2. Read-only, copy what you use: `$S/w23/agentDEF/NOTES.md` (all round sections: recipe, run method, OBJCHECK / CALLEECHECK, tracker
   sandbox with git() stubbed), `$S/w23/agentDEF/gen/` and `tools/` (mkrun.sh, comdatsel.py, apply_sb.py, triage.py, rdstr.py, ...),
   `$S/w23/agentDEF/t1b/` (R5_TRIAGE.tsv, HELD.tsv, R6_RESPELLS_HELD.tsv), `$S/w23/agentDEF/runs_r5/` and `runs/` (run form).
3. The landed records `rebuild/candidates/manual/batches/2026-12-06_landing_def*` (coordinator rulings; round six: RN-DEF6-1) and
   `rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md`.

## Standing rulings
- Header sets: yours are engine/*Def.h, CDefClassBase.h, CSubDefClassBase.h, CParentDefClassBase.h, and the headers DEF's rows and runs
  touched (CTCInventoryTrade.h, CConsole*.h, CStringParser.h, CGameCameraManager.h, CTCPhotojournalCapture.h, CTCInGameMenu.h,
  NGlobalConsole.h, CGenericVar.h, CAInputProcess.h, CWorld.h, CPlayer.h, CPlayerManager.h, NUISystem_*.h). Agent BEH4 runs at the same
  time and owns CCreatureAction*.h (incl. the SpiritAttack / LearnExpression ctor respells), CAIStateGroup*.h, CTCWife.h and the script
  headers: do not edit those; ask in HEADER_REQUESTS.tsv.
- Every header edit add-only, hdrcheck2 `=same` for every pre-existing macro. New rows: strict headers + strict leaf, the relocation-symbol
  check (each external a PDB spelling AND the landed target row's `// Leaf:` / self), ppcheck, pk_all on what the leaf calls or reaches.
- Respells of landed rows go in land_scripted run dirs; run `land_check.py pre <run> --claim DEF --work $A/lc/<run>` from the repo root
  yourself (read-only; wait while `$S/LANDING_IN_PROGRESS` exists). TABLE_CHANGES lines witnessed by rows outside the run go in
  HAND_TABLE_CHANGES.tsv (land_check's lander rejects them otherwise). Give EXPECTED_MOVES from a sandbox tracker dry run.
- R1 (declared vs compiler-generated default ctors) is open with the owner: hold inline-ctor Allocs, R3's 11, R5.
- Never run git (not even read-only); never write under the repo or a worktree; kill only your own PIDs.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **0x013B8A98 run** (`PRIORITY def6`): the landed rows 0x00621C80 CTCInventoryQuests::CloseInventory and 0x00621720 CloseInventoryPC still
   emit the made-up `?g_frontEndNodeList@@3UCNodeList@@A`; respell them onto the PDB `NUISystem::CList::GPreviousSelected` (the
   deletecomponents run's form), so the table binds one spelling at 0x013B8A98.
2. **0x0059DABB ShowWarningIfNeeded port** (`PRIORITY def5`: drop the NInventory namespace; needs CThing / CTCInventory / CPlayerGui), then
   the held 0x0062B3F0 as a BEST AFTER batch.
3. **Held tier-1b rows behind stand-in callees in your set** (DEF t1b/HELD.tsv): 0062ca20, 0062ae50, 0062d190, 0062d3d0, 0062bb70,
   0062b5b0, 0062b8e0, 0062a180 (stand-ins at 0x009F17A0, 0x005CC091 and others), 0062aa70 / 0062ab00 (stand-in at 0x00746EB0): one run
   per stand-in unit, then the rows as batches. 0062a050 / 0062c570 need CPlayerGui +0xF6 / +0xFD modelled (add-only).
4. **The 6 rows DEF did not reach:** 0099d5b0, 008f5d40, 008f5e00, 0056e974, 00636b70, 0062cbb0.
5. After BEH4 lands the SpiritAttack / LearnExpression ctor respells and the CCreatureAction_Talk / ThrowGameObject / GiveItemToThing
   headers: the CWorld rows 0x00629A50, 0x0062A9C0, 0x0062A920, 0x006296B0, 0x006297B0, 0x0062A7F0 (check the repo for those landings).

Hand back per batch (`$A/batches/bN/`: rows.tsv, payload.json, vland.log, VERDICTS.tsv, HEADERS_TOUCHED.txt, OBJCHECK) and per run
(`$A/runs/<name>/`), with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv. End with a short report.
