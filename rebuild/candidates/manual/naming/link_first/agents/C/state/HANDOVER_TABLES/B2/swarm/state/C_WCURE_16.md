# C_WCURE_16 (lane 3), step PREPARE. Base a682da34d1
- Input: lanes/CB3/in/C_WCURE_16 (src 79, tests 79, hdr, tables). README: lanes/CB3/sh2/README_C_WCURE_16.md (marks @HEADER@ @CONTROL@ @CHECKS@ @LOCAL@).
- Work: lanes/CB3/wc16. gt.py = generator of the 62 script tests (probe finds scenarios, emit writes the test), cover.py = adds scenarios for errors not noticed, ctl.py = error control in the linked test, gp.py = 16 predicate rows, ge.py = 00eaed90, full.sh ROW.. = all of it for the rows, full.out = its log, own.py = own bytes, chk16.sh = the checks of chkkit (log sh2/c16, d1/chk_C_WCURE_16.out).
- Measured: own bytes equal 79 of 79; nameonly: 0 name-only, 79 other; used copies that differ 151 -> 26 (new 0), unused 45 -> 12 (new 0); includers 0; class tables OK in all.
- Header: two switches, off by default: FABLE_RETAIL_MEANBANDIT_PREDICATE_DTOR_CALLED (00ef4320), FABLE_RETAIL_CVILLAGER_CRATE (C_NHEAD_1). Diff in swarm/hdr/C_WCURE_16.
- Question to main: 00e801a0 is not on the MAY list of home_change.py (evidence in the README).
