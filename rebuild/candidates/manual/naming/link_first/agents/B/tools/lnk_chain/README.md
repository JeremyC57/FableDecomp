# land_check.sh (steps 7, 7b) and lnk_gained.py: a unit is followed through every step

Patch `lnk_chain.patch` (`patch -p1` from the repository root): coordinator/kit/land_check.sh (`onetu`), coordinator/kit/lnk_gained.py (`key`) and the new test_lnk_chain.py
(7 tests, no compiler and no linker; four of them fail on the old text).

**Problem.** The same one-step reading as in strongdef_check.py. Both places map a row to its unit through OPTION_S.tsv, one step only. In B_REVERB_3A eight landed funclet rows
include a file that becomes a thin row of the units 0x00C6A650 and 0x00C75980. `onetu` therefore put 12 objects into the owner link instead of 4, and five strong names of one
unit read as "owner ports gain LNK2005" (step 7b). Steps 1 to 7a, 7c and 7d of that gate passed.

**Change.** Both loops follow every step, with a stop for a circle. One step or none gives the same answer as before. A second definer in another unit still counts
(test_a_real_second_definer_counts, test_a_new_clash_counts).

**Tried** on the stopped gate's own objects, outside the gate: 4 objects, link rc 0, 0 LNK2005 lines, 0 gained.
