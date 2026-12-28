# C_GETSUBDEF_3 (lane 3), 28 December
- C_GETSUBDEF_1 has landed; PIN and wt_cb3_t at 6abb1be221. BASE.tsv holds at that head (18 of 18 ok).
- All checks on that head passed once (sh2/g3d, 6b clashes 0). Then local classes were replaced by shared headers in 8 rows (hn/gs3/var.py, adopt.py; sources before: hn/gs3/before), each EQUAL in a single compile. All checks again: `chkkit.sh C_GETSUBDEF_3 sh2/g3e nohdr`, end word sh2/g3e/done. The header diffs and off.out of sh2/g3d stay valid (0 readers differ).
- `sd6b.out` reads an old tree (wt_gen) and shows clashes with 005cbc36 that are gone; only `sd6b_t.out` counts.
- Tests: hn/tests7.py (old text hn/tests7.before_swarm.py) -> hn/mkt.py; 0041e6d3 by hn/own_0041e6d3/make.py (landed logic test + own-object test; mkt.py does not write it), its error control rt41.sh.
- rt2 command: swarm/state/rt2_C_GETSUBDEF_3.sh OUT [rows]. Head pairs: sh2/hp_C_GETSUBDEF_3 (HEAD_PAIRS.tsv, HEAD_PAIRS_CONTROL.txt go into the kit's logs after the build).
