# Agent BEH6 (2026-12-06): the behaviour lane after BEH5

You replace agent BEH5 (context ran out; its runs and 24 rows landed as `batches/2026-12-06_landing_beh5_*`, commit 1d6ab4d391 = your
worktree HEAD). Read, in order:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH4.md`, `BRIEF_BEH5.md` (this folder; `<YOU>` = `BEH6`). Workspace `$S/w23/agentBEH6` (write
   only there); worktree `$S/w23/wt_BEH6` (FABLE_ROOT, read-only; its manifest carries the unlanded pool + tier-1 + tier-1b rows).
2. Read-only, copy what you use: `$S/w23/agentBEH5/` (NOTES.md, tools/ incl. gradeb.sh with the watchdog fix, batches, RULINGS_NEEDED.tsv,
   NAME_FIXES.tsv), and the earlier BEH agents' NOTES and tools.
3. The landed records `rebuild/candidates/manual/batches/2026-12-06_landing_beh*` (rulings; BEH5's: `2026-12-06_landing_beh5_tfw/README.md`)
   and `rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md`.

## Notes from the last landing
- land_check's table verbs are `add`, `delete`, `replace`, `rewitness` (not `remove`). TABLE lines witnessed by rows outside a run go in
  HAND_TABLE_CHANGES.tsv. A new row's own bindings are added by vland at landing; HAND lines for them are not needed.
- Header sets: yours are CCreatureAction*.h, CCombatAction*.h, CAIStateGroup*.h, CTCWife.h, the script headers and engine/CIntelligentPointer.h.
  DEF3 runs at the same time (def headers, CWorld / CPlayer / CTCInventory* / NUISystem_*.h, CGameEventDataPackage.h, CCategory.h). R1 holds.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **CTCWife** (`PRIORITY beh5`): respell runs for 0x006CEEF0 `?WantsNiceGift@CTCWife@@QAE_NXZ` and 0x006CED50
   `?GetAppearanceChangedNoticed@CTCWife@@QAE_NAAW4EWifeAppearanceCategories@@@Z` (ports onto engine/CTCWife.h, with every landed binder that must
   follow, e.g. 0x00985F40), then WifeGiftWantedIsRunnable 0x00986140, WifeClothingIsRunnable 0x00985E90, HeroTitleAtHero / ToSelf IsRunnable,
   MarriageCommentUpdate 0x00985A60 as BEST AFTER batches.
2. **0x008B7F80 CCreatureAction_PlayCombatAnimation ctor** respell (queued `land1123nf297`; by-reference spelling, Ego_r + FableWin), then
   BackAwayUpdate 0x00986830 BEST AFTER it.
3. **Talk / ThrowGameObject deleting destructors** 0x0062E0B0 / 0x0062D920 (`PRIORITY beh5`): selves to `??_GCCreatureAction_Talk@@UAEPAXI@Z` /
   `??_GCCreatureAction_ThrowGameObject@@UAEPAXI@Z` (FableWin only: one PDB, used as proven) on the new headers.
4. **Nested entity-script Allocs, in-class:** CHTG_Audience 0x00D720E0 after the 0x00D72160 ctor respell run (`PRIORITY beh3`), CHTG_Executioner
   and the 8 classes the headers only forward-declare (Ego_r layouts).
5. **The ~50 level-script members** (WatchFor* and others; BEH3 NOTES list them) in the in-class form, smallest first.

Rules as in BRIEF_BEH4 / BRIEF_BEH5 (strict grades, relocation-symbol check, pk_all, ppcheck, hdrcheck2 `=same` or an includer regrade where
hdrcheck2 is vacuous; land_check pre run by you; no git; write only under `$A`; kill only your own PIDs; wait while
`$S/LANDING_IN_PROGRESS` exists). Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv.
End with a short report.
