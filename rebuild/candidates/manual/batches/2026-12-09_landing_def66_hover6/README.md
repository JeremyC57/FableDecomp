# Landing def66_hover6 (2026-12-09): seven hover STL / helper rows on the shared headers (beh71 rest)

Agent DEF66 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF66.md`, queue `PRIORITY beh71`), coordinator account A. Agent README: AGENT_README.md.

- Body re-ports, selves unchanged, as explicit instantiations over `engine/NCreatureMode_CModeHoverBase.h` and `stlport/fable_containers.h`:
  0x008EC1A0 vector<CHoverState>::push_back, 0x008EC070 _M_insert_overflow, 0x008EBA90 __uninitialized_copy, 0x008EBF30 list erase,
  0x008EBF90 list push_back, 0x008EBE90 CCountedPointer<CHoverAnim>(T*), 0x0073D630 ~CCountedPointer<CHoverAnim>.
- Strict: 7 PASS (at HEAD 0x008EC070 / 0x008EBA90 were LEAF_MISMATCH and 0x008EBF90 HEADER_POLICY). Two `leaf_given` lines became full symbols (RN65-1).
- No table, header, T3 or catalog change. Tracker: 0 moves, as expected.
- Gates: pre PASS; lander 7 landed, 0 held; multi-target 21 -> 21; pk --leaf OK (1 NEQ debt line, 0x008EBE90's inline DeleteData copy v 0x008EBDD0,
  also NEQ at HEAD); re-witness 7 of 7, control 4 of 4; post PASS.
