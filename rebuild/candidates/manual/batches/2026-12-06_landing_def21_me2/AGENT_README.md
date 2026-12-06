# runs/me2 (DEF21): the rest of the /Os map<unsigned long, CUIState> owner family -- 0x0042ABE1 clear, 0x0042B755 ~_Rb_tree, 0x0042BF35 map()

Three respells, no header, after runs/me1. Each junk stand-in (`?OnKill@T@@QAEXXZ`, `??1list_T_0042b755@std@@QAE@XZ`,
`?map@map_T_0042bf35@std@@QAEPAU12@XZ`) -> the STLport spelling that landed callers ALREADY bind to that address in reloc_bindings
(0x0042CE7A -> clear, 0x0053CD05 -> ~_Rb_tree, 0x0041E6D3 -> map()), which is also what runs/cc emits (DEF20 pk); fable_map.h +
NUISystem_CUIState.h explicit instantiation, `#pragma optimize("s", on)`; 0x0042BF35 needs FABLE_RETAIL_STLP_MAP (the no-argument ctor,
precedents 0x0042BF85 / 0x0056DDC0). STL instance names: descriptive-by-library.

Evidence: strict RELOCATION_MATCH PASS x3, pk 0 NEQ x3, relsym 0, no vtable.
Tests: host models printing the registered PassPatterns (PASS_0042abe1, 0042b755_TEST PASS, 0042bf35_TEST PASS).
TABLE_CHANGES (all witnessed in the run): delete the junk binders `?BuildTreeArray@T@@QAEXPAX@Z -> 0042a1b6` (witness 0x0042ABE1) and
`?_Rb_tree_0042b72b@map_T_0042bf35@std@@QAEXPAD0@Z -> 0042b72b` (witness 0x0042BF35); add the STLport `_Rb_tree(const less&, const
allocator&)` -> 0042b72b (witness 0x0042BF35, call at 0x0042BF44, its only caller; the /Os copy equals retail 0x0042B72B by cmpfull).
0x0042B72B keeps its junk self (it would drag in 0x0042AC52's _Rb_tree_base ctor binder): NAME_FIXES follow-up.
EXPECTED_MOVES (after me1 + me2, relabel applied to the catalog copy): 0x0042ABE1 split_unknown -> agree_std, 0x0042BF35 split_fixable
-> agree_pdb. 0x0042B755 stays split_unknown: the landed 0x0053CB7F still binds it as `?AutoTinyScalarDestructor_0042b755@@YIXPAX@Z`.
land_check pre: only the claim line; rest PASS, stale 0.

Post-table pk (tables after me1 + me2 + cc; evidence/pk_post_*.tsv): 0 NEQ in all three objects, every bound copy EQ (_M_erase,
clear, ~_Rb_tree, the _Rb_tree(comp, alloc) copy at 0x0042B72B). Census (runs/me1/evidence/CENSUS.tsv): 0x0041E6D3 defines all five EQ;
0x00535AB0 / 0x00535AC0 define a 54-byte /O2 map() copy, already NEQ with HEAD's tables (DEBT.tsv, pre-existing, not leaf-called).
