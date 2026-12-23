# K_LEFT_4 std::__destroy_aux of CQuickAccessItemButtonGuiDef: READY, 1 rows; graded and tested 2026-12-23 (SR29)

One name of the original lists, left out of B_RESIZE_2 (landed). No header edit. The row is B's by claim.

- **00450a3c** = `std::__destroy_aux<CQuickAccessItemButtonGuiDef*>(CQuickAccessItemButtonGuiDef*, CQuickAccessItemButtonGuiDef*, const __false_type&)`. Its caller 0047616e `vector<CQuickAccessItemButtonGuiDef>::erase(first, last)` spelled the template on the element (`__destroy_aux<T>(T*, T*, ...)`); STLport 4.6 has it on the iterator (`__destroy_aux<_ForwardIterator>`), as the bound siblings 004da5bd 004da61a 004da636. The body now calls `_Destroy(&*__first)`, as in STLport; _Destroy is force-inlined so that the size-optimised unit keeps the virtual destructor call in the loop.
Copies: the row's own copy of 00450a3c is EQUAL. Two functions are newly emitted, both pick-any at home; selpick 0 STOP, 0 LOOK.
Closes by OPEN.tsv: 00450a3c.

Rows (1):

- 0047616e `<plans>/src4/0047616e.cpp`: RELOCATION_MATCH; test PASS; self stays

Names that become equal to the original (1): 00450a3c.

Lines table: `<plans>/K_LEFT_4_lines.tsv` (1 self, 1 source, 1 test, 1 call, 1 move, 1 stays_open). lmpre.sh: 0 new models, OK. closes.py: no name that is right today becomes split.
