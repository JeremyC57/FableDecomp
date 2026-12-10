# r1_layer_loadforeground (agent FIX6): 0x00BFE050 CLandscapeLayerMesh::LoadForeground

HEAD DIFFER(791v2218) (strict LEAF_MISMATCH) -> **RELOCATION_MATCH, test PASS, non-strict and strict**, in plain C++: no `__asm`, no
intrinsic, no `volatile`, no pragma, no compiler flag, no bare `__forceinline`. Base: wt_BEH69 (main 4b3b60fd87). 16 grades (6 q.py, 10 vland; the last 4 vland re-ran the gate after the review edits below).

## What changed
- `rows/00bfe050.cpp`: re-authored in FableWin statement order (FableWin.pdb 0x02DDD820) over the shared headers; leaf is the PDB spelling
  `?LoadForeground@CLandscapeLayerMesh@@QAE_NAAVCDataInputStream@@AAVCEngineTexturePalette@@@Z` (Ego_r 0x00A49EA0, FableWin 0x02DDD820), the
  spelling FAB1 r1_patch_loadforeground binds to 0x00BFE050. The row stops including `candidates/landscape_layer_mesh_load_foreground_compiled.h`
  (no other includer: orphaned after landing, left in place).
- `tests/00bfe050_test.cpp`: new behaviour test compiled from the row itself (5 cases; PassPattern unchanged).
- `HEADERS/engine/` (base: the worktree copies; no pending FIX5 / FAB1 run touches these three), add-only default-off opt-ins, inline bodies only:
  - `CEngineResourceManager.h`: `FABLE_RETAIL_CENGINERESOURCEMANAGER_TERRAINPROCEDURALSOURCE` (nested in TERRAIN_ACCESSORS_PASS30):
    `GetTerrainProceduralSourceTexture` / `PeekTerrainProceduralSource`, FableWin.pdb 0x02CDE390 / 0x02CDE3C0 (one PDB), the bank-0 twins of
    the landed GetTerrainTexture / PeekTerrainBank (FABLE_FORCEINLINE as those are).
  - `CEngineLandscapeRenderer.h`: `FABLE_RETAIL_CENGINELANDSCAPERENDERER_GETMESHBUILDER`: `GetMeshBuilder()`, FableWin.pdb 0x02CE0210 (one PDB).
  - `CEngineLandscapeMeshBuilder.h`: `FABLE_RETAIL_CENGINELANDSCAPEMESHBUILDER_GETSHAREDINDEXBUFFER`: `GetSharedIndexBuffer(long, long)` =
    `SharedIndexBuffers[a][b]`, FableWin.pdb 0x02CB1FB0 (one PDB; its range asserts are debug only). Parameter names width / height are descriptive.
- No table change, no catalog change. EXPECTED_MOVES is header-only: FAB1 r1 (landing first) binds this leaf, so 0x00BFE050 is already
  agree_pdb when this run lands (nstat.py on the pending table); on the worktree table alone the move would be unmeasured -> agree_pdb.
- Review edits (re-gated): `VERTEX_NULL` for the vertex type (EVertexType.h, value 0, as landed 0x00BE3660 passes it); `// Inline-budget:` lines
  in the row and on the header forwarders: plain `inline` on GetTerrainProceduralSourceTexture / PeekTerrainProceduralSource grades
  DIFFER(2135v2218) (called, not expanded), so they are FABLE_FORCEINLINE like the landed GetTerrainTexture / PeekTerrainBank pair.

## C++ spelling decisions
- Every stream read is the landed inline CDataInputStream reader (ReadUWORD / ReadUBYTE / ReadULONG / ReadSLONG / ReadFloat / Read), as
  FableWin calls them; UsesSharedIndexBuffer = `ReadUBYTE() != 0` (FableWin 0x02DDD8B5: ReadUBYTE then setne).
- `CEngineTexturePalette::GetTextureIndex(long)` (FableWin 0x02DDDD20: `RetailVersion ? index : Palette[index].Index` after an assert) is an
  inline member of the local CEngineTexturePalette model; retail expands it three times (0x00BFE1B3, 0x00BFE219, 0x00BFE27B).
- The memory manager is fetched once into a local through `GPLandscapeRenderer->GetMemoryManager()` (FableWin 0x02DDD8FD) and reused for the
  index buffer (retail spills it at 0x00BFE3F6, reloads it at 0x00BFE846).
- The vertex loop is written under the for-scope idiom `if (0) ; else for (...)` because FableWin 0x02DDDA0B has the `xor edx,edx ; je ; jmp`
  prefix (as FAB1 documented for 0x00BF3B60). Here it is not load-bearing (graded both ways: RELOCATION_MATCH); kept for source fidelity.
- The three textures are `index ? GPResourceManager->GetTerrain...Texture(index) : 0` (FableWin uses a temporary per texture: a conditional);
  the background one through GetTerrainProceduralSourceTexture as in FableWin 0x02DDDB26 (same bytes as GetTerrainTexture in retail).
- Shared index buffer: `GPLandscapeRenderer->GetMeshBuilder().GetSharedIndexBuffer(16, 16)` (FableWin 0x02DDDB7B pushes 16, 16).
- AllocateIndexBuffer(this, (PolyCountIncDegenerates + 2) * 2, usage, IB_FORMAT_16, PT_TRIANGLE_STRIP) and a stream Read of the same count
  into the locked buffer; neither lock result is tested (retail and FableWin do not).
- CLandscapeLayerMesh: local Ego_r-named model under RN-FIX1-1 option (a) (quarantined header), retail size 0x4c as in sibling 0x00BF3B60;
  `SetTargetVertexNormal` private (PDB `AAE`), out of line (landed row 0x00BFDEC0). CTVertexLandscapeForeground: Ego_r
  CTVertexLandscapeForegroundBase members (no shared header; as landed 0x00BFDEC0). CEngineTexturePalette: local, retail 0x18 layout as landed
  0x00BF9150 models it (Palette = STLport vector begin/finish/end).

## Landing
- No order dependency: RELOCATION_MATCH PASS ns + st on the worktree table alone (GRADE_new_alone_*.txt) and on worktree + FIX5 r1/r2 +
  FAB1 r1 adds. FAB1 r1's add of the LoadForeground spelling (witness 0x00BF3B60) is this row's leaf: no conflict.
- 0x00BFE050 is in no T3_PORT_QUEUE.tsv line.

## Inferred (not proven)
- That retail's source used the `for` macro at the vertex loop (debug prefix only; the macro text is in no PDB).
- EXPECTED_MOVES from nstat.py on table copies, not from the tracker.
## Verified
- Grades, test, pairs, pk, purity, ppid: evidence/GATES.txt. FableWin call order and constants: FableWin.exe disassembly at 0x02DDD820.
