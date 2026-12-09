# run crime2 (agent DEF69, 2026-12-09): ClearCrimes and RemoveApologiseableCrimes walk std::set<long> (PRIORITY nfb21, D-DEF64-5)

HAND_TABLE_CHANGES is empty. No table, self, header, test, relabel, T3 or descriptive change. Rows: 0x0065CE56, 0x0065C2D0 (both A's landed rows;
checked 2026-12-09 against UNMATCHED_ROWS.tsv, the B pools in pending/2026-12-09_b_authoring, batches/*acctB*/rows.txt and T3_PORT_QUEUE: no hit).

| row | self | what |
|---|---|---|
| 0x0065CE56 | unchanged `?RemoveApologiseableCrimes@CTCVillage@@QAEXJ@Z` | row-local CCrimeSet / SCrimeIterator / SRbNode -> `std::set<long>` (stlport/fable_map.h, FABLE_RETAIL_STLP_SET + FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29); `// Leaf:` was the bare `RemoveApologiseableCrimes`, now the full symbol (RN65-1) |
| 0x0065C2D0 | unchanged `?ClearCrimes@CTCVillage@@QAEXXZ` | row-local CCrimeSet / CCrimeSetIterator / _Rb_tree_node_base and the made-up global `?_M_increment@@YAPAU_Rb_tree_node_base@@PAU1@@Z` -> `std::set<long>`; the increment now binds the table spelling of 0x004292C0 |

Names (read in ghidra_out/egor_pdb_names.tsv and fablewin_pdb_names.tsv, 2026-12-09): both selves are in both PDB name sets.
Both rows compare `it._M_node != last._M_node` (F-DEF64-5, as the landed 0x0065A7A9): no `??9_Rb_tree_base_iterator` copy is emitted (checked with nm on
the new objects: none).

## Gates (evidence/)
- Non-strict: both RELOCATION_MATCH PASS at head, new and after. Strict: HEADER_POLICY at head and new, lines identical (row-local class models; R-NFB11-3).
- relsym: HEAD 1 problem (0x0065C2D0's made-up global _M_increment had no table line), new and after 0 problems.
- pk (worktree tables and main tables + run): 0 gained NEQ. 0x0065C2D0 keeps its 2 HEAD NEQ lines (HasTC 0x004118C0, CVectorMap::LowerBound 0x0040F020: inherited).
  Gained copies are all NOADDR inlines (set / tree const begin / end, the const iterator's ctor / * / ++).
- postsim 0 holds; purity genuine / genuine; passchk 0 bad; ppcheck 2 same; vtgate2 / vtmi OK; land_check pre PASS, rest PASS; witness 0 rows with a missing pair.
- Tracker (main, fresh before): 0 moves, as EXPECTED_MOVES.tsv (empty).
