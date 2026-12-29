# C_GETSUBDEF_3 (lane 3), 29 December, 00:10: READY TO BUILD, nothing built
- Base 6abb1be221 (PIN, holds C_GETSUBDEF_1). BASE.tsv: 18 of 18 equal at that head.
- Input lanes/CB3/in/C_GETSUBDEF_3, README lanes/CB3/sh2/README_C_GETSUBDEF_3.md, header diffs swarm/hdr/C_GETSUBDEF_3 (text as in in/KIT/hdr since 20:42).
- Checks on the final sources: sh2/g3f (all parts; done); header readers sh2/g3d/off.out; tests d1/pt_C_GETSUBDEF_3.log; error control sh2/g3e/rt2.out, sh2/g3f/rt2_1f30.out, hn/own_0041e6d3/rt41.out; used copies sh2/ut3_n.out and ut3_h.out; HEAD pairs sh2/hp_C_GETSUBDEF_3.
- `sd6b.out` in these folders reads an old tree (wt_gen): its clashes with 005cbc36 are void, `sd6b_t.out` counts.
- Tests: hn/tests7.py -> hn/mkt.py; 0041e6d3 only by hn/own_0041e6d3/make.py (landed logic test + own-object part).
- Eight rows use shared headers in place of local classes now (sources before: hn/gs3/before; list and what stays: README section 3).
- FINISH: ticket lane3; start sh2/afterg3.sh (written, never run) as in HOWTO step 7; read C_GETSUBDEF_3.pk5.txt; fill @BUILT@ in the README; put HEAD_PAIRS.tsv and HEAD_PAIRS_CONTROL.txt from sh2/hp_C_GETSUBDEF_3 into the kit's logs; close.sh; give the ticket back.
