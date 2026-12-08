# 00f277f0 std::vector<CHeroSoulsCreatureDef>::_M_fill_insert -- B12A run 2 (2026-12-08): NOT land-ready (copies NEQ)
- payload.json / vland.log (strict PASS, no WARN) exist but are NOT a hand-back: pickany_vs_retail lists only ??0 copy (EQ) and
  _M_clear (EQ); it never compares the leaf-called _M_insert_overflow or the vtable-reached ??_GCHeroSoulsCreatureDef.
  pk_row.py ($S/w22/b1208/00db3fa0/tools/, table t/comp.tsv): overflow 371 v 325 (0x00F27A10) NEQ, ??_G 54 v 30 (0x00F270B0) NEQ.
- Primary: v/c0.cpp (= 00f277f0.cpp) /Og- /d2vol5 + `#pragma optimize("g",on)`, overlay CHEROSOULSCREATUREDEF_IMPLICIT_DTOR:
  RELOCATION_MATCH 493 (grade 1, stopped agent, today). c0b (inline out-of-class dtor, no overlay macro): DIFFER(501v493) (grade 2).
- Test: 00f277f0_test.cpp = park50 native/fill_test.cpp with today's opt-in names (WAVE_DEFAULT_DTOR_PASS29 -> IMPLICIT_DTOR,
  DEFS_FILL_INSERT_PASS29 -> TRANSFER_AND_SIZE): vt PASS with the row object, LINK_FAIL without.
- Compile-only probes (probe.sh, sizes fill / ??_G / overflow): /Og- 436/30/279 (??_G EQ); /d2vol1 319/30/229; vol3 436/30/279;
  vol4 454/54/274; vol5-6 493/54/371; vol8-12 493/54/397; vol16+ 733/54/-; stock /O2 370/54/299; /Os vol5-8 336-401/52/230-352;
  pragma t-off at TU end 336/54/230 (template instantiations take the END-of-TU pragma state); g-off at TU end 709/54/538;
  g off around the copy ctor 436/66/279 (+ copy ctor 94 NEQ); g-on only before the instantiation 475/84/319.
  park50 clear_extctor (copy ctor external): 445 / overflow 325 exact. No one profile gives 493 + 325 + 30.
