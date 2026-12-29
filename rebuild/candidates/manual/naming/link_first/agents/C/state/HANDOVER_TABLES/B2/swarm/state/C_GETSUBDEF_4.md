# C_GETSUBDEF_4 (lane 3), CURE begun 29 December 08:35: JOINT KIT of 20 rows as ordered 07:48 (yes file). Nothing built
- Old state of the five rows: lanes/CB3/gs4/state_0745.md. Texts of the 15 new rows: lanes/CB3/gs4/j/{base,src,patch} (base = C_NCURE_17's prepared text, HEAD for 005e4430 005b43a2 00706b50). All 15 compile, own bytes EQUAL, lookups equal to their homes, one shared body.
- Next: tests with 0x5A fill, wide control (gs4/rt3.py), in/C_GETSUBDEF_4 to 20 rows, chkkit, joint 6b, README.
- 08:55 clock: in/C_GETSUBDEF_4 holds 20 rows (old five: gs4/in5). Tests: gs4/fill.py (five + 005b43a2), gs4/better.py (12 tests of C_NCURE_17, made from its tests: run it again when they change), gs4/tests2.py + mkt2.py (new: 00706b50 005e4430). NEVER run gs4/mkt.py now (it would write the old tests; gs4/chkkit20.sh leaves it out).
- Control gs4/rt3.sh OUT ROWS (OBJS=folder; ONLYRUN=1 = tests only); logs gs4/r_*.out. All checks: gs4/chkkit20.sh C_GETSUBDEF_4 sh2/gs4b.
