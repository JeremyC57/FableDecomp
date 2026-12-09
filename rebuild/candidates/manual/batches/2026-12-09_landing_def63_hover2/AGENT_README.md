# DEF63 run hover2 (land_scripted, PRIORITY beh71): CModeHoverBase::OnDeactivate / AnimUpdate onto the shared engine/NCreatureMode_CModeHoverBase.h

Two more of the "~21 row-local CModeHoverBase models" (landing_beh68_uTD open list), with hover1's macro set.

| row | was | now |
|---|---|---|
| 0x008EA9B0 `?OnDeactivate@CModeHoverBase@NCreatureMode@@UAEXXZ` (slot 6) | row-local `NCreatureMode::CModeBase` (a misplaced copy of CTCCreatureModeManager::CModeBase) + `CModeHoverBase` with a pad | the shared header, + FABLE_RETAIL_CMODEBASE_ONDEACTIVATE_INLINE (engine/CTCCreatureModeManager.h, NF90's inline `Active = false`); the row-local IS_THING_ALIVE(const CIntelligentPointer<CThing>&) helper kept (as the landed 0x008D8F30) |
| 0x008EAC30 `?AnimUpdate@CModeHoverBase@NCreatureMode@@UAEXAAVCAnimateThing@@@Z` (slot 2) | row-local minimal CModeHoverBase | the shared header + FABLE_RETAIL_CMODEHOVERBASE_UPDATEHOVERANIM |

## Header (HEADERS/engine/NCreatureMode_CModeHoverBase.h, CHANGED add-only)
- New default-off opt-in FABLE_RETAIL_CMODEHOVERBASE_UPDATEHOVERANIM: declares the private non-virtual `void UpdateHoverAnim();` (Ego_r / FableWin
  `?UpdateHoverAnim@CModeHoverBase@NCreatureMode@@AAEXXZ`, the landed self of 0x008EA9F0) in the private section, before the members.
- FABLE_STATIC_ASSERT is keyed by __LINE__: the 3 new lines are balanced by joining 3 pairs of the top comment lines (comment text only), so the
  asserts stay on lines 56 / 57 and every includer preprocesses identically.
- ppid (evidence/PPID_includers.txt): 4 landed includers same, 0 DIFF; control: 0x008EAC30 DIFF (defines the macro), 0x008EA9B0 same.
  hdrcheck2: default and every includer macro set `same`, the new macro DIFF.

## Grades and gates
- vland --recheck-landed new and after-sandbox, strict and non-strict: 2 RELOCATION_MATCH PASS.
- OBJEQ: 0x008EAC30 EQUAL HEAD. 0x008EA9B0: same sections and bytes; only the name of the inline base OnDeactivate's pick-any COMDAT changes,
  `?OnDeactivate@CModeBase@NCreatureMode@@UAEXXZ` (HEAD, NOADDR) -> `?OnDeactivate@CModeBase@CTCCreatureModeManager@@UAEXXZ`, pk EQ at 0x00739E60.
- pk worktree and against main + tables: the one gained copy above is EQ; no NEQ. relsym 0 problems; purity genuine/genuine; ppcheck same.
- witness: 0 missing pairs, 0 add lines. tracker (main, fresh before): no moves. land_check pre stops only at the DEF63 claim; lcrest PASS.

## Tables
SELF_SYMBOLS 2 (selves unchanged), RESULTS 2 ACCEPT; every other table empty.
