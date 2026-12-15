# Plan 3 kit S2_PMC: nine primitive-manager constructors and their base take the PDB scene list `CArray<CEngineScene*>&`, closing 0x00BACDB0

Staged and gated; nothing landed. N2 round 11, the cross-kit line 0x00BACDB0 (S2_32 / S2_33 / S2_34 straddle) with its owner rows' own B6a selves (KIT_LINES.tsv).
Built with `naming_batch/respell_batch.py` (prep, scripted edits, build) and gated by the shared kit gate (stub `land_check.sh`).
- 10 landed rows change, all at or above 0x00840000. No test changes.
- There are 3 `reloc_bindings.tsv` deletes: the two stand-in spellings of 0x00BACDB0 and one of 0x00B90270, each with no binder left. The PDB spellings are already in the table.
- There are 10 tracker moves. No header, catalog or label change.
- No excl10 address, no CENSUS_LINK/TWO_HOMES_TRIAGE.tsv address, and no N1 / K02 / K02b / n13 row is touched. No other pending kit's FILES.tsv names these rows.
- Gated on origin/FullDecomp 77ec8776b6 (`logs/GATED_AT.txt`). The run ends with `KIT_S2_PMC_GATES_PASS` (`logs/land_check.log`).

## The change (Ego_r.pdb / FableWin.pdb spellings; 0x00BBEAF0's self is one-PDB)
Each row is a primitive-manager constructor. Its own parameter and the base constructor it calls took a stand-in `CEngineSceneArray*` or `void*`.
Both now take `CArray<CEngineScene*>&` (a forward-declared CArray template and CEngineScene). A reference has the pointer's width, so the bytes
and relocations are unchanged; OBJEQ_RENAME passes with 2 map lines per row (self + base).

| rows | self now | base binder now |
|---|---|---|
| 0x00BAD040 2DSprites, 0x00BB6E00 ParticleDecalGroup, 0x00BBA480 Decal, 0x00BC4D90 ParticleLineGroup, 0x00BC6B50 Text, 0x00BC7E90 Lines | `??0CEnginePrimitiveManager<X>@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z` (was `PAUCEngineSceneArray@@`) | `??0CEnginePrimitiveManager@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z` 0x00BACDB0 (was `PAUCEngineSceneArray@@`) |
| 0x00BACF70 Sprites, 0x00BB6A30 WeatherMask | the same form (was `PAX`) | 0x00BACDB0 (was `PAX`) |
| 0x00BBEAF0 ParticleSpriteTrailGroup | `...@@QAE@AAV?$CArray@PAVCEngineScene@@@@ABV?$CCountedPointer@VCEnginePrimitiveManagerSpriteTrails@@@@@Z` (one-PDB, S2_PMC-4) | 0x00BACDB0 |
| 0x00BABB50 RepeatedZSprites | the same form | `??0CEnginePrimitiveManagerOcclusionBase@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z` 0x00B90270 |

Each row's `// Leaf:` line is now its full PDB self, with a `Name fix (PLAN3 S2_PMC ...)` note.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 10 staged sources, 0 gained warnings |
| regrade | 13 / 13 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf): the 10 kit rows plus 0x00BB18E0, 0x00BB9980 and 0x00BBBBA0, unchanged rows the gate adds to its regrade set (`rp/oracle.tsv` in the lane) |
| rename equality | OBJEQ_RENAME PASS 10 / 10 |
| residual-binder census | 0 |
| pk_all | 0 NEQ gained (8 NEQ copies the owners' HEAD objects also have); 0 NEQ_AMBIG in the pk logs |
| vtgate2 | 10 objects with a vftable, 10 OK |
| 6b | 0 clashes; 12 HEAD debt lines, unchanged (S2_PMC-5); no selection change; new-self check: 100 candidate objects read (10 compiled), none defines a new self |
| owner link (7b) | HEAD 0 LNK2005 / 0 LNK1169; kit 0 / 0, rc=0; 0 gained |
| tracker | 10 moves = EXPECTED_MOVES: 9 split_fixable -> agree_pdb (8 selves + 0x00BACDB0), 0x00BBEAF0 split_unknown -> agree_unverified; 0 addresses gain a spelling outside it |

Multi-target before/after: 0x00BACDB0 goes from 3 binder spellings (PDB 8, stand-in 7, `PAX` 2) to 1 (the PDB spelling, 17 binders), and closes.
0x00B90270 goes from 3 spellings to 2 (S2_PMC-3). 0x00BACF70 keeps a placeholder binder at 0x00BCE070 (S2_PMC-2). LNK2005 0 -> 0, apart from LNK1169 0 -> 0.

## T3
- Fixes no T3 line. Adds none.
- The leftovers are class moves or header ports of the same family, not parameter fixes: 0x00BCE070 (S2_PMC-2), and 0x00B99D90 / 0x00BC34D0 with 0x00BEBC30 (S2_PMC-3). The coordinator may book them; they are the next MeshBase / Sprites header round.

No S kit follows: no COMDAT selection or GetDef / GetSubDef copy changes.

## Landing
Independent of the other kits; S2_E2U / S2_E2V touch other rows of the same classes, not these files. It touches no K02 / K02b / n13 row.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_PMC \
      "land: nine primitive-manager constructors and their base take the PDB scene list CArray<CEngineScene*>&, closing 0x00BACDB0 (PLAN3 kit S2_PMC)" \
      "PLAN3 N2 S2_PMC: objeq_rename 10 / 10, 0 LNK2005, 10 tracker moves, 3 table deletes; no header."
