# Plan 3 kit S2_E2T: twenty-six RTTI-named virtual members take their PDB selves in place (E2 rows from S2_15 to S2_35)

Staged and gated; nothing landed. N2 round 11, PLAN3 family E2 (RTTI name, letters only). This is a cross-kit batch of the cheapest E2 lines in the
S2 range kits: every open E2 line whose single owner row has at most 12 source lines, plus four medium ones (KIT_LINES.tsv). It was built
with `naming_batch/respell_batch.py` (prep, hand edits, build) and gated by the shared kit gate (stub `land_check.sh`).
- 26 landed rows change, all at or above 0x00840000. Two behaviour tests change with them (S2_E2T-5).
- There are 26 `reloc_bindings.tsv` adds (each row's PDB self, witnessed by the row) and 26 tracker moves.
- No header, catalog or label change.
- No excl10 address, no CENSUS_LINK/TWO_HOMES_TRIAGE.tsv address or symbol, and no N1 / K02 / K02b / n13 row is touched. No other pending kit's FILES.tsv names these rows.
- Gated on origin/FullDecomp 0cb67a4d6f (`logs/GATED_AT.txt`). The run ends with `KIT_S2_E2T_GATES_PASS` (`logs/land_check.log`).

## The change (each row's self, Ego_r.pdb spelling at the RTTI vftable slot)
Every row defines a member that sits in its class's RTTI vftable. HEAD declared it non-virtual (`QAE`) on a row-local model, and retail has it virtual.
The model now declares it virtual, with the PDB's access and const letters and parameter / return types. Where the model has a leading pad, the pad
loses the 4 bytes the vptr takes, so every member keeps its offset. Bytes and relocations are unchanged (OBJEQ_RENAME, 1 map line per row).

| rows | was | now |
|---|---|---|
| 0x00940BD0 CAIStateGroup_KidWatchHopscotch::OnActivate, 0x009454B0 CAIStateGroup_SitForMeal::InitStateGroup | `QAE` | `MAE` (protected virtual) |
| 0x0096BF70 / 0x0096BFF0 CCreatureAction_WhisperSommersault{Forward,Backward}::IsToEvadeAllHits | `QAEHXZ` (int) | `UBE_NXZ` (virtual const bool) |
| 0x0096F030 CAIStateGroup_MinionBehaviourSad::CleanupLeaf, 0x00AB6220 CKeyboardDX::IsKeyPressed | `QAE` (`int` key) | `UAE` (`EInputKey`, MS forward enum as engine/CMouse.h) |
| 0x0098D6F0 CVertexShaderConstantLayout::PeekName, 0x00A9D310 CMirroredTextureHighlightsChunk::GetChunkDescription | `QAE` | `UBE` (the latter returns `const CCharString`) |
| 0x00A013C0 CGraphicDataBank::IsUsingSurfaces, 0x00A224C0 CNavigatorAStar::GetCurrentDestination | `QAE` (`void*`) | `UBE` (`const C3DVector&`) |
| 0x00A76550 CNavSwitchableLeafNode::GetMemoryUsage | `QBE` (`long&` x4) | `MBE` (`unsigned long&` x4) |
| 0x00BAA370 / 0x00BD9820 / 0x00BD9A30 GetMorphInfo, 0x00BD93C0 PeekRenderInfoMeshBase | stand-in return structs | `UAE` / `UBE` returning `CEngineInternalPrimitiveMorphInfo*` / `const CEngineRenderInfoMeshBase*` |
| 0x00BB16E0 / 0x00BBF300 GetWorldPosition | `QAEEPAUVec3@@` | `UAE_NAAVC3DVector@@` |
| 0x00BB6CE0, 0x00BBF2B0, 0x00BBF320, 0x00BC3D00, 0x00BC3DB0, 0x00BC6810, 0x00BC6860 `Update` | `QAEXABUP@@K` / `AAUP@@` | `UAEXABVCEnginePrimitive@@K` (engine/CEnginePrimitive.h; the row's `P` derives from it and the body reads it through `static_cast`) |
| 0x00BBF360 / 0x00BC3DF0 PrimTypeMatchesGroup | `QAE_NH` | `UAE_NJ` |

Each row's `// Leaf:` line is now its full PDB self (several HEAD lines were bare names), with a `Name fix (PLAN3 S2_E2T ...)` note.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 28 staged sources / tests, 0 gained warnings |
| regrade | 26 / 26 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| rename equality | OBJEQ_RENAME PASS 26 / 26 (1 map line each) |
| residual-binder census | 0 |
| pk_all | 0 NEQ gained |
| vtgate2 | 0 objects with a vftable (no row emits one) |
| 6b | 26 row objects, 0 clashes, 0 HEAD debt; no selection change; new-self check: 650 candidate objects read, none defines a new self |
| owner link (7b) | HEAD 0 LNK2005 / 0 LNK1169; kit 0 LNK2005 / 0 LNK1169, rc=0; 0 gained |
| tracker | 26 moves, all in EXPECTED_MOVES: 26 rtti_identified -> agree_pdb; 0 addresses gain a spelling outside it |

Multi-target before/after: no self of the kit is bound at a second address (respell_batch's second-target refusal; the 6b new-self check
read 650 objects, 0 definers). LNK2005: 0 -> 0, apart from LNK1169: 0 -> 0.

## T3
- Fixes no T3 line. Adds none (T3_ADD.tsv has only its header).
- Left out, see FINDINGS: 0x00A1BFC0 (S2_E2T-2), 0x00B28B60 (S2_E2T-3), and 0x00B6CA10 / 0x00BDC130 / 0x00BF3840, whose selves live in shared candidate headers (S2_E2T-4).

No S kit follows: no COMDAT selection or GetDef / GetSubDef copy changes.

## Landing
Independent of the other kits. It touches no K02 / K02b / n13 row.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_E2T \
      "land: twenty-six RTTI-named virtual members take their PDB selves in place (PLAN3 kit S2_E2T)" \
      "PLAN3 N2 S2_E2T: objeq_rename 26 / 26, 0 LNK2005, 26 tracker moves (rtti_identified -> agree_pdb), 26 table adds; no header."
