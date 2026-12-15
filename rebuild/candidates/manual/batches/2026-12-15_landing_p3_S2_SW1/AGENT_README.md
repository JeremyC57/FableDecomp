# Plan 3 kit S2_SW1: forty S2 rows take their PDB spellings in place (the cross-range shape sweep: virtual letter and pointer -> reference)

Staged and gated; nothing landed. PLAN3 N2 shape-sweep kit S2_SW1 (FAMILY_RANK.tsv ranks 1 and 2, kit S2_07), built with
`naming_batch/respell_batch.py` and gated by the shared kit gate (stub `land_check.sh`).
- 40 landed rows change, all at or above 0x00840000, from the S2_08..S2_36 ranges.
- 23 `reloc_bindings.tsv` adds and 40 tracker moves.
- No row below 0x00840000 is edited, and no K02 / K02b / n13 address or row is touched.
- Gated on origin/FullDecomp 51c33138d9 (`logs/GATED_AT.txt`); the run ends with `KIT_S2_SW1_GATES_PASS` (`logs/land_check.log`).

## Rate (PILOT.tsv, 73 sweep lines)
- **40 PASS, 8 HELD, 25 NOT_ATTEMPTED.**
- In-place attempts: **40 / 48 = 83 %**. The 25 not attempted have no row-local model to respell: 21 come from two candidate accessor
  headers (S2_SW1-6), and 4 are header rounds or a data-word base.

## Changes (each proven by OBJEQ_RENAME against HEAD, one map line per row; Ego_r + FableWin spellings)
| rows | was | now |
|---|---|---|
| 23 virtual-letter rows: 0x008C0620 / 0x008C0FB0 / 0x008C4810 / 0x008C6B20 / 0x008C8180 / 0x008CA310 / 0x008CB500 / 0x008F5060 / 0x008F5220 `CCreatureAction_*::PerformAction`; 0x00931010 / 0x00932990 / 0x00956CE0 `IsRunnable`; 0x009357F0 / 0x0093A080 / 0x0094BB20 / 0x009574D0 / 0x00958000 / 0x0095C1F0 `CAIStateGroup_*::Update`; 0x00A65260 `CMemoryAllocatorVariableSize::GetAllAllocatedAreas`; 0x00BC5C50 / 0x00BC65D0 / 0x00BE23F0 `SetChildPrimitive`; 0x00BE2310 `AddChildPrimitive` | `QAE` / `QBE` | `virtual` (`UAE` / `UBE`), declared in the row's own local class |
| 17 constructors: 0x008C4EA0 ScorpionCharge, 0x008C7FD0, 0x008E4770 ScorpionRecover, 0x008E6880, 0x008E6A70 CastStrengthMultiStrike, 0x008EC6A0, 0x008ED650, 0x00945410, 0x00953120 / 0x009531C0 / 0x00953260 / 0x00953300 / 0x00953370 / 0x00953630, 0x009567F0, 0x00977100, 0x00A76580 CNavQuadTreeNode | pointer arguments (`PAV` / `PBV`) | references (`AAV` / `ABV`); the body takes `&x` where the base wants a pointer |

0x008C0620's local class is rewritten with its `bool Landed` member at +0x114 and `virtual void PerformAction()` (same layout).

`reloc_bindings.tsv`: 23 adds, one for each virtual-letter self (the PDB spelling, witnessed by its own row). Nothing is deleted.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 40 staged sources, 0 gained warnings |
| regrade | 40 / 40 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| rename equality | OBJEQ_RENAME PASS 40 / 40 |
| pk_all | 0 NEQ gained |
| vtgate2 | 27 objects with a vftable, 27 OK |
| strong-definition pre-check | 0 clashes; 2 HEAD debts, unchanged from HEAD (0x00953630's pick-any CEnginePrimitiveHandle constructor v the strong 0x0041BE50; 0x00A76580's pick-any CANavQuadTreeNode constructor v the strong 0x00A76370) |
| owner link | 0 LNK2005 gained (HEAD 3, new 3) |
| residual-binder census | 0 |
| tracker | 40 moves, all in EXPECTED_MOVES: 17 split_fixable -> agree_pdb (the constructors), 23 rtti_identified -> agree_pdb (the virtual-letter selves, added by hand: S2_SW1-3) |

## Findings (`FINDINGS.tsv`)
- S2_SW1-1: the sweep's yield.
- S2_SW1-2: the census was run at HEAD for 4 uncached owners and 2 caller rows. Object truth clears the residual hits.
- S2_SW1-3: the G2 prediction gap, fixed by hand.
- S2_SW1-4: the virtual letter fails on a vptr-less model or a destructor. 7 rows held.
- S2_SW1-5: 0x008E46D0's PDB second argument is a creature (held).
- S2_SW1-6: the two candidate accessor headers. These 21 lines need header edits, which respell_batch does not take.

`T3_ADD.tsv` books the header work: 8 lines.

## Landing
Independent of the other kits; touches no K02 / K02b / n13 row.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_SW1 \
      "land: forty S2 rows take their PDB spellings in place, virtual letters and pointer-to-reference constructors (PLAN3 kit S2_SW1)" \
      "PLAN3 N2 S2_SW1: objeq_rename 40 / 40, 0 LNK2005 gained, 40 tracker moves, 23 table adds; 8 held, 25 header-first (T3_ADD)."
