# VECTOR_ASSIGN_DEFS
(SR18, reading only: nothing was compiled by me. "read" = seen in a source, table or existing object; "inferred" is said. Grades are main's WAVE2 screen, RELOCATION_MATCH on the landed B_STRONG_HDR_1 headers.)
Tables: respell_batch writes self_symbols, reloc_bindings, catalog and manifest; tables.tsv is the check list. LABELS.tsv stays empty. Behaviour tests of a row whose self changes still declare the old name: update them (kit_tests.py).
## Names
- Callers 0046ed15, 0047832d, 0047857d, 004788ca are `std::vector<T>::operator=` for CQuickAccessItemButtonGuiDef, CAppearanceModifierScalingDef, CAbilityTrackDef, CAbilityTrackLevelDef. Sources: PDB name sets; landed 0046ce2d and 00478132 bind them.
- 00450a3c `std::__destroy_aux<CQuickAccessItemButtonGuiDef*>(.., const __false_type&)`: STLport _construct.h; the callers' form. 00450ab2, 00450ace, 00478751 already carry the right name.
- 0046efb8 `std::__copy_ptrs<const CQuickAccessItemButtonGuiDef*, CQuickAccessItemButtonGuiDef*>`. New: 0046efb8 and 004761aa hold the SAME self at HEAD. 0046efb8 is called only by operator= 0046ed15 (const source), 004761aa by erase 0047616e (non-const); so the const form is 0046efb8's (read: the callers; inferred: the const).
STLport names are in no PDB set: descriptive_names lines, basis `one-source:caller-binding`.

## Rows to edit (8)
- 00450a3c: sr/SR7/try/00450a3c.cpp (explicit instantiation of the shared STLport body; strong -> pick-any, outside rule 3 and allowed).
- 0046ed15, 0047832d, 0047857d, 004788ca: sr/SR7/recipes/<addr>.cpp. The invented classes Vector<T> and EmptyTag go.
- 0046efb8 (claim): in the explicit instantiation line only, `first` and `last` become `const CQuickAccessItemButtonGuiDef*`; Leaf line.
- 0047616e (claim): its local `template <class _Tp> void __destroy_aux(_Tp*, _Tp*, const __false_type&)` (declaration and body) takes the iterator as template argument: `template <class _ForwardIterator> void __destroy_aux(_ForwardIterator, _ForwardIterator, const __false_type&)`, with the loop variable of that type. Bytes of the row must not change.
- 0047889d (claim): replace `struct CAbilityTrackLevelDefVector` by `std::vector<CAbilityTrackLevelDef>` with FABLE_RETAIL_STLP_VECTOR_ASSIGN, in the way landed 00478132 does it. Only the callee name changes.

## Settled
- 0046ed15's copy of 00450a3c is IDENTICAL to the SR7 home object (read). After the edit compare 0047616e's copy with the home: it must be IDENTICAL.
- Copies of 00450ab2 and 00450ace in 0047a03c and 0047a452: IDENTICAL.
- A holds 004532c3 0046ee0a 00478469 004786ac 00478a02. Their wrong selves and wrong bindings stay; the callers bind 0046ee0a, 00478469, 004786ac, 00478a02 as `vector<T>::_M_clear`, two of these as new bindings (rows.tsv, `callee home`). Tell A.
- 00476123 binds 0047616e by a stand-in at HEAD: leave.

STATUS: READY TO TRY (compile 0046efb8, 0047616e, 0047889d)
