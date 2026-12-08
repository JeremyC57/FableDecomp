# runs/mi (DEF55): 0x004292C0 respelt to the STLport `_Rb_global<bool>::_M_increment` (DEF50 NAME_FIXES; scope 2 "0x004292C0")

- Self: made-up free `?CMemoryAllocatorVariableSize_GetNoAllocatedAreas@@YAKPAUNode@@@Z` -> `?_M_increment@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z`,
  the spelling the table already binds here (witness 0x00595222). Ported onto stlport/fable_map.h (its default in-class STLport body) with
  one explicit member instantiation under the row's `/Os` pragma: MATCH (not only RELOCATION_MATCH), strict PASS (HEAD strict was
  LEAF_MISMATCH on the made-up leaf). New test on the shared header (`// Pass: 004292c0_TEST PASS`; gen/mkrun_payload.py takes the pass
  pattern from that line).
- DESCRIPTIVE_NAMES.tsv: one line (one-source:caller-binding; std:: names are in no PDB set).
- No table line, no relabel (the catalog already reads `std::_Rb_global<bool>::_M_increment`; the manifest class column reads
  `std::_Rb_tree_base`), no flags change.
- Gates: relsym 0 problems; ppcheck 2 same; vtgate2 / vtmi OK; pk_all: the object holds only the leaf (HEAD the same); PK_MAIN identical.
  No new binding (the spelling was already bound at 0x004292C0), so the object-level gate is unchanged.
- Tracker: **0 moves** (0x004292C0 stays split_unknown: 22 -> 21 spellings; the other 20 are made-up binder spellings in 20 landed rows,
  listed in NAME_FIXES.tsv as one line).
