# Landing def65_hover4 (2026-12-09): CRadialArea::IsPosInArea and the two hover __find_if instances on shared headers (beh71 rest)

Agent DEF65 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF65.md`, queue `PRIORITY beh71`), coordinator account A. Agent README: AGENT_README.md. hover4 and hover5 landed in one template run (claim DEF65d) on hover5's header, a superset of hover3's.

- Body re-ports, selves unchanged: 0x008EA3F0 `CRadialArea::IsPosInArea`; 0x008EBB50 and 0x008EBC90, the two `std::__find_if` instances over
  CHoverState (now explicit instantiations from stlport/fable_algorithm.h).
- **RN65-1 (coordinator, 2026-12-09): the `// Leaf:` line of 0x008EBB50 / 0x008EBC90 is set to the full symbol at landing.** The handed-back rows
  kept the truncated prefix the landed rows had, which strict leaf grades LEAF_MISMATCH; with only that comment line changed, the agent graded
  all three rows strict RELOCATION_MATCH PASS (evidence/ALT_FULL_LEAF.txt). The landed sources carry the full line.
- No table, self, catalog or T3 change; no new opt-in. Tracker: 0 moves, as expected.
- Gates: pre PASS; lander 3 landed, 0 held; multi-target 21 -> 21; pk --leaf OK (0 NEQ); re-witness 3 of 3, control 1 of 1; post PASS.
