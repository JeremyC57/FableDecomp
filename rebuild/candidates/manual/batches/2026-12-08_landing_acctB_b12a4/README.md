# B12A run-4 landings, 2026-12-08 (Account B)

Three rows, each RELOCATION_MATCH + `<addr>_TEST PASS` on cl 13.10.3077 (strict headers, default flags, no vland warning). Per-row routes: `NOTES_<addr>.md`.

| row | grades | route |
|---|---|---|
| 0x00EE8390 NScript::CCS_OakValeRevisitedScript::OakVale | 7 | Name from Ego_r 0x00F61460 + FableWin 0x03AD51D0 (the catalog label DoMission_OakValeRevisited is queued as a label fix). Existing opt-in FABLE_RETAIL_UISTATE_VECTOR_TRANSFER_PASS31 (forceinline resize(n), inline_depth(1) region) on the shared CCS_OakValeRevisitedScript.h, plus MAP_INDEX_DECL_ONLY / TREE_MERASE_DECL_ONLY. No overlay. |
| 0x00EE3140 NScript::CV_TravellingHeroesScript::CTH_Whisper::Main | 9 | New add-only opt-ins: FABLE_RETAIL_CISTHINGALIVE_CALLED_THING_COPY (CIsThingAlive.h: forceinline predicate ctor in an inline_depth(0) region, so the ctor expands but its CScriptThing copy 0x004ABE90 stays a call; pairs with CSCRIPTTHING_IMPLICIT_COPY and CPREDICATEBASE_NOVTABLE) and FABLE_RETAIL_CV_TRAVELLINGHEROESSCRIPT_WHISPER_GETMASTERDATA (CV_TravellingHeroesScript.h; FableWin.pdb, one PDB). FableWin fixes the local declaration order. Pick-any all EQ. |
| 0x00D21040 NScript::CQ_BreakSiegeScript::CImprisonedBanditLeader::Main | 5 | Same CIsThingAlive opt-in plus the chunk 836 h2 assignment forms; existing ORCHARD_FARMER / BANDIT_FORGER_TIMER_PASS31 / BANDIT_CAMP_ASSASSIN_INCLASS_MAIN_PASS30 opt-ins replace row-local bodies. |

All three carry `// Revisit: inline-depth` on line 2 (the device is a header `#pragma inline_depth` region; INLINE_DEPTH_REVISIT.md).
**Pick-any (booked in the rows, debt for A's T3 queue):** 0x00EE8390: unreferenced shared-header NEQ copies the landed cutscene rows already
emit (~CScriptGameResourceObjectMovieBase 0x006E7B80, _Rb_tree::clear 0x00CD3699, CCountedPointer<STB>::ReleaseData 0x007E70E0,
__copy<CScriptThing*> 0x008AC2A0, ~CSpawnedFuncBase 0x00CDD4C0) and an unbound select-any vector<CScriptThing>::resize(n). 0x00D21040:
??1CIsThingAlive 0x00E241B0 (vtable-reached; the copy 0x00D2D1A0 / 0x00DA7830 emit) and ??4CScriptThing 0x008AB980 (IMPLICIT_ASSIGNMENT, as
landed 0x00DC1770). No leaf-referenced NEQ in any row.

Not landed from this run: 0x00D6D080 matched but is held (its PASS31 resize(n) COMDAT would LNK2005 against the strong local-model owner
0x00CD3DA4, nf135; pending/2026-12-08_b_authoring/00d6d080/HELD.md). 0x005A94BD (1488v1482) and 0x00CFBDF0 (2306v2317) stay open.
