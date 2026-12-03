# STREAM/NEW (P50STREAM) -- 0x00C12E50 CSoundEventManager::PlayEvent and its two unwind funclets
Lands on HEAD (UNITS/pooled and UNITS/load already landed). Land:
1. HEADERS/*.diff (add-only; engine/LHA_CBank.h is a new file, also in HEADERS/include/). CPKVoiceParams.h.diff is empty -- skip it.
2. New catalog lines (CATALOG.tsv: none of the three addresses has an auto-re-candidates line; lengths 741 / 8 / 21) -- the funclet names
   contain Unwind@ so recheck sets funclet_offset. Parent source path: 00/c1/CSoundEventManager_PlayEvent_00c12e50.cpp (the funclet rows
   include it by that path).
3. rows/ + tests/ (FLAGS.tsv: /EHsc on all three), DESCRIPTIVE.tsv (1 line), DEBT.tsv, NAME_FIXES.tsv (2 header-only notes).
