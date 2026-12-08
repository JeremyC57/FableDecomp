# B12A run-2 landings, 2026-12-08 (Account B)

Both RELOCATION_MATCH + `<addr>_TEST PASS` on cl 13.10.3077 (strict headers). Per-row routes: `NOTES_<addr>.md`.

| row | grades | route |
|---|---|---|
| 0x00DB3FA0 NScript::CQ_NewOakValeIntroScript::CNOVI_BookTrader::Main | 3 | Stock headers; one scoped `#pragma inline_depth(0)` round the FABLE_FORCEINLINE ~CIsThingConscious (retail expands the predicate dtor but calls the nested ~CScriptThing); line 2 carries `// Revisit: inline-depth`. New linked fixture: 11 scenarios x every thread-termination check = 137 runs against a recording script interface; LINK_FAIL without the row object; two mutants fail. Test-only header opt-in `FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_BOOKTRADER_TEST_DECLS` (`HEADERS_00db3fa0.md`). |
| 0x00BD2360 CEnginePrimitiveManagerAnimatedMeshesBase::PreloadPrimitive | 9 | park50 source on stock headers with `/Gr /d2inlT400`, the flag set of the landed sibling 0x00BA4C10 (CEnginePrimitiveManagerStaticMeshesBase::PreloadPrimitive, same 1159-byte shape). park50 linked fixture; LINK_FAIL without the row; a mutant fails (weakness noted: the fixture does not check the distance-driven level choice). |

**Pick-any debt (booked, `// Pick-any:` line in each row):**
- 0x00DB3FA0: `??1CIsThingConscious` 25 B / `??_GCIsThingConscious` 46 B, object-identical to the copies landed 0x00E799F0 emits (2026-11-24 rule;
  every other vtable-reached copy EQ under pickany_vs_retail.py and pk_all).
- 0x00BD2360: `GetMagnitude` 33 B (retail 0x00C25970), not leaf-called, object-identical to the copies landed 0x008E5D40, 0x00986210 and 0x0082FD90
  emit (2026-11-21 rule); every copy-EQ magnitude form grades DIFFER(1161v1159) (4 grades today, park50 RESULTS row 26).

Also in this commit: the landed 0x00D2D1A0 test included two helper files by absolute lane path; they are folded into the test text (textual
include, same code), and the row re-grades RELOCATION_MATCH PASS. `tools/`: B12A's pk_row.py (table-driven copy compare) and probe.sh.
