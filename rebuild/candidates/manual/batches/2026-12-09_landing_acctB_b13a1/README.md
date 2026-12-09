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
