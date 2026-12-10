# Landing fab2_r1 (2026-12-10, account A, agent FAB2): 0x00BE6F70 CLandscapeBackgroundPatch::Render, now byte-exact

The landed row was a 198-byte stub (DIFFER(198v2654); full scan 2026-12-09). FIX7 wrote a full FableWin-structure rewrite that stopped at
DIFFER(2654v2654) with one hunk (two SetRenderState operand loads swapped at 0x00BE7436). FAB2 (the owner asked for a Fable agent on the near
misses) closed it: FIX7's rewrite with two byte-neutral header opt-in defines dropped (FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_VECTOR_CHAIN_PASS22,
FABLE_RETAIL_CGRAPHICINFOFRAME_TOUCHFRAME), which moves c2's symbol numbering so the operand order at that one site matches retail; every
FableWin statement and assert is kept; plain C++. RELOCATION_MATCH PASS non-strict and strict; new test (5 cases; the SeaTexture fallback path is
not exercised). The pairs tool prints 2 HARD RELOC_IDENTITY on the two private D3D tables (constant-index reads folded into the addend); vland
accepts the row in both modes (evidence/GATES.txt).
- Headers (add-only, default-off; ppid 441 includers identical): engine/CRenderManagerCore.h FABLE_RETAIL_CRENDERMANAGERCORE_DRAWASINDEXEDTRIS_
  TEXTURES (declares ?DrawCurrentBuffersAsIndexedTris@CRenderManagerCore@@QAEXPAPBVCTexture@@KKKKK@Z, Ego_r + FableWin);
  engine/CEngineLandscapeRenderer.h ..._BACKGROUND_SHADERS (three FableWin one-PDB getters).
- Table: add ?DrawCurrentBuffersAsIndexedTris@CRenderManagerCore@@QAEXPAPBVCTexture@@KKKKK@Z -> 00a0ab50 (witness 00be6f70).
- Tracker: 00a0ab50 standin -> split_fixable (the PDB binding joins the landed stand-in spelling of its other callers; name-fix debt).
