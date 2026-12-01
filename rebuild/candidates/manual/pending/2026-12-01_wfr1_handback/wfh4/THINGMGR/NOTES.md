# WH4B-THINGMGR (wfh4): F-WB1-THINGMGR
- Verdict: ready for two of three rows (unit UNITS/wh4b_thingmgr: 0x004C7AC0 + 0x0051DF80, with the engine/CThingManager.h opt-in).
- 0x004C97B0 held on R502-2 / RHP18-4 (HOLDS.tsv, held/004c97b0/, RULINGS_NEEDED.tsv RN-WH4B-TM-1, HEADER_QUEUE_ADD.tsv F-WH4B-TM-1).
- Probes: three, each passed first time (no failed probe). Compiles: runpair (3 rows x 2), strict pair, name_gate (2 x 2), includer sample
  (7 x 2), one link job, two tracker runs (base, unit); record dumps removed after the compare.
- tools/: the wfb1 P4 toolkit with the folder path changed, HEAP's overlay-aware runpair481 / strictpair485 / ng569 / gates2, F570-3's
  pin_asserts / link_dups / equiv_check / hclosure. No lane tool patched. land_check `pre` was not run past stage 1: stages 2 / 3 call git.
- trkcmp.py's NEW_SPLIT counts the spellings string length; trkdiff.py (n_spellings) is the reading to use.
