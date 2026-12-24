# R1: hand-over (stopped on request, 2026-12-24)
**Counts (1,853 lines, 792 addresses):** READY 0, COMPILED 1,291, NOEDIT 542, HAND 4, OPEN 16.
READY is 0 on purpose: not one of the four checks (used copies, class tables, tests, includers) has been made on the present text. COMPILED = the own function was equal to Fable.exe at its last compile. The old word AGREES is gone; it meant "the landed text already has the settled name, nothing to build" and is now NOEDIT.

**Compile state:** 1,792 rows change in 34 kits (964 on my list, 828 beside it, see OFF_LIST_ROWS.tsv). All were equal at their last compile. For 773 text and headers are unchanged since then; the other 1,019 got a later change of a Leaf line or an included header and must be compiled once more (PLAN evidence; KITS column compile_current). 0x0081B160 is in the tree with an older equal text.

**What closes most:** the kits LISTS, VISITORS, SDK, LIBUSE and GLOBALS (sound and PKC library), then STL and OWN.

**Patches** apply to 56cd0826ed in the order of KITS.tsv, after NE4's six kits (A) and B_LIBPK_1 (C, as C_LIBPK_1). Checked: applied in this order they give exactly my tree. R1_HEADERS_1 comes first for every kit; 18 of its files stand on those foreign kits (BLOCKING_FILES.tsv). Not tested against the present FullDecomp-C; three row files changed in both: 00567d00, 00567fc0, 00aae090.

**Pitfalls**
- 27 new headers, 1 deleted, 68 changed (all opt-ins off by default). 29 rows broke with the new headers and the old text; they are in R1_HEADERS_1. That list is older than the last headers, so more rows can break.
- Some rows need other CompilerFlags in the manifest (KITS column flags_to_change, flags_own.tsv).
- The descriptive lines in blocks/ need a look: 44 carry the SDK as basis, 1,185 are best guesses with only the old name as note (73 of them use a GameCODA class name without a byte proof).
- Tests: an older run of 1,346 tests gave 120 not passed: 101 do not compile, 10 do not link, 9 fail (TESTS_NOT_PASSED.tsv). Tests were not adapted.

**Not done:** the four checks; the move to the present head; the SDK family (SDK_NAMES.tsv: 108 names, 95 by bytes, 8 by relocation, 5 by order; 0x00C52A80 fits two names); the byte search in the other SDK libraries; the 380 rows of R2 (not started); a hand check of 20 random edits; holder per row in 0x00C00000-0x00CCFFFF (the column still shows the holder of the list).

**Incident:** on 2026-12-24 04:59-05:05 UTC a script of mine changed 27 row files in the shared read-only tree. I restored them from HEAD and the coordinator verified it; every script now stops when its target is outside r2/R1. One hung compile of mine was killed by its PID, and this folder was at 745 MB for a time (limit 500).
