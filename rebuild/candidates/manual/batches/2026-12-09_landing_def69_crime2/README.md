# Landing def69_crime2 (2026-12-09): RemoveApologiseableCrimes and ClearCrimes onto std::set<long>

Agent DEF69 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF69.md`, scope item 1, D-DEF64-5), coordinator account A. Agent README: AGENT_README.md.

- Rows 0x0065CE56 and 0x0065C2D0: the row-local CCrimeSet models are replaced by std::set<long> on stlport/fable_map.h (the landed
  0x0065A7A9 pattern; `_M_node` compared in place, F-DEF64-5). Selves and bytes unchanged. 0x0065CE56's `// Leaf:` line is now the full PDB
  symbol (RN65-1).
- No respell, header, table, T3 or descriptive change; tracker 0 moves. relsym 1 problem at HEAD (a made-up global `_M_increment`
  reference in 0x0065C2D0) -> 0.
- Inherited, accepted: strict HEADER_POLICY with lines identical to HEAD (R-NFB11-3); 0x0065C2D0 keeps the 2 NEQ copies it has at HEAD
  (HasTC 0x004118C0, CVectorMap::LowerBound 0x0040F020).
- Gates: in GATES.txt.
