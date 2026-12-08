# runs/ib (DEF56): 14 of 0x004292C0's made-up binders call it by its bound STLport spelling (PRIORITY def56)

0x004292C0 is `?_M_increment@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z` (self respelt by DEF55 run mi; table line witness
0x00595222). These 14 landed rows called it by made-up spellings. Each row now includes stlport/fable_map.h with
`FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29` (the existing opt-in that declares the `_Rb_global<bool>::_M_increment` specialisation noinline and
bodiless, as the landed 0x005ACEDA uses it) and calls `std::_Rb_global<bool>::_M_increment((std::_Rb_tree_node_base*)x)`, cast back to the
row's own field type. Nothing else changes: each self, leaf and model stays (the selves are separate naming items: NAME_FIXES).

| row | made-up callee spelling deleted |
|---|---|
| 0x004293DB | `_Helper` |
| 0x0042A0CE | `_RegionExitTextHelper` |
| 0x00578DF1 | `_sub` |
| 0x005BA222 | `_helper_4292c0` |
| 0x00578E02 | `?Helper@@YAHPAX@Z` |
| 0x0059AB5F | `?RegionHelper_4292c0@@YAHH@Z` |
| 0x005B1876 | `_RegionXformPtr` (test rewritten) |
| 0x005B1890 | `_SetMiniMapRegionExitTextOffsetX_helper` (test rewritten) |
| 0x005BA51F | `?RegionExitTextHelper@@YAHH@Z` (test rewritten) |
| 0x005CBF58 | `?Region_ExitTextOffsetX_Alloc@@YAPAXPAX@Z` |
| 0x005B1546 | `_FableRegionXform_5b1546` |
| 0x0042A8BD | `?GetNoAllocatedAreas@@YAPAXPAX@Z` |
| 0x004753B1 | `?Successor@@YAPAUSNode@@PAU1@@Z` |
| 0x00431277 | `?TreeNext_004292c0@@YAPAUSNode@@PAU1@@Z` |

- Tests: three HEAD tests link the row object and stubbed the made-up callee (LINK_FAIL on the first new grade). Rewritten: each walks a
  three-node tree through the row's iterator post-increment with the real STLport body (emitted in the test by taking its address); pass
  pattern `<addr>_TEST PASS` (`// Pass:` line). The other 11 tests are model-only and unchanged.
- TABLE_CHANGES: 14 deletes (target 004292c0, one per witness). No add: the spelling is bound at 0x004292C0 already; the witness stage
  finds no missing pair and derives no add line.
- No T3_PORT_QUEUE line names any of the 14. No header change. No `// Flags:` change (catalog CompilerFlags unchanged for all 14).

## Gates (evidence/)
- Grades: non-strict RELOCATION_MATCH PASS HEAD and new, 14 / 14. Strict: the same verdict per row HEAD and new (RELOCATION_MATCH PASS
  0x004293DB / 0x00578DF1; LEAF_MISMATCH PASS 0x0042A8BD / 0x004753B1 / 0x005BA51F, made-up leaves; HEADER_POLICY the other 9, the same
  SHARED_HEADER_AVAILABLE classes as HEAD). The only WARN change: the 14 RELOC_NAME warnings for the made-up callee go.
- relsym 14 objects, 0 problems. ppcheck 17 same. vtgate2 / vtmi GATE2 OK HEAD and new (all 14).
- pk_all v HEAD: no other symbol in any object except 0x0042A8BD's SELF (as HEAD). No NEQ, no gained copy (the opt-in declares only).
  PK_MAIN.txt: identical against the main repo's bindings.
- Object-level gate: no new binding (the spelling was bound by DEF55 mi; these objects only reference it).
- Tracker (TRACKER_trkrun_ib.txt): 0 moves. 0x004292C0 stays split_unknown: 6 made-up binders remain (run ic: 5 more; 0x005B406D held
  by T3 nf-line, see HELD.tsv).
- Witness: no missing pair, no derived add or slot line. land_check pre: screen OK, stops at the claim line; lcrest PASS.
