# WH5B-THINGMGR (wfh5): F-WB1-THINGMGR re-port
- Verdict: ready. Unit `UNITS/wh5b_thingmgr` = 0x0051DF80 + 0x004C7AC0 with one engine/CThingManager.h diff (opt-in declaration +
  typed `ThingLList RenderList` under `#ifdef FABLE_RETAIL_CTHINGMANAGER_ADDTORENDERLIST` / `#else`). 0x0051DF80 has no row-local
  ThingLList / CThingManager and no cast view; 0x004C7AC0's text is the wfh4 unit's, unchanged. engine/ThingLList.h is not edited.
- 0x004C97B0 was not part of this round (held, RN-WH4B-TM-1 ruled NO; F-WH4B-TM-1).
- Probes: one (both rows, HEAD v new), passed first time. Compiles: runpair (2 rows x 2), strict pair, name_gate (2 x 2), includer
  sample (10 x 2), one census compile (HEAD 0x004C97B0 for the link), one link job (unit + control), one tracker run (unit only; it
  matched the coordinator base on every other address, so no own base). Record dump removed after the compare. work/ and the batches/ staging dirs are removed (their evidence is in the unit dir).
- tools/: the wfh4 THINGMGR toolkit with the folder path changed, plus t3scan_wh5.py (every column, with / without 0x) and
  screen1.py (land_check stage 1 as a function). No lane tool patched. land_check `pre` stages 2 / 3 call git: not run.
- Read tracker results with trkdiff.py (n_spellings), not trkcmp.py.
- The predecessor's verify/ probes P1 (ThingLList.h + row-local CThingManager) and P2 (header + cast view) were read, not reused:
  the unit's form is the third one the verifier asked for.
