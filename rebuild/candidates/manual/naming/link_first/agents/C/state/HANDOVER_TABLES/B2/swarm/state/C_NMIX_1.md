# C_NMIX_1, state (prepare step)
- Input lanes/CB3/in/C_NMIX_1: 57 src, 57 tests, 3 headers (text as accepted), all tables. Do NOT run nm1/gen.py rows.py more.py com.py plat.py four.py again: sources were edited by hand since (thin.py and gtests.py, tables.py may be run again).
- Tests: hn/tests8.py (30, through hn/mkt.py), nm1/gtests.py (27: 12 g_pSal rows, CreateRenderer + 14 thin rows). No MODEL_TESTS line.
- Class tables with the kit's bindings: nm1/vtk.sh -> nm1/vtk.out (vtpre alone says STOP for 00c70120 1d0 a30 b00 bb0 1400: no RTTI, the name is bound only by the kit's own lines).
- Control of unwind and constructor rows: nm1/funct.py -> nm1/funct.log. rt2 with the kit's headers: nm1/rt.sh LOG ROWS.
- Running: sh2/chkkit.sh C_NMIX_1 sh2/m1 (ends with sh2/m1/done, done3)
- 22:45: rt2 all in nm1/rt_all.log (objects nm1/robj); open: SetPosition test 00c708a0/00c71270 fails on the share compare (x87), tests of the older g_pSal rows have weak spots; chkkit still running (sh2/m1)
- 22:58 head moved to 6abb1be2; nm1/again.sh runs everything again (sh2/m2, nm1/rt_*.log, vtk.out, funct.log, hp.log; end word AGAINEND in nm1/again.log)
- 23:20 SetPosition test mended (float rounding); chkkit at the new head good (sh2/m2); rest of again.sh runs
- 23:30 again.sh done; nm1/last.sh runs (tests once more, controls, used copies): nm1/last.done
