# Draft: two more label pairs in kit/lmap.py (NOT in the tree)

Main's decision, 2027-01-01: not taken. lmap.py belongs to the gate; the owner allows such changes only when they are necessary, and for C_STRONG_1 this one is not. Main shows it to the owner when ImeUi.cpp as one unit is due.

What it does (lmap.diff against the head 0514253053):
1. A section with no external and exactly one static function at value 0 is keyed by that function's name. At the head it is keyed by its number, so a static function's jump table labels get no partner when it moves into its caller's file (0x00CB2F80).
2. A $T table in a data section other than .xdata$x is mapped by the code field that holds its address, only if both tables are equal in length, bytes and relocations (0x00CB4340, the __try table at 012BFB68).

It makes pairs where none were made, so rows pass that stop at the head. leafeq.py is not changed.

Checked: leafeq PASS for 0x00CB2F80 and 0x00CB4340; two planted wrong tables rejected; maps of 008a86c0 00c1a370 00cb48a0 00cb38e0 00cb2590 0040ec50 0053e880 unchanged; test_lmap_static.py 13/13 (5 fail with the head's lmap.py); test_lmap_goto.py 15/15, test_leafeq_cap_lmap.py 7/7.
Not checked: a full gate run, rows outside this kit.

Test: LMAP_KIT=<this folder> LMAP_COORD=<tree>/tools/decomp_pipeline/linux_lane/lane_tools/coordinator python3 test_lmap_static.py
