# From main, 2026-12-24, read this first when you wake
1. Your question on class tables: your rule is right (no worse than the landed text, a table that is new in the unit must be right). The gate works the same way: a wrong slot that stood there before needs a line in VT_ACCEPT.tsv. So give each READY line with a wrong slot left a note with table and slot, and it counts as open work, not as done.
2. No line is READY before (a) its used copies are compared with R5's full list, (b) the 41 rows without an object are compiled again, (c) the patch is tried on the present FullDecomp-C. Until then the state is COMPILED.
3. OPEN needs a reason: "not looked at yet" or the exact question.
4. 0x0077C4D0, 0x0077BEC0, 0x007A6760: write the patches in the pick-any form; A has granted the two lines.
