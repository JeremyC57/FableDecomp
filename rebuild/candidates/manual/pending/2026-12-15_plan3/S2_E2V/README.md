# Plan 3 kit S2_E2V: thirteen larger RTTI-named virtual members take their PDB selves in place (E2 rows from S2_09 to S2_36)

Staged and gated; nothing landed. N2 round 11, PLAN3 family E2, third cross-kit batch after S2_E2T / S2_E2U (KIT_LINES.tsv). Built with
`naming_batch/respell_batch.py` (prep, scripted edits, build) and gated by the shared kit gate (stub `land_check.sh`).
- 13 landed rows change, all at or above 0x00840000. No test changes.
- There are 13 `reloc_bindings.tsv` adds (each row's PDB self, witnessed by the row) and 13 tracker moves.
- No header, catalog or label change.
- No excl10 address, no CENSUS_LINK/TWO_HOMES_TRIAGE.tsv address, and no N1 / K02 / K02b / n13 row is touched. No other pending kit's FILES.tsv names these rows.
- Gated on origin/FullDecomp 4c4955bd78 (`logs/GATED_AT.txt`). The run ends with `KIT_S2_E2V_GATES_PASS` (`logs/land_check.log`).

## The change (each row's self, Ego_r.pdb spelling at the RTTI vftable slot)
As in S2_E2T: the row-local model declares the member virtual with the PDB's access, const letters and types. A leading pad gives up the 4 bytes
the vptr takes; where the base model already has a vptr, or the class has no data, nothing moves. Bytes and relocations are unchanged
(OBJEQ_RENAME, 1 map line per row).

| rows | was | now |
|---|---|---|
| 0x008D0470 CGameScriptThing::GetCurrentStateGroupType | `QAEJXZ` | `UBE?AW4EAIStateGroupType@@XZ` (MS forward enum; the callee 0x006D5AE0 keeps its spelling) |
| 0x008F7800 CMap::DrawBlockGetSizeZAt | `QAEMJJJ` | `UBEMKKM` |
| 0x00918B50 CAIStateGroup_GazeAtWork / 0x00945CB0 CAIStateGroup_SitForMeal InitCreaturePosition | `QAE_NXZ` | `MAE_NXZ` |
| 0x0095EBF0 CAIStateGroup_BoastingCrowdMember::OnReplace | `QAEXXZ` | `MAEXXZ` |
| 0x00A23A30 CMeshBankStateBlock::GetDefault | `QAEXPAU...` | `UAEXAAVCBankStateBlock@@` |
| 0x00B3B7C0 CEngineResourceManager / 0x00B619B0 CEngineScreenEffectGlowRenderer Render | `QAEXPAU...` / `PBX` | `UAEXABVCEngineComponentRenderParams@@` |
| 0x00BACBD0 CEngineInternalPrimitiveOcclusionGroup::GetBoundingBoxTransform | `QAE` | `UAE` |
| 0x00BC55B0 / 0x00BC61C0 / 0x00BE1DF0 GetChildPrimitive | `QAEPAVCEngineInternalPrimitiveBase@@K` | `UAEPAVCEnginePersistentPrimitiveBase@@K` |
| 0x00BC57F0 CEngineInternalPrimitiveChanger::GetAsOcclusionPrimitive | `UAEPAUCEngineInternalPrimitiveVtable@@` | `UAEPAVCEngineInternalPrimitiveOcclusionBase@@` |

Each row's `// Leaf:` line is now its full PDB self, with a `Name fix (PLAN3 S2_E2V ...)` note.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 13 staged sources, 0 gained warnings |
| regrade | 13 / 13 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| rename equality | OBJEQ_RENAME PASS 13 / 13 (1 map line each) |
| residual-binder census | 0 |
| pk_all | 0 NEQ gained; 0 NEQ_AMBIG in the pk logs |
| vtgate2 | 0 objects with a vftable |
| 6b | 13 row objects, 0 clashes, 0 HEAD debt; no selection change; new-self check: 156 candidate objects read, none defines a new self |
| owner link (7b) | HEAD 0 LNK2005 / 0 LNK1169; kit 0 / 0, rc=0; 0 gained |
| tracker | 13 moves, all in EXPECTED_MOVES: 13 rtti_identified -> agree_pdb; 0 addresses gain a spelling outside it |

Multi-target before/after: no self of the kit is bound at a second address (respell_batch's second-target refusal; 6b's new-self check read
156 objects, 0 definers). LNK2005 0 -> 0, apart from LNK1169 0 -> 0.

## T3
- Fixes no T3 line. Adds none (T3_ADD.tsv has only its header).
- Left out, see FINDINGS: 0x0095E870 (S2_E2V-2), 0x00A25470 (S2_E2V-3), 0x008D03A0 (S2_E2V-4).

No S kit follows: no COMDAT selection or GetDef / GetSubDef copy changes.

## Landing
Independent of the other kits (S2_E2T / S2_E2U touch other rows). It touches no K02 / K02b / n13 row.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_E2V \
      "land: thirteen larger RTTI-named virtual members take their PDB selves in place (PLAN3 kit S2_E2V)" \
      "PLAN3 N2 S2_E2V: objeq_rename 13 / 13, 0 LNK2005, 13 tracker moves (rtti_identified -> agree_pdb), 13 table adds; no header."
