# Tool patch: a typed-in address becomes a symbol (NUMBER_SYMBOL.tsv)

Base 7b8a205111. `git apply number_symbol.patch`. No landed row changes.
- New: `coordinator/kit/number_symbol.py` (the rule; its header lists the five conditions), `naming_batch/test_number_symbol.py`.
- Changed: `leafeq.py` (`--number-symbol`), `land_check.sh` (step 7d and the helper list), `respell_batch.py` (such a row needs no rename pair; missing table lines are added).
- `mutate.py COPY_OF_lane_tools` switches each condition off in turn; every one of the 31 changes makes the test fail.
- Also mended: step 7d split the path of Fable.exe at its spaces, so a kit with LEAFEQ_SITE.tsv would have failed in this container. It now uses a link without spaces.
