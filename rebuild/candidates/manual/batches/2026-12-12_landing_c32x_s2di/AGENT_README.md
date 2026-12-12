# C32X run s2di (in place): 0x00992220 stand-in respelt to CCountedPointer<CLipSyncDataBank>::Reset (land BEFORE s2d)

The Codex row s2d 0x009919C0 (CASoundManager::RegisterSoundBank) calls 0x00992220 as `record.PLipSyncBank.Reset(new
CLipSyncDataBank)` (relocation pair, witness 009919c0). Landed 0x00992220 is the stand-in `?Reset@CCountedPointer_00991e10@@QAEXPAX@Z`
with a local count-block model. Landing s2d alone would split it (standin -> split_unknown).

This run re-authors it on the shared engine/CCountedPointer.h, in the form of landed 0x00BB64A0: a strong explicit specialization
with RESET_CAMERA_DECL / DELETEDATA_DECL_ONLY.

| Row | Old self | New leaf | Bytes | Grades (plain / strict) | Test |
|---|---|---|---|---|---|
| 0x00992220 | `?Reset@CCountedPointer_00991e10@@QAEXPAX@Z` | `?Reset@?$CCountedPointer@VCLipSyncDataBank@@@@QAEXPAVCLipSyncDataBank@@@Z` | SAME (103 B, 3 relocs; ccpair) | RELOCATION_MATCH / RELOCATION_MATCH (HEAD strict LEAF_MISMATCH) | new link test (the landed 0x00BB64A0 test's cases on T = CLipSyncDataBank), PASS |

The stored deleter 0x00991E10 is now referenced as `?DeleteData@?$CCountedPointer@VCLipSyncDataBank@@@@SIXPAX@Z`:
- TABLE_CHANGES: one replace of `?Destroy_00991e10@@YIXPAX@Z` at 00991e10, witness 00992220.
- 00991e10 stays split_unknown (its self is `@DeleteIfSet@4`): an existing split, now over DeleteData vs DeleteIfSet.
- No other source, header or table line names the stand-in.

## Files
- RESULTS: 1 ACCEPT. SELF_SYMBOLS: 1 line.
- relabel / CATALOG_CHANGES: CCountedPointer<CLipSyncDataBank>::Reset.
- DESCRIPTIVE_CHANGES: 1 add, basis `one-source:caller-binding`.
- The RELOC_NAME warning is the deleter's old table name; TABLE_CHANGES clears it.

## Checks
- Byte proof: evidence/CCPAIR.txt (HEAD's object vs the new one: SAME, 103 B, the one renamed relocation is the deleter).
- gained: 0 holds. postpk (s2di landed): OK (evidence/POSTPK.txt; one note, CCPPointerInfo's inline ctor, NOADDR, not reachable).
- postpk with s2di + s2d landed, checking s2d: OK (runs/s2d/evidence/POSTPK_group.txt).
- Tracker:
  - s2di alone: 00992220 standin -> agree_descriptive.
  - With s2d (evidence/TRACKER_SIM_GROUP.tsv): 2 moves, 0 new splits.
  - All four S2C runs together (runs/s2ci/evidence/TRACKER_SIM_ALL4.tsv): 4 moves, 0 new splits.
- tabsim (s2di then s2d): 0 misses. deflink between s2d's object and this object: 0 duplicates.
- evidence/ holds no Python traceback (grepped); no banned text.

## T3_PORT_QUEUE lines settled
None (case-insensitive grep: no line).
