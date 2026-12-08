# 0x00509A20 CWorldMap::GetMapNavigationAreaUpdateInfo (B12A run 16) -- not started beyond the port check (0 grades)
## Lessons that apply
1. prior round4 NOTES: residue = the implicit CSwitchableBlockage copy ctor in the push_back growth path (inlined here, retail calls
   0x005199E0) + frame 0x12c v 0x128; flips with loop nesting / function size => likely the c2 H/B inline-path effect found on
   0x00DDD430 this run (callee compiled before the caller = heuristic path; not yet = budget path). Trace it (00ddd430/binl) before shapes.
2. `{}` around the trailing section shares frame slots (0x13c -> 0x12c); GetLength as `!p ? 0 : len`.
## State at HEAD (run 16, corrected after checking)
- a0 (record draft, /Gr): TIMEOUT; a1 (renamed include): SRC_FAIL -- the RECORD draft is stale (it never defines today's opt-ins).
- HEAD already carries this row's opt-ins: FABLE_RETAIL_CWORLDMAP_NAVIGATION_AREA_UPDATE_PASS31 in engine/CWorldMap.h, C2DBoxI.h,
  CPhysicsMeshObject.h, CThingPhysical.h, CNavQuadTree.h, CThingFilter_IsInQuestOrNullQuest.h; FABLE_RETAIL_CCHARSTRING_SUBSTRING
  (GetSubString), FABLE_RETAIL_C2DVECTOR_TOC2DCOORDI. My first note ("needs the unmerged 14-header overlay") was wrong.
- Codex pass 31 reached RELOCATION_MATCH on this row; it was HELD at landing p31 (2026-11-29) by the pick-any gate pk_all: 8 NEQ copies,
  3 leaf-referenced (GetAllThings<CThingPhysical> 0x00516200, __uninitialized_copy 0x0051A810, vector::resize 0x0051D870) + 14 EQ_AMBIG
  (pending/2026-11-28_codex_pass31/RESERVED_released_2026-12-01.tsv). The p31 source is NOT on the lane or in pending/ (searched
  $S and rebuild/candidates for the PASS31 define and the leaf): the coordinator should supply it.
- B24S1 port: pending/2026-11-24_acctB_b24/progress/00509a20/best_draft.cpp DIFFER(3272v3120) (FableWin facts in its NOTES.md).
## Next
Get the p31 source; the work is the 3 leaf-referenced NEQ copies (pick-any), not the body. engine/CWorldMap.h is an A-area header
(note); engine/CThingSearchTools.h is A-claimed (never overlay) -- GetAllThings<CThingPhysical> 0x00516200 is its template, so a fix there
may be blocked.
