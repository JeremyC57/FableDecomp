# THINGLIST_004FE030

## Names
- 004ab490 std::_List_base<CThing*>::~_List_base: home right and pick-any, not edited; four landed binders right; its jump twin 004ac050 is ~list (sheet LISTDTOR, the rule).

## Rows to edit (rows.tsv has symbols, recipe path and opt-ins)
- 004fe030: row-local CThingList (with a strong stand-in ~CThingList) and the row-local std::vector<CCharString> replaced by the shared STLport list and vector; binds 004ab490 right

## Header edits (from SR14/recipes/headers.patch; take only these files)
- none; the recipe uses FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE, which is at HEAD

## Settled, do not decide again
- The other rows that define the stand-in ??1CThingList@@QAE@XZ are not needed here: 004b26b0 (sheet GETALLTHINGS_004BAA50), 00944e80 (B_LISTSWAP_1), 0063e950 (open: its trial gains a differing copy of 0063ef50, whose home is strong), 006ac140 (nobody has it).
- 005064c0 has a differing copy of 004ab490 under the right name (58 v 62 bytes): landed debt, unchanged.

STATUS: READY (004fe030 RELOCATION_MATCH, both gained copies IDENTICAL by full.py; gate and behaviour test not run)
