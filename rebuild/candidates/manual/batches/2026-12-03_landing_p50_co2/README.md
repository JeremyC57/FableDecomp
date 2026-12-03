# park50 continuation landing (2026-12-03): unit assassins, second run -- GetParentScript co-rows 0x00D059B0 / 0x00D06080

The first run (`2026-12-03_landing_p50_co`) held these two rows at the lander's recheck: the hand-back had changed their tests to print
`<addr>_TEST PASS`, while the catalog PassPattern is `PASS_<addr>` (what the HEAD tests print). The coordinator restored `PASS_<addr>` in
the landing copy; lander 2 landed, 0 held; tracker exactly the unit's 4 moves; pk 0 NEQ; witness 2 of 2 rows.
