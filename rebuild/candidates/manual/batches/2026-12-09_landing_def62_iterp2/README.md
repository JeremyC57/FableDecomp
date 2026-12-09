# Landing def62_iterp2 (2026-12-09): 0x005B1AFD's size pragma moves below the fable_map.h include (F61-3)

Agent DEF62 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF62.md`, queue `PRIORITY def62`), coordinator account A. Agent README: AGENT_README.md.

- `batches/2026-12-08_landing_def61_iterp` fixed the iter rows' pragma placement but not 0x005B1AFD (F62-2). This run moves its
  `#pragma optimize("s", on)` below the include. Self, leaf, row bytes and test unchanged.
- pk: the ??9_Rb_tree_base_iterator copy (0x0041C830) goes from NEQ (18 v 22) to EQ; no NEQ left.
- Gates: pre PASS; lander 1 landed; multi-target 21 -> 21; tracker 0 moves; post PASS. No table, catalog, T3 or tracker change.
