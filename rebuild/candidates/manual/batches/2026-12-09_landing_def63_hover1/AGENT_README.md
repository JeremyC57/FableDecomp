# DEF63 run hover1 (land_scripted, PRIORITY beh71): two CModeHoverBase rows onto the shared engine/NCreatureMode_CModeHoverBase.h

The first of the "~21 row-local CModeHoverBase models" (landing_beh68_uTD open list). Header unchanged (no HEADERS/): both rows only drop
their row-local class and include the header BEH68 landed, with the macro set of the landed 0x00744160 (CCHARSTRING, CCLASS, BASE_OBJECT,
CTHING, CTCBASE, CINTELLIGENTPOINTER, C3DVECTOR, CMODEBASE_VIRTUALS) and fable_string.h.

| row | was | now |
|---|---|---|
| 0x00743DD0 `?GetEffectName@CModeHoverBase@NCreatureMode@@MBE?AVCCharString@@XZ` (slot 14) | row-local minimal CModeHoverBase | the shared header; body `return CCharString("", -1);` |
| 0x00743DF0 `?GetEffectHelperPointName@CModeHoverBase@NCreatureMode@@MBE?AVCCharString@@XZ` (slot 15) | row-local minimal CModeHoverBase | the shared header; body `return CCharString("");` |

## Grades and gates
- vland --recheck-landed new and after-sandbox, strict and non-strict: 2 RELOCATION_MATCH PASS (HEAD strict also PASS).
- OBJEQ: both objects EQUAL HEAD (head v new and after v new).
- pk (worktree and main + tables): nothing gained, no NEQ. relsym 0 problems; vtgate2 OK; purity genuine/genuine; ppcheck same.
- witness: 0 missing pairs, 0 add lines. tracker (main): no moves. land_check pre stops only at the DEF63 claim; lcrest PASS.

## Tables
SELF_SYMBOLS 2 (selves unchanged), RESULTS 2 ACCEPT; every other table empty.

## Flag
- F63-2: the landed file name of 0x00743DD0 is `NCreatureModeCModeBase_GetEffectName_00743dd0.cpp`, though the function is
  CModeHoverBase's (its leaf and self). A file rename for the coordinator; this run keeps the path.
