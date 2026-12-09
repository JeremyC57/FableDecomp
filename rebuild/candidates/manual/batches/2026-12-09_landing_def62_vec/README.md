# Landing def62_vec (2026-12-09): the CThingMapCell vector unit moves onto the shared STLport vector (H61-1)

Agent DEF62 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF62.md`, queue `PRIORITY def62`), coordinator account A. Agent README: AGENT_README.md.

- Rows (4): 0x0085D6C0 fill, 0x0085E6C0 _M_fill_insert, 0x0085DC30 uninitialized_fill_n, 0x0085DBD0 __uninitialized_copy, all over
  NThingMap::CThingMapCell, on stlport/fable_containers.h + engine/NThingMap_CThingMap.h; selves respelt from made-up / placeholder spellings.
- Catalog: CompilerFlags `/O2 /Oy /W3 /Gr` on all four (CATALOG_CHANGES.tsv; one /Gr retail unit, as the landed vector unit 0x00770990;
  without /Gr 0x0085E6C0 is DIFFER 253 v 272). Applied before the land step.
- Table: 4 lines respelt (delete + add), witness 0x0085E6C0; no add pair was already in reloc_bindings. No header change.
- Gates: pre PASS; lander 4 landed; multi-target 21 -> 21; tracker exactly the 5 expected moves (incl. 0x0085E2F0, whose binding was
  respelt); pk 0 NEQ; re-witness 4 of 4; post PASS.
