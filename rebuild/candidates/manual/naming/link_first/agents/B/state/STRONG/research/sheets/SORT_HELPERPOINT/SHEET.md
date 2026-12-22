# SORT_HELPERPOINT: the std::sort chain of CVectorMap<unsigned long, C3DHelperPoint>
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 00a33780 ??$__linear_insert@PAU?$pair@KVC3DHelperPoint@@@std@@U12@V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@@std@@YIXPAU?$pair@KVC3DHelperPoint@@@0@0U10@V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@@Z. Element: landed 00A34720 and 00A32340 in the same chain (read).
- 00a340f0 ??$__insertion_sort@PAU?$pair@KVC3DHelperPoint@@@std@@V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@@std@@YIXPAU?$pair@KVC3DHelperPoint@@@0@0V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@@Z. Name already bound by landed 00A34720 (read).
- 00a31280 ??$__unguarded_linear_insert@PAU?$pair@KVC3DHelperPoint@@@std@@U12@V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@@std@@YIXPAU?$pair@KVC3DHelperPoint@@@0@U10@V?$CKeyPairCompareLess@KVC3DHelperPoint@@@@@Z. NOT in the 586 list, claim it: name already bound by landed 00A32340 (read).
- 00a31480 ??$__copy_backward@PAU?$pair@KVC3DHelperPoint@@@std@@PAU12@H@std@@YIPAU?$pair@KVC3DHelperPoint@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z. NOT in the 586 list, claim it: only landed caller is 00A33780 (read).
## Rows to edit (4; symbols, drafts and opt-ins: rows.tsv)
- 00a33780 (home): explicit instantiation of the shared __linear_insert (draft in src/, form of landed 0077E960); strong -> pick-any
- 00a340f0 (home): explicit instantiation of the shared __insertion_sort (draft in src/, form of landed 0077ECB0); strong -> pick-any
- 00a31280 (home): explicit instantiation of the shared __unguarded_linear_insert (draft in src/, form of landed 0077E6A0); strong -> pick-any
- 00a31480 (home): explicit instantiation of the shared __copy_backward (draft in src/, form of landed 008197B0); strong -> pick-any
## Settled, do not decide again
- 00A34720 and 00A32340 are right already: nothing.
## Read or inferred, other groups
- Uncertain point: today's bodies copy the 16 payload bytes word by word through a user copy constructor; C3DHelperPoint from the shared header has an implicit one with a C3DVector inside. If 00A33780 / 00A31280 differ, that is the reason: hand it back, do not add a constructor to the shared class.

STATUS: READY TO TRY (compile the 4 drafts)
