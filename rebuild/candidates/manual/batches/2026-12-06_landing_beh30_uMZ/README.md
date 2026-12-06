# Landing BEH30 (2026-12-06): uMZ / uNF (five T3 nf437 rows), uFE (UpdateFocusAttentionOnThingEmote), uGW (GetCombatManager)

| record | rows | kind |
|---|---|---|
| this (uMZ) | 0x009547D0 `?OnActivate@CAIStateGroup_MazeShieldedChase@@UAEXXZ`, 0x00954E30 `?IsRunnable@CAIStateGroup_MazeTutorialBattleRespondToLightning@@UAE_NXZ`, 0x00954B50 `?IsRunnable@CAIStateGroup_MazeTutorialBattleTeleport@@UAE_NXZ` off local stand-ins onto CThing.h GetTC and their headers (add-only `_FINDHITEVENT`, two asserts pinned; `_ISRUNNABLE`); TABLE_CHANGES 8 made-up deletes | port x3 |
| `..._beh30_uNF` | 0x0089BB30 (self kept) and 0x0093B8B0 -> `?IsStillRunnable@CAIStateGroup_SeekEnemy@@ABE_NXZ`; the made-up global `?g_TargetPerceptionFrameScale@@3MA` (0x012925B8) is the .rdata literal 15.0f, now written as a literal; add-only `_GETFRAMESSINCEDIRECTLYPERCEIVEDTHING_INLINE` in CTCPerceiveThing.h (FableWin, one PDB set); TABLE_CHANGES 1 delete | port x2 |
| `..._beh30_uFE` | 0x00957B80 is `?UpdateFocusAttentionOnThingEmote@CAIStateGroupBehaviourBase@@IAE_NXZ` (Ego_r + FableWin; Ego_r function order matches retail around it), not the made-up HandyMan::IsRunnable; add-only opt-in in CAIStateGroupBehaviourBase.h; relabel (row / test file names keep the old basename) | respell |
| `..._beh30_uGW` | 0x00661ED0 free stand-in -> `?GetCombatManager@CThingCreatureBase@@QAEAAVCCombatManager@@XZ`, now calling GetWorld; new test; TABLE_CHANGES 1 delete | port |

Coordinator checks: header bases unchanged since the agent's worktree (19be25b621); diffs add-only in new `#ifdef`s (moved asserts pinned);
hdrcheck2 `=same`; includer proofs 10 / 95 / 8, 0 differ. Hand steps:
- T3 nf437 family line rewritten to name only its last open row 0x0089B780 (the other six ported here and in landing_beh24_u4C9030; the old
  text is T3_nf437_line_before_edit.tsv).
- T3 nf305 line 0x00661ED0 (its three binders 0x008B0610 / 0x0093E2D0 / 0x00856B10) set aside only while uGW's pre and land ran, then restored:
  it stays open (ruling below).
- The 0x012925B8 descriptive_names line deleted (uNF's HAND line; `..._uNF/descriptive_names_removed.tsv`).
land_check pre PASS x4; land 3 + 2 + 1 + 1, 0 held. pk 0 NEQ on uNF / uFE / uGW; uMZ one NF532-4 finding, the gained
`??_G?$CIntelligentPointer@VCThingCreatureBase@@@@UAEPAXI@Z` (30 v 28 at 0x004D6915, not leaf-referenced): symeq over 624 landed objects
compiled with catalog flags shows 97 of them already carry the identical copy (hash 03ac7e9d4ed9; evidence/SYMEQ_GCIP.txt), so the identity
waiver applies. Witness OK x4; derived NF501 adds applied: FindHitEvent -> 0x00954C60 (witness 0x00954E30), UpdateFocusAttentionOnThingActive
-> 0x009578A0 (witness 0x00957B80). Tracker: the 7 expected moves to agree_pdb, plus 0x012925B8 leaving the tracker (expected as `None`;
the tracker's string compare reports it as both unexpected and missing, a formatting quirk only). agree_pdb 33,637.

## Ruling on RULINGS_NEEDED.tsv
**uGW lands with T3 nf305's 0x00661ED0 line left open.** The line's work is the three binders' respells, which uGW does not touch; uGW only
gives 0x00661ED0 its PDB self. The line was set aside for uGW's pre and land and restored unchanged.

## Open (`PRIORITY beh31`)
0x0089B780 (943 bytes, the last nf437 row); 0x00834760 (GetWorld + CWorld slot 8 GetGameLODCentre; moves 0x004C7AA0 to agree_pdb); nf305's
three binders of 0x00661ED0; 0x0083C800 / 0x0083CA90 CThingSwitch ports; 0x0074BAA0; 0x00849700 / 0x00849380; the behaviour pool.

Worktree HEAD at hand-back 19be25b621; landed on 13f2ab7337.
