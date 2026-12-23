# Tool patch: a typed-in address becomes a symbol (NUMBER_SYMBOL.tsv)

Base 7b8a205111. `git apply number_symbol.patch`. No landed row changes.
- New: `coordinator/kit/number_symbol.py` (the rule; its header lists the five conditions), `naming_batch/test_number_symbol.py`.
- Changed: `leafeq.py` (`--number-symbol`), `land_check.sh` (step 7d and the helper list), `respell_batch.py` (such a row needs no rename pair; missing table lines are added).
- `mutate.py COPY_OF_lane_tools` switches each condition off in turn; every one of the 31 changes makes the test fail.
- Also mended: step 7d split the path of Fable.exe at its spaces, so a kit with LEAFEQ_SITE.tsv would have failed in this container. It now uses a link without spaces.

# Tool patch 2: a class table the row's object defines (class_table.patch, on top of number_symbol.patch; NOT IN USE)

Owner, 2026-12-23: "Allow class table if you are pretty sure retail did it that way". `git apply number_symbol.patch && git apply class_table.patch`. No landed row changes.
- NUMBER_SYMBOL.tsv gets an optional fifth column `evidence`. A `??_7` line needs it: the address of the deleting destructor in Fable.exe that calls the row. Other lines must leave it empty.
- The rule stands in number_symbol.py, header, 5b. One form only (every instruction of the deleting destructor is compared); everything else is refused.
- Gate: step 7d hands step 6's vtgate2 output to leafeq (`--class-table`). Builder: class_table_option runs vtgate2 itself against the tables as the kit leaves them.
- Tests: 44 in test_number_symbol.py. `ct_mutate.py COPY` loosens 43 conditions; the tests catch every one.
- Tried on 0x00C1FEA0 and 0x00C1FEF0 by hand (trial_00c1fea0.cpp.txt): ordinary destructors give retail's 14 bytes, vtgate2 OK, leafeq PASS. Six names were handed to vtgate2 for the trial; the ITEM_TABLE kit has to give them for real.
- Not done: a whole respell_batch build and a whole gate run with such a row.
