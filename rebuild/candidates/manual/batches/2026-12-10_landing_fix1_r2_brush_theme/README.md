# Landing fix1_r2 (2026-12-10, account A, agent FIX1): the CScriptedMapBrush theme pair, now byte-exact

0x0082E3D0 GetThemeBlend and 0x0082E420 SetThemeBlend were in the landed catalog but never byte-matched (DIFFER(82v78) / DIFFER(78v76); full
scan 2026-12-09). Both are re-authored on engine/CScriptedMapBrush.h and read MATCH PASS, non-strict and strict.
- Header: one add-only, default-off opt-in `FABLE_RETAIL_CSCRIPTEDMAPBRUSH_CELLS` (inside the FABLE_RETAIL_CSCRIPTEDMAPBRUSH branch): the nested
  CScriptedMapCell from Ego_r.pdb, `Cells` typed as an STLport `std::vector<CScriptedMapCell>` at +0x08, GetThemeBlend declared const. ppid over
  a full copy of the old include tree (PPID.txt).
- Bounds and width use existing C2DBoxI.h opt-ins (ContainsPoint via FABLE_RETAIL_CWORLDMAP_NAVIGATION_AREA_UPDATE_PASS31, GetWidth via
  FABLE_RETAIL_C2DBOXI_GETWIDTH).
- No table, name, catalog or T3 change; self_symbols status DIFFER -> MATCH; no tracker move. pk: 1 EQ + 4 NOADDR per row; purity genuine.
- candidates/scripted_map_brush_theme.h is now included only by two `*.pre.cpp.duplicate-*` leftovers in src/compiled/00/82 (debt).
