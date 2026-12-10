# Landing fix6_r1b (2026-12-10, account A, agent FIX6): 0x00BFE050 CLandscapeLayerMesh::LoadForeground, FIX6's re-gated version

fix6_r1 landed the version FIX6 first reported; FIX6 then re-gated the same run with the vertex type spelled VERTEX_NULL (was `(EVertexType)0`)
and `// Inline-budget:` lines on the row and on the CEngineResourceManager.h forwarders (plain inline grades DIFFER(2135v2218), so they stay
FABLE_FORCEINLINE like the landed GetTerrainTexture pair). Still RELOCATION_MATCH PASS non-strict and strict; test PASS; ppid 295 same.
No table, catalog or naming change.
- Coordinator: the CEngineResourceManager.h diff removes one line, a comment the run extends; the add-only check here ignores comment lines (ppid still proves the header).
