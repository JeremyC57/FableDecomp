# Landing fix2_r2 (2026-12-10, account A, agent FIX2): 0x00BEBED0 CEnginePrimitiveManagerMeshBase::GetComposedTexture, now byte-exact

The row was in the landed catalog but never byte-matched (DIFFER(300v302); full scan 2026-12-09). RELOCATION_MATCH PASS non-strict and strict,
0 WARN; purity genuine; pk_all 3 EQ (LowerBound 0x00BED2A0 among them), 15 inline NOADDR, no NEQ. No header or catalog change.
- The row no longer includes candidates/composed_texture_compiled.h (no other includer is left: debt, delete with the other orphaned
  candidates headers) and emits the PDB leaf (private static `CI`, `V` class key for CCompositeSurfaceInfo); that spelling was already bound to
  00bebed0 (witness 00ba9360). Self symbol respelled from the SI / U stand-in.
- Table (witness 00bebed0): add the STLport CVectorMap<long,CCompositeSurfaceInfo>::LowerBound -> 00bed2a0 and
  ?GPSurfaceCompositionManager@NEngineInternal@@3PAVCEngineSurfaceCompositionManager@@A -> 01436eac (Ego_r + FableWin public name).
- T3 nf491 0x00BEBED0 (header edit SI -> CI, U -> V in a candidates stub) is resolved by this re-author and closed (`T3_CLOSED.tsv`).
- NAME_FIXES (follow-up, not applied): the made-up bindings at 0x01436EAC (g_pResourceBank_01436eac / binder 00becba0,
  g_pEngineSurfaceCompositionManager / 00b23ce0, g_pSurfaceComposition_01436eac / 00b3b4f0) should take the PDB name.
- Tracker: 01436eac split_unknown -> split_fixable (the PDB name is bound beside the three made-up bindings until their NAME_FIXES respell).
