# Plan 3 kit S2_MBC: the CEnginePrimitiveManagerMeshBase constructor 0x00BEBC30 and its base call take the PDB scene list `CArray<CEngineScene*>&`

Staged and gated; nothing landed. N2 round 11. This is the cheap part of the 0x00BEBC30 class move the coordinator agreed after S2_PMC (KIT_LINES.tsv),
built with `naming_batch/respell_batch.py` and gated by the shared kit gate (stub `land_check.sh`).
- 1 landed row changes: 0x00BEBC30, at or above 0x00840000. No test changes.
  - Self: `??0CEnginePrimitiveManagerMeshBase@@QAE@PAX@Z` -> `??0CEnginePrimitiveManagerMeshBase@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z` (Ego_r.pdb + FableWin.pdb).
  - Base binder: `??0CEnginePrimitiveManagerOcclusionBase@@QAE@PAX@Z` -> the PDB `...@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z` (0x00B90270, both PDB sets; already bound by 0x00B33B50 / 0x00BC61F0 and, since S2_PMC, 0x00BABB50).
  - The row passed a stand-in `void*` of the same width, so bytes and relocations are unchanged (OBJEQ_RENAME, 2 map lines).
- No table, header, catalog or label change. 0 tracker moves (S2_MBC-1, S2_MBC-2).
- No excl10 address, no CENSUS_LINK/TWO_HOMES_TRIAGE.tsv address, and no N1 / K02 / K02b / n13 row is touched. No other pending kit names the row.
- Gated on origin/FullDecomp b9877aba9e, the tip with S2_PMC and S2_STX landed (`logs/GATED_AT.txt`). The run ends with `KIT_S2_MBC_GATES_PASS` (`logs/land_check.log`).

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 1 staged source, 0 gained warnings |
| regrade | 1 / 1 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| rename equality | OBJEQ_RENAME PASS 1 / 1 (2 map lines) |
| residual-binder census | 0 |
| pk_all | 0 NEQ gained; 0 NEQ_AMBIG |
| vtgate2 | 1 object with a vftable, OK |
| 6b | 0 clashes, 0 HEAD debt; no selection change; new-self check: 2 candidate objects read, none defines the new self |
| owner link (7b) | HEAD 0 LNK2005 / 0 LNK1169; kit 0 / 0, rc=0; 0 gained |
| tracker | 0 moves, 0 expected |

Multi-target before/after: 0x00BEBC30's self moves to its PDB spelling. Its other binder spelling (`CEnginePrimitiveGroupManager`, 2 rows) is unchanged.
0x00B90270 loses its last `PAX` object binder; its table line waits for proof (S2_MBC-2). LNK2005 0 -> 0, apart from LNK1169 0 -> 0.

## T3
- Fixes no T3 line. Adds 1 (T3_ADD.tsv): the header port of 0x00B99D90 / 0x00BC34D0 onto engine/CEnginePrimitiveManagerMeshBase.h, the class move that closes 0x00BEBC30 (coordinator request).

No S kit follows: no COMDAT selection or GetDef / GetSubDef copy changes.

## Landing
Independent of the other kits. It touches no K02 / K02b / n13 row.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_MBC \
      "land: the CEnginePrimitiveManagerMeshBase constructor and its base call take the PDB scene list CArray<CEngineScene*>& (PLAN3 kit S2_MBC)" \
      "PLAN3 N2 S2_MBC: objeq_rename 1 / 1 (2 map lines), 0 LNK2005, 0 tracker moves, 1 T3 line (the MeshBase header port); no table change."
