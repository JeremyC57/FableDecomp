# Plan 3 kit N1_IDC: the world_map run's 0x004FCFE0 / 0x004FD000 become CWorldMap::SetMapAsLoading / IsMapLoading, with their two callers

Staged and gated; nothing landed. PLAN3 N1 round 3, item 1 (the 0x004FCFE0 run check; coordinator approval of the binder counts,
2026-12-15). The two selves were wrong. Every binder of the old spellings moves in this kit.
- 4 landed rows change:
  - the 2 selves are ported onto the shared `engine/CWorldMap.h` / `engine/CMapInfo.h` (no row-local model), and their files are renamed;
  - binder 0x006C20B0 is ported onto `engine/CLevelLoader.h` + `engine/CWorldMap.h` (its local CEditWorldMap / CLevelLoader / std::vector
    models are gone);
  - binder 0x0088E2A0 is respelt in place (one declaration added to its existing bodiless CWorldMap model, the NF438 form; note in HDR_GATE).
- 2 declaration-only header opt-ins:
  - `FABLE_RETAIL_CWORLDMAP_ISMAPLOADING` (CWorldMap.h, public `bool IsMapLoading(long) const`);
  - `FABLE_RETAIL_CLEVELLOADER_OBJECT_ONADD` (CLevelLoader.h, public `void OnAdd(const CLevelLoader&)` in CObject).
  - 315 includers checked; only the kit's rows preprocess differently.
- Proofs: LEAFEQ 3 / 3 (the two selves, and 0x006C20B0 whose model changed) and OBJEQ_RENAME 0x0088E2A0.
- `reloc_bindings.tsv`: 2 deletes, 1 add. **Multi-target before 45, after 45** (none of the three lines is a multi-target pair; gate step 3).
- self_symbols: 2 replaced. Step 3c: symbols at 2+ addresses 1,028 -> 1,028, widened or new 0.
- Tracker: 2 moves == EXPECTED_MOVES (0x004FCFE0 split_pdb_multi -> agree_pdb, 0x004FD000 split_unknown -> agree_pdb).
- Gated on origin/FullDecomp 241ec75f52 (`logs/GATED_AT.txt`): `KIT_N1_IDC_GATES_PASS`.

| row | was | now | evidence |
|---|---|---|---|
| 0x004FCFE0 (self) | `?SetMapAsChanged@CEditWorldMap_Methods@@QAEXHD@Z` | `?SetMapAsLoading@CWorldMap@@QAEXJ_N@Z` | stores Maps[map]+0x27 = Ego_r CMapInfo +39 Loading; Ego_r world_map.obj proc 77; FableWin proc 313; FableWin's OnAdd and Load call it |
| 0x004FD000 (self) | `?IsMapLoadedOnPlayerProximity@S@@QAEDH@Z` | `?IsMapLoading@CWorldMap@@QBE_NJ@Z` | reads +0x27 Loading; Ego_r proc 78 / FableWin proc 314; FableWin's IsLevelLoaded calls it |
| 0x006C20B0 CLevelLoader::CObject::OnAdd (binder) | `?SetMapAsChanged@CEditWorldMap@@QAEXJ_N@Z` at 0x004FCFE0 | `?SetMapAsLoading@CWorldMap@@QAEXJ_N@Z` | FableWin `?OnAdd@CObject@CLevelLoader@@QAEXABV2@@Z` calls SetMapAsLoading |
| 0x0088E2A0 CGameScriptInterface::IsLevelLoaded (binder) | `?IsMapLoadedOnPlayerProximity@CWorldMap_Retail@@QAE_NJ@Z` at 0x004FD000 | `?IsMapLoading@CWorldMap@@QBE_NJ@Z` | FableWin IsLevelLoaded calls IsMapLoading |

**The whole run (offset-decided, not order-only).**

| retail | body | name | Ego_r world_map.obj | FableWin |
|---|---|---|---|---|
| 0x004FCF60 | +0x28 read | IsMapLoadedOnPlayerProximity | 73 | 308 |
| 0x004FCF80 | +0x28 write | SetMapAsLoadedOnPlayerProximity | 74 | 309 |
| 0x004FCFA0 | CCharString::operator= on +0x1C | SetLevelScriptName | 75 | 310 |
| 0x004FCFC0 | +0x1C address | GetLevelScriptName (landed) | 76 | 311 |
| 0x004FCFE0 | +0x27 write | SetMapAsLoading | 77 | 313 |
| 0x004FD000 | +0x27 read | IsMapLoading | 78 | 314 |
| 0x004FD020 | PMap->InitCachedVolumes | PostLoadInitialise (landed) | 79 | 317 |

- Ego_r CMapInfo: +39 Loading, +40 LoadedOnPlayerProximity. FableWin's extra procs (312, 315, 316) are debug-only.
- The real `CEditWorldMap::SetMapAsChanged` is a different function: Ego_r edit_world_map.obj proc 25 (0x00889280), FableWin proc 43.
- 0x004FCF60 / 80 / A0 are not in the manifest: they sit in the gap after AllocateMapUID (`manifest-gaps.tsv`). They get
  `LABELS.tsv` lines, not manifest relabels.

## File, catalog and manifest changes
- Renamed (FILES.tsv add + delete):
  - `00/4f/CEditWorldMap_SetMapAsChanged_004fcfe0(.cpp, _test.cpp)` -> `00/4f/CWorldMap_SetMapAsLoading_004fcfe0`;
  - `00/4f/CWorldMap_IsMapLoadedOnPlayerProximity_004fd000` -> `00/4f/CWorldMap_IsMapLoading_004fd000`.
- CATALOG_EDITS.tsv: 0x004FCFE0 Module CEditWorldMap -> CWorldMap; Source / TestSource of both.
- MANIFEST_RELABEL.tsv:
  - 0x004FCFE0 CEditWorldMap::SetMapAsChanged -> CWorldMap::SetMapAsLoading;
  - 0x004FD000 IsMapLoadedOnPlayerProximity -> IsMapLoading.
- LABELS.tsv: 0x004FCF60 / 0x004FCF80 / 0x004FCFA0 (above).

## Tests
- The self tests call the new member names.
- 0x006C20B0's test keeps a byte-layout model of the loader / object (the row now uses the shared headers, so its object binds the
  shared CWorldMap). It defines `CWorldMap::SetMapAsLoading` (shared header) to record the calls, with no local std::vector.
- 0x0088E2A0's test model renames its member.

## Rows at or above 0x00840000
0x0088E2A0. The coordinator passed it to N2 as an exclusion. It is in no pending S2_* kit.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 8 sources / tests, 0 gained warnings, 1 note (0x0088E2A0's existing local CWorldMap model gains a declaration) |
| 3c one name, one address | 1,028 -> 1,028, widened or new 0 |
| residual census | 0 |
| regrade | 4 / 4 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| header equivalence | 315 includers, 2 differ (kit rows only) |
| pk_all | 0 NEQ gained |
| 6b | 0 clashes; 2 new selves, no other object defines them |
| leaf / rename equality | LEAFEQ 3 / 3, OBJEQ_RENAME 0x0088E2A0 |
| owner link (7b) | 0 LNK2005 gained |
| tracker | 2 moves == EXPECTED_MOVES |

## T3
No line struck. One port line is proposed (T3_ADD.tsv): 0x0088E2A0 still models CWorld / CWorldMap locally (SHARED_HEADER_AVAILABLE
at HEAD); a CGameScriptInterface header port would remove it.

## Landing
Independent of the other pending kits (no shared file).

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh N1_IDC \
      "land: the world_map run's 0x004FCFE0 / 0x004FD000 become CWorldMap::SetMapAsLoading / IsMapLoading on the shared header, and their two callers bind them by name (PLAN3 kit N1_IDC)" \
      "PLAN3 N1 N1_IDC: 2 self ports (renamed files) + 2 binder respells, LEAFEQ 3 / 3 + OBJEQ 1, 2 header opt-ins, 3 table lines (multi-target 45 -> 45), 2 tracker moves to agree_pdb."
