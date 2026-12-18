# PLAN5 kit P4A_CWM1: the CWorldMap unit, 16 rows, 15 tracker moves

PLAN5 agent A, round 24, work order item 1 (CWorldMap, rebased on P4A_CIV1, first built on a565cc6cca; resumed by producer P1 (PLAN6 queue line 1) and gated on d120534d97: `KIT_P4A_CWM1_GATES_PASS`, 352 s (`logs/gate_P4A_CWM1.log`). The HEAD texts of all 19 staged files are unchanged between the two bases.)
- Ten selves respell onto the PDB names: stand-in classes (`CWorldMap_Methods`, `S`, `T`) and the inferred GetSoundAtBlock are replaced.
- Seven binders move to the PDB spellings their callees already have.
- 0x0051D1E0 becomes the Option S thin row of the ctor TU 0x005066E0.
- Every function is byte-equal to HEAD.
- Bundled with the unit: 0x00828590 CRegionConnectionGraph::GetNextRegionOnWayToRegion (C7, the callee of 0x004FB4D0) and the two `CWorldMap_Methods`
  E3 rows 0x004FC130 / 0x004FC150.

## Selves (10)
| row | new self | was | model |
|---|---|---|---|
| 0x004FB4B0 | `?DrawGetNoMaps@CWorldMap@@UBEJXZ` | `...QAEJXZ` local model | engine/CWorldMap.h; RTTI 0x01244AB4 slot 0 |
| 0x004FC130 | `?GetMapAt@CWorldMap@@UAEAAVCMap@@ABVC2DCoordI@@@Z` | CWorldMap_Methods | header + CMapInfo.h; RTTI 0x01244AEC slot 14 |
| 0x004FC150 | `?PeekMapAt@CWorldMap@@UBEABVCMap@@ABVC2DCoordI@@@Z` | CWorldMap_Methods | same; slot 15 |
| 0x004FB330 | `?AllocateMapThingUID@CWorldMap@@QAE_KJ@Z` | CWorldMap_Methods | new opt-ins (below) |
| 0x004FB4D0 | `?GetNextRegionOnRouteTo@CWorldMap@@QBEJJJ@Z` | `?M@S@@QAEHHH@Z` | MINIMAP_REGION_EXIT_MARKERS_PASS30 |
| 0x004FCBB0 | `?ActivateTopology@CWorldMap@@QAEXJ@Z` | `?M@S@@QAEXH@Z` | LEVEL_LOADER_OBJECT_LOAD_PASS29 + CMapInfo.h |
| 0x004FF390 | `?UnloadAllMapsExceptPlayerPos@CWorldMap@@IAEXXZ` | CWorldMap_Methods | new opt-in + UNLOADLEVEL_DECL + GETNOMAPS |
| 0x00828590 | `?GetNextRegionOnWayToRegion@CRegionConnectionGraph@@QBEJJJ@Z` | `...QAEJJJ@Z` | row-local; const (LowerBound 0x00827B60, lane B, keeps its spelling via const_cast) |
| 0x0063A6E0 | `?GetSoundThemeAtBlock@CWorldMap@@QBEKABVC2DCoordI@@@Z` | inferred `?GetSoundAtBlock@CWorldMap@@QBEJ...` | row-local model kept |
| 0x0051D1E0 | `??_GCWorldMap@@UAEPAXI@Z` | `?CWorldMap_scalar_deleting_destructor@@YIPAXPAVCWorldMap@@HI@Z` | thin row of 0x005066E0 (OPTION_S.tsv) |

Name sources:
- Ego_r.pdb + FableWin.pdb, except 0x0051D1E0, whose name is in one PDB name set (FableWin), used as proven. Its second source is RTTI slot 0 of
  0x01244AEC, and the scalar body makes it ??_G.
- 0x0063A6E0: Ego_r's block accessors run GetGroundSizeZAtBlock / GetSoundThemeAtBlock / GetNavPreferredAtBlock / GetThemeSizeZAtBlock
  (0x006E6F30 / 6FB0 / 7030 / 70B0). That is the retail order 0x0063A660 / 6A0E0 / A760 / A7E0, and the three neighbours have landed under those names.
  The body calls CMap::GetSoundAt.

## Binders (7, selves unchanged)
- 0x004B3060 ActivateDayQuest and 0x004B33E0 ActivateNightQuest call `?LoadThingsWithSectionNames@CWorldMap@@QAEXABV?$set@VCCharString@@...@std@@W4ELoadType@1@@Z`
  (was `ABUCSectionSet@@_N@Z`). The row-local set model is passed by reference as std::set<CCharString>, with WAIT_FOR_LOAD = the retail `push 0`.
- 0x00891E30 GetWanderingPopulationScriptDefNameInRegion calls the const `?GetRegion@CWorldMap@@QBEABVCRegion@@J@Z` through PeekWorldMap
  (was `CWorldMap_Retail`).
- 0x006B1580 CMyAtmosMap::GetBlockValue and 0x006BDC60 CMusicManager::Update call GetSoundThemeAtBlock (was the stand-in GetBlockValue).
  0x006BDC60 switches from the PASS22_SOUNDTHEME opt-in to the new SOUNDTHEMEATBLOCK opt-in.
- 0x00506940 ~CWorldMap: the second base is CIDrawWorldMap (engine/CIDrawWorldMap.h with the new inline-dtor opt-in), was the stand-in CWorldMapBase2.
  Its vftable stores bind `??_7CWorldMap@@6BCIDrawWorldMap@@@` and `??_7CIDrawWorldMap@@6B@`.
- Both 0x006B1580 and 0x00891E30 gain their full `// Leaf:` line.

## Headers (add-only, off by default)
- engine/CWorldMap.h:
  - `FABLE_RETAIL_CWORLDMAP_ALLOCATEMAPTHINGUID` declares `AllocateMapThingUID(long)`.
  - `FABLE_RETAIL_CWORLDMAP_SOUNDTHEMEATBLOCK` declares `GetSoundThemeAtBlock(const C2DCoordI&) const`.
  - `FABLE_RETAIL_CWORLDMAP_UNLOADALLMAPSEXCEPTPLAYERPOS` declares the protected `UnloadAllMapsExceptPlayerPos()` and
    `GetMinPlayerDistanceFromMap(long) const`.
- engine/CMap.h: `FABLE_RETAIL_CMAP_ALLOCATEMAPTHINGUID` declares `AllocateMapThingUID()`.
- engine/CIDrawWorldMap.h: `FABLE_RETAIL_CIDRAWWORLDMAP_INLINE_DTOR` gives the empty inline `virtual ~CIDrawWorldMap() { }` that retail expands
  (vtgate2 on 0x00506940: `??_7CIDrawWorldMap@@6B@` retail 0x01244284, 12 slots OK).
  Its trailing `FABLE_STATIC_ASSERT` is pinned to its HEAD line as `FABLE_STATIC_ASSERT_AT(20, ...)`, the form CWorldMap.h / CMap.h already use,
  so the 4b exact-text check of its includers stays equal.

## Tables
- reloc_bindings: 5 deletes, where the PDB spelling is already bound at that target, and 3 replaces (TABLE_CHANGES.tsv).
- self_symbols: 10 respelt.
- RESIDUAL_OK.tsv covers 2 text-only hits: the 0x004FB4D0 standalone test mock, and the 0x00500EB0 self / 0x0051AE60 comment / test mocks.
- DECISIONS.tsv: 14 lines, `decisions_check.py --pending` all pass. 0x01244284 (lane B) moves as a side effect and has no
  decision line.

## Resume notes (2026-12-18, producer P1)
- Dropped before the pause: 0x004FB310 PeekDefinitionManager (gate 6b clash with the landed inline copy in 0x00502E90); it stays on the hand-back list with 0x004FE630 and 0x00501D30.
- The g8 stop (7d, 0x004FB4D0) was a missing LEAFEQ callee pair. LEAFEQ.tsv now carries the callee / vftable pairs the respelt callees need (9 lines):
  - 0x004FB4D0: `?gnr@P@@QAEHHH@Z` -> `?GetNextRegionOnWayToRegion@CRegionConnectionGraph@@QBEJJJ@Z`
  - 0x0051D1E0: `?CWorldMap_dtor@@YIXPAVCWorldMap@@@Z` -> `??1CWorldMap@@UAE@XZ`
  - 0x006B1580: `?GetBlockValue@CWorldMap@@QAEJABVC2DCoordI@@@Z` -> `?GetSoundThemeAtBlock@CWorldMap@@QBEKABVC2DCoordI@@@Z`
  - 0x006BDC60: `?GetBlockValue@CWorldMap@@QAEJABVC2DCoordI@@@Z` -> `?GetSoundThemeAtBlock@CWorldMap@@QBEKABVC2DCoordI@@@Z`
  - 0x004B3060: `?LoadThingsWithSectionNames@CWorldMap@@QAEXABUCSectionSet@@_N@Z` -> `?LoadThingsWithSectionNames@CWorldMap@@QAEXABV?$set@VCCharString@@U?$less@VCCharString@@@std@@V?$allocator@VCCharString@@@3@@std@@W4ELoadType@1@@Z`
  - 0x00891E30: `?GetRegion@CWorldMap_Retail@@QAEAAUCRegion_Retail@@J@Z` -> `?GetRegion@CWorldMap@@QBEABVCRegion@@J@Z`
  - 0x00506940: `??_7CWorldMap@@6BCWorldMapBase2@@@` -> `??_7CWorldMap@@6BCIDrawWorldMap@@@`
  - 0x004B33E0: `?LoadThingsWithSectionNames@CWorldMap@@QAEXABUCSectionSet@@_N@Z` -> `?LoadThingsWithSectionNames@CWorldMap@@QAEXABV?$set@VCCharString@@U?$less@VCCharString@@@std@@V?$allocator@VCCharString@@@3@@std@@W4ELoadType@1@@Z`
  - 0x00506940: `??_7CWorldMapBase2@@6B@` -> `??_7CIDrawWorldMap@@6B@`
- No source, header or table changed in the resume; only LEAFEQ.tsv map columns were added (`logs/rows.tsv` is the stage input).

**Addresses taken (owners).** 004fb4b0 004fc130 004fc150 004fb330 004fb4d0 004fcbb0 004ff390 00828590 0063a6e0 0051d1e0 006b1580 006bdc60 004b3060 00891e30 00506940 004b33e0.

**Moves (15).** 004fb4b0 rtti_identified -> agree_pdb; 004fc130 rtti_identified -> agree_pdb; 004fc150 rtti_identified -> agree_pdb; 004fb330 split_fixable -> agree_pdb; 004fb4d0 split_fixable -> agree_pdb; 004fcbb0 split_fixable -> agree_pdb; 004ff390 split_fixable -> agree_pdb; 00828590 split_unknown -> agree_pdb; 0063a6e0 split_unknown -> agree_pdb; 0051d1e0 split_fixable -> agree_pdb; 00500eb0 split_fixable -> agree_pdb; 004fc180 split_fixable -> agree_pdb; 00506940 split_fixable -> agree_pdb; 01244ab4 split_fixable -> agree_pdb; 01244284 split_fixable -> agree_pdb.

## Landing
- Queue subject: `land: the CWorldMap unit takes its PDB spellings, 16 rows, 15 tracker moves (PLAN5 kit P4A_CWM1)`
- Body: `CWorldMap unit (PLAN6 P1 queue line 1, resumed). Ten selves respell onto their PDB names (stand-in classes CWorldMap_Methods / S replaced; GetSoundThemeAtBlock for the inferred GetSoundAtBlock), the binder rows (README, Binders) take the PDB spellings of their callees, 0x0051D1E0 becomes the Option S thin row of the ctor TU 0x005066E0 (PK_DEBT 2 lines, VT_ACCEPT 2 lines). Guarded add-only opt-ins in engine/CWorldMap.h, CMap.h and CIDrawWorldMap.h (no data member, sizeof or vtable-layout change). Every function byte-equal to HEAD (7c / 7d). Gated at d120534d97: 15 moves to agree_pdb.`

