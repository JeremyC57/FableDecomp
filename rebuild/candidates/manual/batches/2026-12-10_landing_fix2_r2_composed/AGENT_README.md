# run r2_composed (agent FIX2, 2026-12-10): 0x00BEBED0 CEnginePrimitiveManagerMeshBase::GetComposedTexture DIFFER(300v302) -> RELOCATION_MATCH PASS

**Needs at landing:** rows/00bebed0.cpp and tests/00bebed0_test.cpp at the row's existing paths; SELF_SYMBOLS 1 line (respelled to the PDB
symbol, SI/U -> CI/V); TABLE_CHANGES 2 adds (LowerBound -> 0x00BED2A0, NEngineInternal::GPSurfaceCompositionManager -> 0x01436EAC);
NAME_FIXES 3 (the made-up spellings bound at 0x01436EAC); T3_PULL 1 (nf491 0x00BEBED0 resolved). No header, catalog, descriptive or
tracker change. Base: wt_BEH69 = main c9feb40cdc. Independent of the other runs.
candidates/composed_texture_compiled.h has no other includer (only this row and its HEAD test): it can be deleted at landing.

## C++ spelling (3 grades + 32 define-minimisation compiles)
On the shared headers (the GetComposedSurface row 0x00B2B9B0's opt-in set, minimised):
`iterator it = composite_surfaces.Find(graphic_index); if (it != end()) { CCompositeSurfaceInfo& info = it->second;
if (info.GetCurrentMorph().Blends.size() > 1 && NEngineInternal::GPSurfaceCompositionManager->Enable) { CGraphicFrame graphic;
if (GPSurfaceCompositionManager->GetComposedSurface(graphic, info, mipmap_level, is_bump)) return graphic.GetTexture(); }
graphic_index = info.GetCurrentMorph().Blends[0].TextureIndex; } return 0;`
- Names: Ego_r.pdb parameter / local records (graphic_index, composite_surfaces, mipmap_level, is_bump, graphic_bank, `graphic`).
- The global's name: Ego_r.pdb and FableWin.pdb publics ?GPSurfaceCompositionManager@NEngineInternal@@3PAV... (declared in the row;
  no shared header declares it).
- The one-local frame (4 bytes) is Ego_r's CGraphicFrame `graphic`; the inline ~CGraphicFrame (FABLE_RETAIL_CGRAPHICFRAME_DTOR_FORCEINLINE,
  as the GetComposedSurface row) gives both release copies.

## Inferred
- Test: `#define private public` before including the row (the function is a private static); the map, cache, blend and frame-data
  objects are raw buffers at the retail offsets; GetComposedSurface and CGraphicFrameData::Uninitialise are recorders; the real
  out-of-line LowerBound runs.
