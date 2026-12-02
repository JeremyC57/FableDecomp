# wfm4 landing (2026-12-02): unit TFM — new row 0x0098E7D0 CThreadedFileManager::CloseAllStreamsForFile

The last of the 12 closest unmatched rows. Round brief: `pending/2026-12-01_wfm4_handback/BRIEF.md`. Hand-back: `pending/2026-12-01_wfm4_handback/TFM/`; rulings R-WFM4-2 and R-WM4TFM-1 are in COORDINATOR_RULING.md there.

## Run TFM (land_all)

Seven CThreadedFileManager owner rows move onto engine/CThreadedFileManager.h and stlport/fable_map.h:
- 0x0098FCA0 `_M_upper_bound`, 0x009F26B0 `CMemoryAllocator::ClearPerformanceStats`, 0x0098E770 `RemoveObjectFromPendingMap`, 0x0098EB20 `RemoveObject`, 0x0098EFF0 `SetObjectPriority`, 0x0098F1E0 `WaitForObjectToFinish`, 0x009906B0 `equal_range`.
- HEADERS_TFM.diff (+41/-0) is add-only: new macros wrap existing text in `#else`/`#endif`, so no landed includer changes (the checker re-ran 9+4 includer object compares: RAW_EQUAL).
  - The diff was written without `a/`/`b/` prefixes; it was re-prefixed for `git apply`, and the patched headers equal the unit's HEADERS/ copies byte for byte.
- Table: 11 delete, 6 add, 1 rewitness; multi-target 21 -> 21. Relabel: 2 catalog lines (0x00990CD0, 0x00990430 `erase`).
- Gates: lander 7 landed, 0 held; tracker exactly the 11 expected moves; pk 0 NEQ on all 7 objects; witness 7 of 7 rows, control 9 of 9.
  - The unit's EXPECTED_MOVES wrote classes with counts (`split_unknown 2`). The counts were stripped, and the count-only line 0x009902D0 (3 -> 2, class unchanged) was dropped; the tracker then read exactly the 11 moves, so the stages after it were run by hand.

## New row 0x0098E7D0

- Strict vland (headers, leaf, relocs): RELOCATION_MATCH PASS, 840 B, no WARN. Landed with the catalog name `CThreadedFileManager::CloseAllStreamsForFile` (the old autoname `CThreadedFileManager_ProcessPendingRequests` is gone).
- Self `?CloseAllStreamsForFile@CThreadedFileManager@@QAEXPAVCThreadedFile@@@Z` is in Ego_r and FableWin.
- Its name_gate has three FAILs, each a pre-existing split with its own DEBT line (R-WM4TFM-1): 0x0042A34E, 0x00464ACE, 0x009902D0.
- Removed from HOLDS / UNMATCHED_ROWS / UNMATCHED_NOW; self_symbols line added. Tracker: no further moves.

## Totals

agree_pdb 32,977 -> 32,980; agree_std 5,359 -> 5,365.

## Follow-ups (verifier "fix" items, recorded for the next round)

1. Table gap: `?_M_lower_bound@...QBE...` emitted by 0x00991350 at 0x009901D0 has no line; the ABE line names a witness that does not emit it (real emitters 0x00990CD0 and 0x009906B0). 0x009901D0 is really split_unknown 2.
2. Binder 0x0098F0E0 still calls 0x0098EFF0 by the stand-ins `?Invoke@AutoTinyThunkTarget@@QAEXXZ` and `?Invoke_0098eff0@...` (0x0098EFF0 stays split_fixable 3).
3. DEBT wording for 0x0098FCA0 / 0x009906B0 says a header port is impossible; the 0x0098E770 class-template scaffolding route with an `_M_upper_bound` opt-in was not tried.
4. `g_allocatorLock` (0x013CAA70) is a landed made-up name with no descriptive_names line.
5. The new row's `// Inline-budget:` line names no device (the size region is the header opt-in FABLE_RETAIL_CTHREADEDFILE_ULONG_OVERFLOW_PASS30).
