# Plan 3 kit S2_HDRA: the CMouseDX and CMemoryAllocatorFixedSize candidate headers declare their members virtual (21 S2 rows take their PDB spellings)

Staged and gated; nothing landed. This is the PLAN3 N2 header kit S2_HDRA that the coordinator asked for after S2_SW1 (S2_SW1-6). It edits
the two candidate accessor headers. The kit was built by hand in respell_batch's file formats (respell_batch build takes no header edits) and
gated by the shared kit gate (stub `land_check.sh`). The gate includes the header equivalence of step 4b.
- 2 shared headers change: `rebuild/include/candidates/mouse_dx_accessors_compiled.h` and `fixed_size_allocator_accessors_compiled.h`.
- 18 tests change, and each of the 22 owner sources gains a full `// Leaf:` line (S2_HDRA-6).
- 22 landed rows are owners: 21 respelt, plus 0x00AB46E0 GetPos, which already has its PDB spelling and whose object is unchanged.
- 21 `reloc_bindings.tsv` adds and 21 tracker moves.
- No row below 0x00840000 is edited, and no K02 / K02b / n13 address or row is touched.
- Gated on origin/FullDecomp (`logs/GATED_AT.txt`); the run ends with `KIT_S2_HDRA_GATES_PASS` (`logs/land_check.log`).

## Changes
| file | change |
|---|---|
| `candidates/mouse_dx_accessors_compiled.h` | The 11 members PeekPos, SetInputOn, SetRecentringOn, IsRecentringOn, SetDrawCursor, IsDrawingCursor, SetMouseFiltering, IsLMBDown, IsMMBDown, IsRMBDown and SetMouseCursor become `virtual` (`UAE` / `UBE`, Ego_r + FableWin). The model already had its vptr (virtual GetPos / SetPos), so the layout is unchanged. |
| `candidates/fixed_size_allocator_accessors_compiled.h` | The 10 members ConsolidateFreeAreas .. GetFragmentation become `virtual` (`UAE`). The pad `Unknown0000[0xC1C]` becomes `Unknown0004[0xC18]`: the vptr was its first dword. Every member offset is unchanged (static asserts). |
| 18 tests | Each call on the vtable-less test storage is qualified (`p->CMouseDX::IsLMBDown()`), a non-virtual call to the same function. The GetPos test built a `CMouseDX` object, whose vtable would now name every virtual, so it takes the storage form of the other tests. |
| 22 row sources | A first line `// Leaf: <full self>`: the strict-leaf regrade needs the graded symbol named (S2_HDRA-6). Nothing else changes. |

Both header edits are line-neutral (S2_HDRA-4).

Rows: 0x00A65D30 / 0x00A65D40 / 0x00A65D50 / 0x00A65D70 / 0x00A65DA0 / 0x00A65DE0 / 0x00A65DF0 / 0x00A65E20 / 0x00A65E50 / 0x00A66550
(CMemoryAllocatorFixedSize), and 0x00AB5390 / 0x00AB5F00..0x00AB5F90 (CMouseDX). Each is proven by OBJEQ_RENAME against HEAD with
one map line, its own self. 0x00AB46E0 is proven with 0 map lines. Header equivalence is in `logs/HEADER_EQUIVALENCE.txt` and `logs/EQUIV.tsv`.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 40 staged sources / tests, 0 gained warnings |
| regrade | 22 / 22 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| header equivalence (4b) | 22 includers of the 2 headers; 22 differ, all of them kit rows (`logs/HEADER_EQUIVALENCE.txt`) |
| rename equality | OBJEQ_RENAME PASS 22 / 22 (21 one-line maps, GetPos 0) |
| pk_all | 0 NEQ gained |
| vtgate2 | no vftable objects (no row emits either class's vtable) |
| strong-definition pre-check | 0 clashes, 0 HEAD debt |
| owner link | 0 LNK2005 (HEAD 0) |
| residual-binder census | 0 after RESIDUAL_OK object truth (the hits are the owners' own sources and tests) |
| tracker | 21 moves, all in EXPECTED_MOVES: rtti_identified -> agree_pdb |

## Findings (`FINDINGS.tsv`)
- S2_HDRA-1: the includers are all kit rows.
- S2_HDRA-2: the data-word vptr.
- S2_HDRA-3: the qualified test calls.
- S2_HDRA-4: line neutrality.
- S2_HDRA-5: the kit was built by hand. respell_batch has no header mode.
- S2_HDRA-6: the Leaf lines strict leaf needs.
- S2_HDRA-7: the residual census answers.

## Landing
Independent of the other kits. It closes the 21 S2_SW1 PILOT lines marked "(S2_SW1-6)" and touches no K02 / K02b / n13 row.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_HDRA \
      "land: the CMouseDX and CMemoryAllocatorFixedSize candidate headers declare their members virtual, 21 rows take their PDB spellings (PLAN3 kit S2_HDRA)" \
      "PLAN3 N2 S2_HDRA: 2 candidate headers, objeq_rename 22 / 22, header equivalence kit rows only, 21 tracker moves, 21 table adds."
