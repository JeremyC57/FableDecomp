# C_WCURE_16 (lane 3), step PREPARE done, 29 December, base 6abb1be221
- 78 rows (00eb2140 left the kit, BACK.tsv; 00e801a0 keeps HEAD's text with one switch, BACK.tsv).
- Input: lanes/CB3/in/C_WCURE_16 (src 78, tests 78, hdr 1, tables, CONTROL.tsv, TRIES_00ef4320.tsv, logs/). README: lanes/CB3/sh2/README_C_WCURE_16.md, only BASESHA and GATEDSHA open.
- Open before the build: main's word on the tries for 00ef4320 (swarm/hdr/C_WCURE_16/TRIES_00ef4320.tsv, 45 forms, only the text of the diff has both right). If it is refused: take 00ef4320 out (rows.txt, MODEL, BASE, src, tests, the switch in the header, README sections 2 and figures), nothing else stands on it. FABLE_RETAIL_CVILLAGER_CRATE is accepted; C_NHEAD_1 waits for it.
- Measured at the base: own bytes 78 of 78; used copies that differ 150 -> 27, new 0; unused 45 -> 12, new 0; clash pairs 0; step 6b trial 0 clashes; call targets NEW 0; callers 0; includers 0; header readers 26, 0 differ; class tables 0 wrong slots; kit_tests 0 not PASS, all need the own object; error control 11,270 / 10,278.
- Logs: lanes/CB3/sh2/c16, d1/chk_C_WCURE_16.out, d1/pt_C_WCURE_16.log, wc16/full*.out (error control), wc16/mb*.out (tries).
- Tools: wc16/gt.py + cover.py + ctl.py (script tests: probe, emit, control; full.sh ROW..), gp.py (predicate rows), ge.py (00eaed90). They read objects from wc16/obj, which was deleted: copy nv/vtp/C_WCURE_16/n there first.
- Next: PIN is right; copy afterg1.sh for this kit, ticket, build, close.sh. chkkit.sh would call mkt.py for the tests: leave that out, the tests are finished files.
