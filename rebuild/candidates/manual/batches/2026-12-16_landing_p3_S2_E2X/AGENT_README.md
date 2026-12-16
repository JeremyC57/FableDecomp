# Plan 3 kit S2_E2X: seventeen RTTI-named virtual members take their PDB selves with the PDB return and parameter types (E2 rows from S2_09 to S2_34)

Staged and gated; nothing landed. N2 round 12, PLAN3 family E2, fifth cross-kit batch after S2_E2T / S2_E2U / S2_E2V / S2_E2W (KIT_LINES.tsv).
Built with `naming_batch/respell_batch.py` (prep, scripted edits, build) and gated by the shared kit gate (stub `land_check.sh`).
- 17 landed rows change, all at or above 0x00840000. No test changes. No shared header changes.
- `reloc_bindings.tsv`: 17 adds (each row's PDB self, witnessed by the row) and 1 delete (`?GetChunkInfo@C3DMeshFileEngineMaterialChunk@@UBE?AVCCharString@@XZ`
  at 0x00AC51D0, the old self, no binder left). 17 tracker moves.
- No catalog or label change. VT_ACCEPT.tsv records 3 vftable verdicts (S2_E2X-2).
- No excl10 address, no CENSUS_LINK/TWO_HOMES_TRIAGE.tsv address, and no N1 / K02 / K02b / n13 row is touched. No other pending kit's FILES.tsv names
  these rows.
- Gated on origin/FullDecomp 35355ce1cf (S2_E2W landed; `logs/GATED_AT.txt`). The run ends with `KIT_S2_E2X_GATES_PASS` (`logs/land_check.log`).

## The change (each row's self, Ego_r.pdb + FableWin.pdb spelling at the RTTI vftable slot; egod_carved has none of them)
The row-local model declares the member virtual with the PDB's access, const letters and types. Where the PDB type is a class the row does not model, it
is forward-declared and the row reads its own view through a same-width cast (pointer and reference parameters compile alike). Where a derived override
changes its return type, the row's local base slot model takes the same type (an override cannot differ alone). Bytes and relocations are unchanged
(OBJEQ_RENAME, 1 map line per row).

| row | was | now |
|---|---|---|
| 0x00AC51D0 / 0x00ABBE90 GetChunkInfo (C3DMeshFileEngineMaterialChunk / C3DMeshFileTrianglesChunk) | `UBE?AVCCharString@@XZ` | `UBE?BVCCharString@@XZ` (`const CCharString`; local base slot 2 too) |
| 0x00AA9DA0 / 0x00AC66E0 / 0x00ABD0D0 CreateNewInstance (HelperPoint / Cloth / Primitive chunk) | `UBEPAVCChunkedFileSuperChunk@@XZ` | `UBEPAVCChunkedFileChunk@@XZ` (forward-declared; local base slot 9 too) |
| 0x008D0AC0 CGameScriptThing::GetCurrentScriptPriority | `QBEJXZ` | `UBE?AW4EScriptAIPriority@@XZ` (MS forward enum; the implicit vptr replaces `void* m_pVtbl`) |
| 0x00AB6180 CKeyboardDX::GetKeyName | `QAE_NJAAVCWideString@@@Z` | `UBE_NW4EInputKey@@AAVCWideString@@@Z` (vptr from the leading pad) |
| 0x009D5440 CBankFileAsyncData::OnFileReadBegin | `QAE_NPAPAXK@Z` | `UAE_NPAPAXW4EThreadedFilePriority@@@Z` (engine/EThreadedFilePriority.h) |
| 0x00BC5970 CEnginePrimitiveChangerManager::RenderPrimitive | `QAE?AW4ERendered@@...` | `UAE...` (the implicit vptr replaces `void* Vtable`) |
| 0x00BC6340 CEnginePrimitiveGroupManager::RenderPrimitive | `UAEJAAVCEngineInternalPrimitiveBase@@JAAV...` | `UAE?AW4ERendered@@AAV...@@W4EEngineRenderLayer@@AAV...` (local base slot 7 too) |
| 0x00BABF70 CEnginePrimitiveManagerRepeatedZSprites::RenderPrimitive | `...@@JAAV...` | `...@@W4EEngineRenderLayer@@AAV...` |
| 0x00BCD490 CEnginePrimitiveManagerWeaponTrails::RenderSubPrimitive | `UAEXAAVCEngineSubPrimitiveBase@@J@Z` | `...@@W4ERenderPassType@@@Z` |
| 0x009E4230 CJoystick::EventScanStart | `UAE_NAAVCInputEventScanInfo@@AAVCInputEvent@@@Z` | `MBE_NPAVCInputEventScanInfo@@PAVCInputEvent@@@Z` (protected const, pointers; the counter it bumps is `mutable`) |
| 0x009FD020 CGraphicBankStateBlock::Set | `QAEXABV1@@Z` | `MAEXPBVCBankStateBlock@@@Z` (forward-declared base pointer) |
| 0x00B47980 CEngineLightingManager::FrameEnd | `UAEXJ@Z` | `UAEXABVCEngineComponentParams@@@Z` (forward-declared, unread; local secondary-base slot 2 too) |
| 0x00BCFC50 CEngineInternalPrimitiveAnimatedMesh::SetAnimation | `QAEXABUSAnimationState@@@Z` | `UAEXABVCEnginePrimitiveAnimation@@@Z` (vptr from the leading pad) |
| 0x00BC2400 CEngineInternalPrimitiveParticleMeshGroup::Update | `QAEXABUSParticleMeshGroupUpdate@@K@Z` | `UAEXABVCEnginePrimitive@@K@Z` (vptr from the leading pad) |

Each row's `// Leaf:` line is now its full PDB self (bare or truncated before in 0x00AB6180, 0x00BC6340, 0x00BABF70 and others), with a
`Name fix (PLAN3 S2_E2X ...)` note. Two flags-line fixes ride along (S2_E2X-3 / -4).

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 17 staged sources, 0 gained warnings |
| regrade | 17 / 17 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| rename equality | OBJEQ_RENAME PASS 17 / 17 (1 map line each) |
| residual-binder census | 0 |
| pk_all | 0 NEQ gained (1 NEQ copy the owners' HEAD objects also have); 0 NEQ_AMBIG in the pk logs |
| vtgate2 | 3 objects with a vftable, 3 as recorded in VT_ACCEPT.tsv (the HEAD verdict with slot 9 corrected) |
| 6b | 17 row objects, 0 clashes, 3 HEAD debt (the three inline chunk constructors, pick-any v their strong homes; each copy is byte-identical to the HEAD object's: same size and sha1 of bytes + relocations); no selection change; new-self check: 272 candidate objects read, none defines a new self |
| owner link (7b) | HEAD 0 LNK2005 / 0 LNK1169; kit 0 / 0, rc=0; 0 gained |
| tracker | 17 moves, all in EXPECTED_MOVES: 17 rtti_identified -> agree_pdb; 0 addresses gain a spelling outside it |

Multi-target before/after: no self of the kit is bound at a second address (respell_batch's second-target refusal; 6b's new-self check read 272
objects, 0 definers). LNK2005 0 -> 0, apart from LNK1169 0 -> 0.

## N1_TOOLS3 self-check (not applied at this tip; done by hand)
- NEQ_AMBIG: 0 lines in the 51 pk logs.
- HEAD-debt copies: the 3 (the inline `??0C3DMeshFileHelperPointChunk@@QAE@XZ` / `??0C3DMeshFilePrimitiveChunk@@QAE@XZ` / `??0C3DMeshFileClothChunk@@QAE@XZ`)
  are byte-identical to the HEAD objects' copies (comdats: same selection, size and sha1 of bytes + relocation names), so none counts as gained.
- No-home pick-any copies: pk_all gains none.
- Removed symbols (the 17 old self spellings): the census pairs (respell_batch prep's `head_pairs.json`) have no landed object outside the kit that
  defines or binds any of them; the 108 rows without a census entry include none whose source names both the class and the member; the one table
  line holding one of them is the line the kit deletes.

## T3
- Fixes no T3 line. Adds none (T3_ADD.tsv has only its header).
- Left out, see FINDINGS: 0x00A39C80 (S2_E2X-5), 0x00BA8070 and 0x00A25470 (S2_E2X-6).

No S kit follows: no COMDAT selection or GetDef / GetSubDef copy changes.

## Landing
Independent of the other pending kits. It touches no K02 / K02b / n13 row.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_E2X \
      "land: seventeen RTTI-named virtual members take their PDB selves with the PDB return and parameter types (PLAN3 kit S2_E2X)" \
      "PLAN3 N2 S2_E2X: objeq_rename 17 / 17, 0 LNK2005, 17 tracker moves (rtti_identified -> agree_pdb), 17 table adds, 1 delete; 3 VT_ACCEPT; no header."
