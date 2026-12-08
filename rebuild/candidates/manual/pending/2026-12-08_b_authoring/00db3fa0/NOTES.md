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
