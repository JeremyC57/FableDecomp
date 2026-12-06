# Landing BEH29 (2026-12-06): uWF (ConvertWFToSeconds unit), uSB (SetNewBrain + GetWorld), uDD (three DrawIsDrawable ports), uUE (UpdateEmote)

| record | rows | kind |
|---|---|---|
| this (uWF) | 0x00415FD3 made-up `?DivideByGameSpeed@@YGMM@Z` -> `?ConvertWFToSeconds@CMainGameComponent@@SIMM@Z` (Ego_r + FableWin; add-only `_CONVERTWFTOSECONDS` in CMainGameComponent.h) with its five binders 0x00702C60, 0x0096F570, 0x006FDD60 (strict) and 0x0074BAA0, 0x00957A20 (R522-7 in-place renames at HEAD's non-strict grade, as ruled in landing_beh28_uTF); TABLE_CHANGES 2 deletes; relabel | port x6 |
| `..._beh29_uDD` | 0x0083BE50, 0x0083B9F0, 0x0083D100 DrawIsDrawable onto `PeekComponent` (BEH27 0x0083B3B0's form); add-only `_DRAWISDRAWABLE` in CThingHolySite.h / CThingMarker.h; the `?GetDisplayEngine@CThing@@QBEPAVCDisplayEngine@@XZ` -> 0x004C7A70 delete | port x3 |
| `..._beh29_uSB` | 0x00833010 SetNewBrain full port onto CThingAICreature.h / CThing.h / CAIBrain.h / CTCIdleScheduler.h (binds `?Clear@CTCIdleScheduler@@QAEXXZ` 0x008018B0, `?GetPlayerManager@CThing@@IAEAAVCPlayerManager@@XZ` 0x004C7A00); 0x004C7AA0 free stand-in `?GetDisplayEngine@@YAPAVCDisplayEngine@@XZ` -> `?GetWorld@CThing@@IAEAAVCWorld@@XZ` (Ego_r + FableWin); 0x0083C800 / 0x0083CA90 GetPlayerManager rebinds in place (R522-7, HEAD's non-strict grade; their CThingSwitch.h ports queued); TABLE_CHANGES 5 deletes; relabel | port x2 + rename x2 |
| `..._beh29_uUE` | 0x00957A20 full port, self `?UpdateEmote@CAIStateGroupBehaviourBaseMethods@@QAE_NXZ` (made-up helper class) -> `?UpdateEmote@CAIStateGroupBehaviourBase@@IAE_NXZ` (Ego_r + FableWin); add-only `_UPDATEEMOTE` in CAIStateGroupBehaviourBase.h, its 10 asserts pinned | port |

Coordinator checks: header bases unchanged since the agent's worktree (712c26e952); diffs add-only in new `#ifdef`s (moved asserts pinned;
outside them CAIStateGroupBehaviourBase.h is unchanged); hdrcheck2 `=same`; includer proofs 1,645 / 47 / 8, 0 differ. land_check pre PASS on
uWF / uDD / uSB. Hand steps:
- T3 nf296 line 0x008018B0 (its last item, 0x00833010) and nf314 line 0x004C7AA0 (the census FREE self) closed for uSB (`..._uSB/T3_CLOSED.tsv`;
  0x004C7AA0's two remaining made-up binders 0x00661ED0 / 0x00834760 are queued instead).
- uDD's delete is witnessed by 0x00702C60 (a uWF row), so land_check refused it as a TABLE_CHANGES line; it moved to HAND_TABLE_CHANGES and was
  applied after uDD landed (`..._uDD/TABLE_CHANGES_agent.tsv` is the agent's file). Before that, uWF's re-witness flagged exactly that line.
- uUE's orig/ and head/ held the pre-uWF text of 0x00957A20 (uWF renames it in place), so its pre was stale and the lander held it; uWF / uSB /
  uDD were committed first (8b95d512cf), uUE's orig / head refreshed from that HEAD (its row already calls ConvertWFToSeconds), then pre PASS
  and land.
pk 0 NEQ x4; witness OK x4; derived: the NF501 ConvertWFToSeconds binding (witness 0x006FDD60). Tracker exactly the expected moves:
0x00415FD3, 0x004C7A00, 0x008018B0, then 0x00957A20 (agree_pdb 33,629).

## Ruling (BEH29's "ruling-adjacent" note)
0x0083C800 / 0x0083CA90 land as in-place R522-7 rebinds under the landing_beh28_uTF ruling: the diff is the callee's name / class / qualifiers
only, the grade equals HEAD's, and the CThingSwitch.h ports are queued.

## Open (`PRIORITY beh30`)
0x0074BAA0 full port (CTCCreatureGenerator.h retail branch); 0x0083C800 / 0x0083CA90 CThingSwitch.h ports; 0x00661ED0 / 0x00834760 (last
made-up binders of 0x004C7AA0); 0x00849700 / 0x00849380 (last binders of 0x004C7A70); 0x00957B80 HandyMan::IsRunnable (made-up tail-jump
binder of 0x00957A20, no table line); T3 nf437's six rows; the behaviour pool.

Worktree HEAD at hand-back 712c26e952; landed on eea6211a71 (uWF / uSB / uDD) and 8b95d512cf (uUE).
