# strongdef_check.py: a unit is followed through every step

Patch `strongdef_chain.patch` (`patch -p1`): coordinator/kit/strongdef_check.py and the new test_strongdef_chain.py (5 tests, no compiler).

**Problem.** Step 6b treats a row that only includes another row's file as part of that row's unit (one object). It followed one step only. In B_REVERB_3A the row
0x00C698D0 becomes a thin row of 0x00C6A650, and its landed funclet row 0x012164E0 includes the file of 0x00C698D0. All three are one unit, but the funclet's unit was read as
0x00C698D0 and the home's as 0x00C6A650, so the unit's own object counted as a second strong definer: 634 stopping lines, all of this kind.
The kit cannot avoid it: funclet_row.py requires that a funclet row includes the parent named in its comment.

**Change.** `U(x)` follows the include or OPTION_S pairs to the end, with a stop for a cycle. A row with one step or none gets the same answer as before. The check can only
become quieter for rows that are compiled as one unit; two different units stay two definers (test_other_unit_stays_apart).
