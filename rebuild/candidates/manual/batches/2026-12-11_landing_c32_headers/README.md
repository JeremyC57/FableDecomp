# Landing c32 headers (2026-12-11): Codex pass 32 common header patch

Codex's pass 32 return (`pending/2026-12-11_codex_pass32_return/`) carries one header patch for all its rows: `hdr/PATCHES.json`
(433 records) plus 14 new headers in its `pass32/include` that have no create record. This lands it ahead of the rows, as in pass 31.

- 217 files under `rebuild/include` (`FILES.txt`): 179 changed, 38 new. Held out: `engine/C3DBoundingBoxOBBSSE.h` (17 `__asm` lines,
  used only by row 0x00ADE080, which still needs the ASM_RULES path; nothing else includes it).
- Replayed with the coordinator's own code (`verify/tools/replay_hdr.py` in the return folder). Except for the 14 unrecorded headers,
  the result equals Codex's `pass32/include`.
- `lane_merge/pin_asserts.py` pinned 3 more moved asserts (CEnginePrimitiveManagerRepeatedZSprites.h, CEnginePrimitiveWeatherMask.h,
  CThingPhysicalDebugInfo.h).
- The 102 lines removed against HEAD are assert pins, `#ifdef X` rewritten as `#if NEW ... #elif X`, opt-ins widened with `|| NEW`,
  comment rewrites and the CNavRegion.h member wrapped with an identical default (`verify/headers/removal_hunks.txt`).
- Equivalence (`lane_merge/equiv_check.py`, HEAD include v this tree): 58,410 rows, 0 differ. Planted-token control at the top of
  C3DVector.h: 40 of 40 sampled includers flagged.
- `check_portable_spellings`: 0 bare `__forceinline`. `__asm` only in the existing retail_asm header C3DBoundingBoxSSE.h (a new
  opt-in use for 0x00BF4570, inactive until that row lands with its `// Retail-asm:` evidence).
- New `// Fidelity: scaffolding, not retail` pragma blocks (CIntelligentPointer.h, CTCPerceiveThing_AwarenessSize.h, fable_map.h,
  ...) follow the 32 headers that already carry such blocks; each is inside a pass 32 opt-in no landed row defines.
