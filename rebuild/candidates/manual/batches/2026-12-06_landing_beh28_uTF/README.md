# Landing BEH28 (2026-12-06): uTF (the IsOfType callers) and uTR (template Transfer); uWF held

| record | rows | kind |
|---|---|---|
| this (uTF) | 0x006A8930 `??RCThingFilter_IsMySleepPoint@@QBE_NABVCThing@@@Z` and 0x006A89E0 (made-up IsOccupiableOfType -> `??RCThingFilter_IsPreferredFirePoint@@QBE_NABVCThing@@@Z`, Ego_r + FableWin, the spelling binder 0x0095DB90 already uses; engine/CThingFirePointFilters.h) off their local models onto the shared headers, both now calling 0x0087C420 as `?IsOfType@CTCSinglePersonOccupiable@@QBE_NW4EOccupyType@@@Z`; TABLE_CHANGES 2 made-up binder deletes; relabel 0x006A89E0 | port x2 |
| `..._beh28_uTR` | 0x00411010 non-template `?Transfer@CPersistContext@@QAEXPBDAAVCCharString@@@Z` -> `??$Transfer@VCCharString@@@CPersistContext@@QAEXPBDAAVCCharString@@@Z` (Ego_r + FableWin), the same explicit instantiation as the landed CWideString twin 0x00411060; all 17 landed callers (49 retail call sites) recompiled from HEAD relocate only to the template spelling, per-object counts equal to site counts (logs/objscan.txt) | respell |

Coordinator checks: no header changed. land_check pre PASS x2; land 2 + 1, 0 held. pk 0 NEQ x2; witness OK x2. Derived: the NF501 IsOfType add
(witness 0x006A8930) applied, which ends 0x0087C420's split. Tracker exactly the 3 expected moves (0x006A89E0, 0x0087C420, 0x00411010 ->
agree_pdb; agree_pdb 33,621).

## Ruling on RULINGS_NEEDED.tsv (uWF: 0x00415FD3 ConvertWFToSeconds and its five binders)
**0x0074BAA0 and 0x00957A20 may land respelt in place, as R522-7 renames**, on three conditions checked at landing: the diff against HEAD
touches only the callee's declared name / class / qualifiers (no layout, member, base or `virtual` change); the row's grade equals HEAD's
(RELOCATION_MATCH PASS non-strict, as at HEAD); and the full ports (0x00957A20 with its own self `?UpdateEmote@CAIStateGroupBehaviourBase@@IAE_NXZ`,
0x0074BAA0 onto CTCCreatureGenerator.h / CThingCreatureBase.h) are queued. This differs from landing_def22_er ruling 1, where the change
added a base layer (a port). Re-run land_check on all six rows and set RESULTS to ACCEPT before the hand-back.

Worktree HEAD at hand-back 061edc849f; landed on 09e414abce.
