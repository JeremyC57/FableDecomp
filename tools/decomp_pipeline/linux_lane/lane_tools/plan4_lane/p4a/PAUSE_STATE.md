# P4A pause state (round 23, 2026-12-17)

## Kits handed to main this round (gated on 8b2929b104, in $S/p4a/kits/)
- P4A_CST1: 10 CThingSearchTools template selves -> const member templates; 10 x split_fixable -> agree_pdb; 17 T3_ADD lines; CThingSearchTools.h + ALLTHINGS_DECL.
- P4A_GEV1: 7 GetEvent selves -> CTCEntityEvents const member template + 5 binders; 7 moves; 6 reloc_bindings replaces. (queued by main)
- P4A_CIV1 (GATES_PASS, handed to main; lane $S/p4a/r23m): coordinator ruling: bundle CIVCountedPointeeBase into the next class kit. Rows: 004c3000 ctor port
  (engine/CEngineMeshEffect.h + INLINE_CTORS add-only opt-in) with Option S thin rows 004c2f50 / 004c2fe0 / 004c3070 (??_G CEngineMeshEffect /
  OutlineBase / OutlineSmooth); 0077c210 DistanceFade ctor port with thin row 0077c280; CWorldMap 0063e950 (nested CWorldMap::CThingFilterBase).
  5 moves expected (4 rtti_conflict -> agree_pdb, 1 split_fixable -> agree_pdb). All ports BYTES EQ in probes.

## Next units
1. CWorldMap rest (14): B2 00500eb0 / 00501d30, B3 004fc180, B5 00506940 (dtor), 6x B6b stand-in aliases (004fb310, 004fb330, 004fb4d0,
   004fcbb0, 004fe630, 004ff390), B6d 0051d1e0, B7 01244ab4, C10 0063a6e0, E2 004fb4b0 (emit ?DrawGetNoMaps@CWorldMap@@UBEJXZ).
2. CShaderRenderManager 11, CGameCameraManager 10, CGroundNavigatorExternalInterface_Methods 10 (E3), CHandleBasedMemoryPool 8, ...
- CIVCountedPointeeBase, other 14 classes: no ctor row (ctors inlined elsewhere) or need the CEngineInternalPrimitiveBase attached-header port
  (00b8ff00 -> 00b90000 / 00b8ffe0).
- CThingSearchTools: C7 rows 00685ee0 (binder 00684210) / 00914aa0 (binder 00914c60) after CST1 lands (FIRSTLEAFTHING / BESTLEAFTHING DECL).

## Lessons
- Pre-screen 6b: compile each landed binder defining the new self and cmpc its pick-any copy (r23/copies.py); DIFFERENT stops.
- LEAFEQ callee-rename map: rows.tsv columns 5/6, not RENAME.tsv.
- C7 Methods -> Class respells are often PDB names (egor/fablewin_pdb_names.tsv column 2): agree_pdb, basis empty.
- A kit row with a bare or missing `// Leaf:` fails strict-leaf regrade (LEAF_MISMATCH): give the full self_symbols spelling.
- Empty-dtor classes over CIVCountedPointeeBase: ??_G stores only the base vftable (derived stores dropped); RTTI slot 0 names the class;
  emit through the ctor TU (Option S thin row: `#include "../src/compiled/..."` of the ctor row; OPTION_S.tsv thin/parent).
- decisions_check.py usage: `decisions_check.py KIT/DECISIONS.tsv --pending`; lane column must be `A`.
- Never feed cl.exe a `<(...)` process substitution (it hangs under wine).
