# run r2_brush_theme (agent FIX1, 2026-12-10): CScriptedMapBrush GetThemeBlend 0x0082E3D0 DIFFER(82v78) -> MATCH, SetThemeBlend 0x0082E420 DIFFER(78v76) -> MATCH

**Needs at landing:** HEADERS/engine/CScriptedMapBrush.h: one add-only, default-off opt-in FABLE_RETAIL_CSCRIPTEDMAPBRUSH_CELLS inside the existing
FABLE_RETAIL_CSCRIPTEDMAPBRUSH branch (Ego_r.pdb nested CScriptedMapCell; Cells typed as STLport vector<CScriptedMapCell>, same offset +0x08;
declaration of GetThemeBlend const). ppid: all 17 includers preprocess the same (0 landed files define the macro); control rows DIFF.
Row sources + tests replaced at their existing paths. SELF_SYMBOLS: 2 status lines (DIFFER -> MATCH, symbols unchanged). No table change (no
relocations), no relabel, no descriptive line, no catalog flag, no T3 pull, no tracker move (names unchanged). Base: wt_BEH69 = main c9feb40cdc.

| row | old | new |
|---|---|---|
| 0x0082E3D0 GetThemeBlend | candidates/scripted_map_brush_theme.h stand-in, DIFFER(82v78) | engine/CScriptedMapBrush.h, MATCH PASS (ns + strict) |
| 0x0082E420 SetThemeBlend | same stand-in, DIFFER(78v76) | engine/CScriptedMapBrush.h, MATCH PASS (ns + strict) |

## C++ spelling (first compile matched; 1 grade each)
`if (GameArea.ContainsPoint(C2DCoordI(x, y))) Cells[(y - GameArea.TLY) * GameArea.GetWidth() - GameArea.TLX + x].ThemeBlend[layer] ...`
- ContainsPoint is the FableWin inline body the C2DBoxI.h opt-in FABLE_RETAIL_CWORLDMAP_NAVIGATION_AREA_UPDATE_PASS31 already carries (Ego_r +
  FableWin ?ContainsPoint@C2DBoxI@@QBE_NABVC2DCoordI@@@Z); GetWidth is FABLE_RETAIL_C2DBOXI_GETWIDTH (FableWin ?GetWidth@C2DBoxI@@QBEJXZ).
  The PASS31 macro also gates text in CWorldMap.h, CNavQuadTree.h, CThingPhysical.h, CPhysicsMeshObject.h and
  CThingFilter_IsInQuestOrNullQuest.h, none of which these rows include.
- The index spelling `(y - TLY) * width - TLX + x` is the one the matching sibling SetTheme 0x0082E380 uses.

## Not clean / inferred / for the coordinator
- candidates/scripted_map_brush_theme.h: after this run no landed row or test includes it. Its only other includers are the two
  `*.pre.cpp.duplicate-*` files in src/compiled/00/82, which are not catalog rows. Kept in place as the brief asks; it can be deleted.
- Tests: new, reading the brush through a raw fixture (Cells._M_start at +0x08, GameArea at +0x38), since Cells and GameArea are private.
- The siblings GetTheme 0x0082E330 / SetTheme 0x0082E380 (MATCH at HEAD) still model the class locally. They could move to this opt-in
  later (not in this run).
