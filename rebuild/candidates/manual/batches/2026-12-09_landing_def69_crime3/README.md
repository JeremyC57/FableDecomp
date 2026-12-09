# Landing def69_crime3 (2026-12-09): the set erase / equal_range rows and their two users onto the shared headers

Agent DEF69 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF69.md`, scope item 1, D-DEF64-4 / -6), coordinator account A.
Agent README: AGENT_README.md.

- 0x00639250: self respelled to the `_Nonconst_traits` iterator spelling of `equal_range` (the one its binder line already had: one name
  at the address now). 0x00639590: self unchanged; it had no self_symbols line, one is inserted. Both moved from row-local namespace std
  onto stlport/fable_map.h (explicit instantiations).
- 0x0065C146 RemoveCrime on std::set<long>; 0x006BBE30 SetTimeAsStopped on engine/CGameTimeManager.h (FULL branch) with
  StopTimeIndexes.insert / erase. No header change.
- Table: 3 deletes (made-up `CCrimeSet::erase`, `CStopperSet_006bbe30::Erase` / `Insert` binder lines) + 1 add (the erase(key) self
  spelling at 0x00639590).
- Source style note: 0x0065C146 ends with `#pragma optimize("", on)` after its size-optimised body, with the STLport includes before the
  pragma lines; that is what makes the instantiated tree members compile as retail's (GOTCHAS line added). Plain C++, purity genuine.
- Inherited, accepted: 0x0065C146 strict HEADER_POLICY as at HEAD (R-NFB11-3); its one NEQ copy (HasTC) is HEAD's.
- Gates: in GATES.txt.
