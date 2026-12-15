# Plan 3 kit S2_E2U: twenty-three more RTTI-named virtual members take their PDB selves in place (E2 rows from S2_23 to S2_36)

Staged and gated; nothing landed. N2 round 11, PLAN3 family E2, second cross-kit batch after S2_E2T (KIT_LINES.tsv). Built with
`naming_batch/respell_batch.py` (prep, hand / scripted edits, build) and gated by the shared kit gate (stub `land_check.sh`).
- 23 landed rows change, all at or above 0x00840000. No test changes.
- There are 23 `reloc_bindings.tsv` adds (each row's PDB self, witnessed by the row) and 23 tracker moves.
- No header, catalog or label change.
- No excl10 address, no CENSUS_LINK/TWO_HOMES_TRIAGE.tsv address, and no N1 / K02 / K02b / n13 row is touched. No other pending kit's FILES.tsv names these rows.
- Gated on origin/FullDecomp 37baf6bd47 (`logs/GATED_AT.txt`). The run ends with `KIT_S2_E2U_GATES_PASS` (`logs/land_check.log`).

## The change (each row's self, Ego_r.pdb spelling at the RTTI vftable slot)
As in S2_E2T: the row-local model declares the member virtual with the PDB's access, const letters and types. A leading pad gives up the 4 bytes the
vptr takes; where the class already had a vptr, or has no data, nothing moves. Bytes and relocations are unchanged (OBJEQ_RENAME, 1 map line per row).

| rows | was | now |
|---|---|---|
| 0x00A42E70 CLipSyncDataBank::NotifyBankSize | `QAEXKABUCArray_CBankFileDataTypeCount@@` | `MAEXKABV?$CArray@VCBankFileDataTypeCount@@@@` (forward-declared CArray template) |
| 0x00AC4F50 CMirroredTextureHighlightsChunk::WriteToFile | `UAEXAAVCDataOutputStream@@J` | `UBEXAAVCDataOutputStream@@AAVCChunkedFileSaver@@` |
| 0x00B6C9B0 CLandscapePatchTesselator::GetBridgeVertexBufferAsCArray | `QAEPAUSBridgeVertex_00b6c9b0@@` | `EAEPAE` (private virtual, unsigned char*) |
| 0x00BF6CD0 CLandscapeBackgroundSubNodeSplitBranch::InvalidateEdge | `QAEXJJJJ` | `UAEXJJJW4LANDSCAPE_EDGE_STRIP_SIDE@@` (the callee 0x00BF67F0 keeps its HEAD spelling) |
| 0x00B242A0 CEngine::ClipBox | `QAE` | `UBE` |
| 0x00BBBB00 CEnginePrimitiveManagerDecal::RenderSubPrimitive, 0x00BACED0 CEnginePrimitiveManager2DSprites::Render2DPrimitive | `QAE` with `long` / stand-in pointers | `UAE` with the PDB enums / references (read through the row's views) |
| 0x00BC7E50, 0x00BACFD0, 0x00BB6A50, 0x00BBA440, 0x00BC5B70, 0x00BC64F0, 0x00BC68B0, 0x00BCD600 CreateInternalPrimitive | `QAEPAVCEngineInternalPrimitiveBase@@J` | `UAEPAVCEngineInternalPrimitiveBase@@W4EEnginePrimitiveType@@` |
| 0x00AAE190, 0x00AAF5B0, 0x00ABAE50, 0x00AC4EC0 GetChunkInfo | `QBE?AVCCharString@@` / `UAE?AV` | `UBE?BVCCharString@@` |
| 0x00B9BFA0, 0x00BA6EF0, 0x00BD27F0, 0x00BE1A80 GetSupportedTypes | `QAEXAAUCRetailVector_dword@@` | `UBEXAAVCEnginePrimitiveTypeList@@` |

Each row's `// Leaf:` line is now its full PDB self, with a `Name fix (PLAN3 S2_E2U ...)` note.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 23 staged sources, 0 gained warnings |
| regrade | 23 / 23 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| rename equality | OBJEQ_RENAME PASS 23 / 23 (1 map line each) |
| residual-binder census | 0 |
| pk_all | 0 NEQ gained (2 NEQ copies the owners' HEAD objects also have); 0 NEQ_AMBIG in the pk logs |
| vtgate2 | 8 objects with a vftable, 8 OK |
| 6b | 23 row objects, 0 clashes, 0 HEAD debt; no selection change; new-self check: 506 candidate objects read, none defines a new self |
| owner link (7b) | HEAD 1 LNK2005 + 1 LNK1169 (rc=145); kit 1 LNK2005 + 1 LNK1169, the same symbol; 0 gained (S2_E2U-4) |
| tracker | 23 moves, all in EXPECTED_MOVES: 23 rtti_identified -> agree_pdb; 0 addresses gain a spelling outside it |

Multi-target before/after: no self of the kit is bound at a second address (respell_batch's second-target refusal; 6b's new-self check read
506 objects, 0 definers). LNK2005: 1 -> 1 (pre-existing InsertGrow stand-in clash between 0x00BA6EF0 and 0x00BD27F0), apart from LNK1169: 1 -> 1.

## T3
- Fixes no T3 line. Adds 1 (T3_ADD.tsv): the STLport port of 0x00BA6EF0 / 0x00BD27F0 that ends their InsertGrow LNK2005 (S2_E2U-4).
- Left out, see FINDINGS: 0x00A84E40 (S2_E2U-2), 0x00B6D6A0 (S2_E2U-3).

No S kit follows: no COMDAT selection or GetDef / GetSubDef copy changes.

## Landing
Independent of the other kits (S2_E2T touches other rows). It touches no K02 / K02b / n13 row.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_E2U \
      "land: twenty-three more RTTI-named virtual members take their PDB selves in place (PLAN3 kit S2_E2U)" \
      "PLAN3 N2 S2_E2U: objeq_rename 23 / 23, LNK2005 1 -> 1 (pre-existing, booked), 23 tracker moves (rtti_identified -> agree_pdb), 23 table adds, 1 T3 line; no header."
