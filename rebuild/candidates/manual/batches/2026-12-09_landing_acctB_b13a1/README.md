# B13A run 1 landing, 2026-12-09 (Account B): five rows

Agent B13A (brief `pending/2026-12-09_b_authoring/BRIEF.md`), pool A orders 2-6. Order 1 (0x00D886B0) matched too, but is held for A's add-only
claim on the CQ_* headers (COORDINATION_LOG 2026-12-09).

| row | grade | flags | what made it match |
| --- | --- | --- | --- |
| 0x00C52C40 CCpuInfo::GetCyrixModelName | RELOCATION_MATCH PASS | - | fitted closing test (see below) |
| 0x00A1BA10 CNavigatorAStar::GetRandomNavigablePos | RELOCATION_MATCH PASS | - | FableWin's statement form on the include set of the landed same-TU sibling 0x00A1B5A0; an `else { }` scope |
| 0x0089C910 CGameScriptInterface::CanThingBe_Sensed_ByOtherThing | RELOCATION_MATCH PASS | `/d2inlS11` | debug-build text (block-local ptc_physics, `Dot(...) > GFCos(fov)`); S11 is the smallest budget that matches (S9 / S10 DIFFER(1044v1016)) |
| 0x008411D0 LHNetworkLib::LHHttp2::HelperGetDocument | RELOCATION_MATCH PASS | - | a visible out-of-line `string(const char*)` constructor body lets the empty allocator temporary share a frame byte |
| 0x00C6E8F0 CSalRenderDisable::Process | RELOCATION_MATCH PASS | - | GameCODA SDK SalRenderDisable.cpp text; intMix walks pointers the SDK Debug way |

**Inferred / fitted forms (EXTRA_RULES "Inferred statements", 2026-11-19 decision; reported here as required):**
- 0x00C52C40: the family-5 arm's closing `if (Model < 2 || Model > 4) return "<unknown>";` is a fitted, behaviour-neutral tie-breaker. VC7.1
  removes both compares; the extra Model reference moves the case-5 temp from ecx to eax. The landed sibling 0x00C52BB0 uses the same device.
- 0x00A1BA10: the `else { }` block round the straight / left / right search is byte-required (scope / frame-slot lifetime). Under the
  2026-11-19 decision a scope construct needs no review flag; it is marked `// Inferred:`. The agent did not isolate which of the
  sibling's opt-ins moves the code.

**Header opt-ins (add-only, default branches token-identical):**
- `stlport/fable_string.h`: FABLE_RETAIL_STLP_STRING_CSTR_CTOR_TAGGED (the 0x00568440 body as landed, still out of line) and
  FABLE_RETAIL_STLP_STRING_NE_CSTR_OUTOFLINE (declaration of operator!=(const string&, const char*), 0x00566EA0). One `#ifndef` line became
  `#if defined(...) ... #elif !defined(...)`, same default.
- `engine/LHHttp2.h`: FABLE_RETAIL_LHHTTP2_HELPERGETDOCUMENT (Open / HelperGetDocument / Close declarations).
- `engine/LHHttpHeaderStatus.h`: FABLE_RETAIL_LHHTTPHEADERSTATUS_GETLOCATIONPORT.
- `engine/CSalPlatform.h`: FABLE_RETAIL_CSALPLATFORM_GETSWOUTPUTCHANNELS (SDK inline accessor, +0x1BC). Also serves the five landed SIMD
  Process rows that note a follow-up port onto CSalPlatform.h.
- `engine/CSalRenderDisable.h`: FABLE_RETAIL_CSALRENDERDISABLE_MIX (SDK private static Mix, declaration).

**Checks.**
- Strict vland at landing: all five RELOCATION_MATCH PASS. 0x008411D0 keeps three RELOC_NAME warnings, all A's labels (NAME_FIXES.tsv):
  Open 0x0083FB20 labelled SetConnectionDetails, the self labelled LHHttp2_HandleResponse, operator!= 0x00566EA0 labelled `std::operator!=`.
- Pick-any (pk_all on the lander's objects): 0 NEQ on every row (0x0089C910 3 EQ, 0x008411D0 1 EQ; the rest NOADDR only).
  0x00C6E8F0: the in-TU Mix was compared by hand against retail 0x00C6E8B0, 27 of 27 instructions equal.
- Includers: see "Recheck" below.

**Names.** NAME_FIXES.tsv (6 lines, queued `acctB_b13a1`): 0x0083FB20 Open, 0x00840070 Close, 0x0083F640 GetLocationPort,
0x008411D0 HelperGetDocument, 0x00C6E8F0 Process, 0x00C6E8B0 Mix. descriptive_names.tsv: 0x00C52C40 (style), 0x00C6E8F0
(one-source:gamecoda-sdk).

**Note for 0x00C6E8B0 (Mix):** this row's object defines Mix out of line (as the SDK object does). Land 0x00C6E8B0 as a thin row on
this source, never from another TU, or the definition is duplicated.

## Recheck
- Includers, regraded from the catalog after landing (`recheck.py` + `--recheck-landed`): 111 rows, all pass (12 MATCH, 99 RELOCATION_MATCH).
  - Every landed includer of LHHttp2.h, LHHttpHeaderStatus.h, CSalPlatform.h and CSalRenderDisable.h (71 rows).
  - A seeded sample (seed 20261209) of 40 of the 18,099 rows that include stlport/fable_string.h. The header has no `__LINE__` or
    assert text, and its default branches are unchanged. Sample: 00892df0 0092c070 009dfda0 0121a2bf 0085ff10 008e3300 004627f5 007d8ab0 00730dd0 0072e550 007aef60 007ebb30 006a0ff0 00838990 007034d0 00a475c0 004c88e0 0085fbc0 0096bb70 00a9ad80 007f5730 009b77b0 0084ca60 007d2220 00a0aa80 006881d0 00acc490 005c71aa 00582ace 00761c00 00938240 008bbab0 004a6e30 004da9fb 006d76c0 0042bea9 00dcd160 005b4340 00724cd0 01219f60
- The warnings in that run (SHARED_HEADER_AVAILABLE, RELOC_NAME, STANDIN_LEAF) belong to those rows' own text, not this landing.
