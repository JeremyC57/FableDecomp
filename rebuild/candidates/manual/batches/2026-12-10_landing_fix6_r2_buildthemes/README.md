# Landing fix6_r2 (2026-12-10, account A, agent FIX6): 0x00B687D0 CEngineLandscapeRenderer::BuildThemes, now byte-exact

The row was in the landed catalog but never byte-matched (DIFFER(327v1476); full scan 2026-12-09; FIX5 escalated it at DIFFER(1509v1476)).
RELOCATION_MATCH PASS non-strict and strict on the main table and on the pending one; new test PASS.
- Catalog span rebound 1476 -> 1483 (rebound_landed.py; the body runs to its ret at 0x00B68D9A: pop esi / pop ebp / pop ebx / add esp,4Ch / ret,
  int3 padding follows; the old 1476 bytes are a prefix).
- What closed it: the landed opt-in FABLE_RETAIL_CDEFINITIONMANAGER_PASS22_GETDEF_INDEX_BODY (used by the callee row 0x00B6BD40) makes the
  GetDef body visible, so VC7.1 drops the handle reload and null test as retail does (FIX5's stack-frame residue went with it).
- Header (add-only, default-off): engine/CEngineLandscapeRenderer.h FABLE_RETAIL_CLANDSCAPETHEME_CTOR (FableWin-only ??0CLandscapeTheme@@QAE@XZ,
  one PDB name set), on fix6_r1's version.
- Table: add `??$GetDef@VCEngineThemeDef@@@CDefinitionManager@@QBE_NABVCCharString@@JPAV?$CDefPointer@$$CBVCEngineThemeDef@@@@@Z` -> 00b6bd40
  (witness 00b687d0; the call at 0x00B68899; pk EQ 113v113).
