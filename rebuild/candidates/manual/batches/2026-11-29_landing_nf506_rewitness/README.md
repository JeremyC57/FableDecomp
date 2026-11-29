# Re-witness of nf506 V3 / V4 / D1 / D2 (coordinator, 2026-11-29): 3 table lines (F506-3)

witness501 compiled the 85 landed rows from the tree: the 77 V3 / V4 rows still landed after the pk retro-check, plus D1 / D2's 8.
- **Grades:** 79 RELOCATION_MATCH, 6 MATCH.
- **Positive control:** the 98 table lines they witness all reproduce.
- **Derive:** exactly NF506's F506-3, 3 bindings HEAD's objects already carry that the table never recorded (R495-2 repairs):
  - 0x00834760 -> CThingCreatureBase::GetRandomSeed 0x004C7AE0;
  - 0x00834760 -> CThingCreatureBase::WorldUpdate 0x006666A0;
  - 0x0087BBF0 -> CCamera::GetHorizontalFOV 0x00A0BEB0.
  
  None of the targets is a batch row. Applied with apply_table.py, 0 misses.
- **Tracker** (against the run after D1 / D2):
  - 0x004C7AE0 and 0x006666A0 agree_pdb -> split_fixable;
  - 0x00A0BEB0 agree_pdb -> split_pdb_multi;
  - nothing else moves.
- **New multi-target:** `?GetHorizontalFOV@CCamera@@QBEMXZ` now binds 0x00A0BE90 (witness 0x00487570) and 0x00A0BEB0 (witness
  0x0087BBF0). One of those two witnesses mislabels its callee, probably the neighbouring FOV getter. 0x00A0BE90 does not move.
  Follow-up for the naming lane.
