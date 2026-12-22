# CITEM

## Names
- 005c1121 std::fill<CItem*,CItem>, 005c135e std::__copy_backward<CItem*,CItem*,int>: STLport 4.6 _algobase.h; both are called by vector<CItem>::_M_fill_insert 005c2831 (read).
- 005c1489 std::__copy_backward_ptrs<CItem*,CItem*>(..., __false_type): calls 005c135e and has the form of the landed siblings 0048563d 00470e6d 00476497. No direct retail caller, so the element type rests on 005c135e (inferred).
- 005c2831 std::vector<CItem>::_M_fill_insert, QAE: landed 005c2a13 already binds this spelling.

## Rows to edit (rows.tsv has symbols, recipe path and opt-ins)
- 005c1121: new self (landed name reads the assignment loop as a destroy); explicit instantiation; strong -> pick-any
- 005c135e: new self with the real element type; explicit instantiation; pick-any
- 005c1489: new self; explicit instantiation; strong -> pick-any; its callee 005c135e gets the right name
- 005c2831: new self; ported from the row-local CItemVector model to the shared STLport and engine/NInventory_CTCInventoryBase.h; binds 005c1121 and 005c135e right

## Header edits (from SR14/recipes/headers.patch; take only these files)
- none: only opt-ins that are at HEAD

## Settled, do not decide again
- Explicit instantiation of a shared-header template is outside rule 3 and allowed.
- All four rows go in one kit: 005c2831 and 005c1489 emit copies of the others.
- No landed row outside the kit defines any of the four new names.

STATUS: READY (all four RELOCATION_MATCH, all gained copies IDENTICAL to their homes by full.py; gate and behaviour tests not run)
