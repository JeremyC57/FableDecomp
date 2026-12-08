# 00db3fa0 run 2 (B12A, 2026-12-08): MATCHED, land-ready (3 grades in all)
- Linked fixture 00db3fa0_test.cpp (old standalone model kept as v/b24_model_test.cpp): the entity is allocated through the landed
  Alloc 0x00DB3E30 shape (restated in the test) and Main runs through the entity vtable against a recording script interface
  (game-interfaces.inc / unreached.inc copied from 00d2d1a0 into this folder, GetHomePos / MoveToPosition / PlayAnimation stubs
  removed because the fixture implements them; the test includes both by absolute lane path, as the landed 00d2d1a0 test does).
  11 scenarios with hand-written semantic traces (walk home, hit, hostile ability at zero health, heal spell, buy / no / poor /
  after-sale talks, shout, shout out of range) plus a termination at every check (137 runs; trace = full-run prefix + pause release).
  rand() is scripted by a test definition of the CRT symbol.
- vt.py: PASS with the row object (cc.py and fg's own object); omission control (no row object) LINK_FAIL; mutants FAIL
  (rand()%199, AddBadDeed(1)).
- Test-only header opt-in FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_BOOKTRADER_TEST_DECLS (hdr/README.md): the entity ctor + virtual dtor,
  like END_GAME_BATTLE_MINION_TEST_DECLS. Row regraded with the overlay: RELOCATION_MATCH. addmatch + strict vland: PASS, no WARN/RELOC_.
- Copies: pickany_vs_retail all EQ except ??1CIsThingConscious (debt); pk_row.py (table-driven pk.py, $S/w22/b1208/00db3fa0/tools/) on v/addrs.tsv:
  all ??_G EQ except ??_GCIsThingConscious (debt). cmpcopy: both SAME as landed 0x00E799F0 (rebuilt today). `// Pick-any:` line in the row.

# 00db3fa0 CNOVI_BookTrader::Main -- B12A 2026-12-08 (2 grades)
## What made it land-ready
- Primary: the b24 row source reproduces on today's stock headers (no overlay): RELOCATION_MATCH 4042.
- The held copy (park50: ??1CIsThingConscious 25 v 0x00EF7AB0) and the vtable-reached ??_GCIsThingConscious (46 v 0x00CDDB10) are
  object-identical (bytes, relocation symbols, COMDAT selection; $S/w22/b1208/00d2d1a0/tools/cmpcopy.py) to the landed 0x00E799F0 (CEMRhodri::Main)
  copies: HEAD debt under the 2026-11-20 / 2026-11-24 rules. No-fix record: park50 RESULTS row 43 (external dtor / other budget -> 4072).
  Other landed siblings (00d62480 00daf080 00d3e2e0 00dc5f80 00dc4d70 00db97a0 00db5330) emit a 14 / 30 pair instead.
- Every other copy EQ (pk_all, pickany_vs_retail). vt.py PASS (b24 test), strict vland PASS with no WARN / RELOC_. Pick-any note added.
- Ours: ??_G calls ~CPredicateBase out of line (inline_depth(0) region); retail 0x00CDDB10 expands it (vptr store 0x012C2FF4).
## Advisor follow-up (2026-12-08)
- Vtable sweep: ??_G of CScriptThing, ScriptGameResourceObjectBase, ScriptedThingBase, MovieBase (0x006E7BD0) and CPredicateBase
  (0x00CDDB40) are EQ; only the CIsThingConscious debt pair differs.
- OMISSION CONTROL FAILED: vt.py PASSes without the row object -- the b24 test is a standalone model that never runs the row. A linked
  fixture (like 00d2d1a0's: allocator + Main through the entity vtable) is still needed. State set back to working.
- pk_all.py (repo lane_tools/pk_all) on the lander's object: 12 EQ, 1 NEQ (??1CIsThingConscious, the landed-debt copy), 14 NOADDR.
