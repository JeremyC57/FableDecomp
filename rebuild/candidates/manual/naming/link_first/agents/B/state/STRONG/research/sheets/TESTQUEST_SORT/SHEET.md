# TESTQUEST_SORT

## Names
- All five are the STLport insertion sort of CTestQuest with CTestQuestNameCompare (Ego_r class names; /Gr algorithm templates in namespace std):
- 00623390 std::__copy_backward<CTestQuest*, CTestQuest*, int>; 00624760 std::__linear_insert<CTestQuest*, CTestQuest, CTestQuestNameCompare>; 00623e90 std::__unguarded_linear_insert<the same>; 00624c90 std::__insertion_sort<CTestQuest*, CTestQuestNameCompare>.
- Second source for 00623e90 and 00624c90: landed 00624330 and 00624f60 already bind exactly these spellings.

## Rows to edit (symbols, recipe path and opt-ins: rows.tsv)
- 00623390 (recipe that graded: /opt/fable_lane/p9_b5/handoff_TESTQUEST/src/00623390.cpp): use the recipe.
- 00624760 (recipe that graded: /opt/fable_lane/p9_b5/handoff_TESTQUEST/src/00624760.cpp): use the recipe.
- 00623e90 (draft, NOT compiled: /opt/fable_lane/sr/sheets/TESTQUEST_SORT/src/00623e90.cpp): replace the whole file body by one explicit instantiation (FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY has the same body as the row). [no claim line yet: claim it]
- 00624c90 (draft, NOT compiled: /opt/fable_lane/sr/sheets/TESTQUEST_SORT/src/00624c90.cpp): replace the whole file body by one explicit instantiation (FABLE_RETAIL_STLP_INSERTION_SORT_BODY). It then calls 00624760 by its new name; leave FABLE_RETAIL_STLP_SORT_INTERNALS off so that __linear_insert stays declared only. [no claim line yet: claim it]

## Settled: do not decide again
- Sheet TESTQUEST is another group (vector<CTestQuest>::operator= 00624a30 and the CTCInventoryQuests rows): no row in common. B_TESTQUEST_1 holds 004a89d0 and 004adf40: no row in common either. Any order.
- All four go in one kit: each one's old name is bound by the next.
- The homes are explicit instantiations of shared-header templates, pick-any, outside rule 3.

## Read or inferred
- Read: sources, recipes, header bodies at fable_containers.h 3056-3096, both indexes.
- 00623390 and 00624760 graded on 5d16e89af8 plus the header stage. Inferred: that the other two match; both bodies are the header's word for word.

STATUS: READY TO TRY (compile 00623e90 and 00624c90 from src/)
