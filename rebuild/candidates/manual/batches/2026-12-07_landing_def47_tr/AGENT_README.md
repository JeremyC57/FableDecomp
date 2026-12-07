# runs/tr (DEF47): the made-up selves of map<unsigned long,long>'s tree owners 0x004507A1 (_M_erase) / 0x00451046 (clear) (scope 3)

Two respells onto stlport/fable_map.h, no header change. Independent of the other runs.

| row | was | now (template structure) |
|---|---|---|
| 0x004507A1 | `?BuildTreeArray@CTreeWalk@@QAEXPAVTreeNode@@@Z` (made-up row-local class) | `?_M_erase@?$_Rb_tree@KU?$pair@$$CBKJ@std@@..@AAEXPAU?$_Rb_tree_node@..@Z` |
| 0x00451046 | `?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z` (made-up self shared by ~170 addresses, T3 flatten2) | `?clear@?$_Rb_tree@KU?$pair@$$CBKJ@std@@..@QAEXXZ` |

Explicit instantiations of the plain fable_map.h members under `#pragma optimize("s", on)` (the sd ~_Rb_tree form); both matched on the first
compile. Both spellings are already bound at these addresses by landed rows (0x00AD94F0 / CVertexGroupBlock family for _M_erase, 0x005D8561 and
0x004518E1 for clear), so the respell adds no new address mapping for any landed pick-any copy: no new R41-1 exposure.

## Tables
- Deletes: `?BuildTreeArray@CTreeWalk@@..` -> 004507a1 (witness 004507a1: the old self's recursion binder) and `?FreeThing@@YGXPAX@Z` -> 004507a1
  (witness 00451046). No add: every (spelling, target) pair the new objects reference is already in the table.
- relabel: `std::_Rb_tree<..>` / `_M_erase`, `clear`.
- T3: flatten2 0x00451046 (repo line 1454) holds the clear row. The cluster has one flatten2 line per member (lines 1449-1460 for the 0045..
  rows), so this one retires with the respell (`T3_PULL.tsv`): the row no longer defines the shared made-up symbol.
- 0x004507A1 keeps two made-up binders (`?EraseSubtree@CRetailTree@@` witness 00ad90c0, `?_M_erase@CGroupToIndexMap@@` witness 00ad9b20):
  NAME_FIXES; it does not move.

## Gates
- Grades: both RELOCATION_MATCH PASS non-strict and strict headers + strict leaf (HEAD: LEAF_MISMATCH / HEADER_POLICY).
- relsym 0 problems; pk_all: gained copies EQ or NOADDR.
- Tracker: exactly the 1 move in EXPECTED_MOVES.tsv (0x00451046 split_unknown -> agree_std). Multi-target symbols: no rise (runs/MULTI_TARGET_COUNT.txt).
- Witness (all six runs): 32 of 32 table lines reproduced, 0 missing pairs.
- land_check pre (stock): stops at the missing DEF47 claim line; lcrest with REL=flatten2 PASSes.
