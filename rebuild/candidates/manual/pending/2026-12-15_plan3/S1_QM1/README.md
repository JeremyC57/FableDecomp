# Plan 3 kit S1_QM1: ~CActiveQuest moves onto engine/CQuestManager.h as CQuestManager's nested class (the CQuestManager header-round probe)

Staged and gated by N3 (S1 sweep, round 4, work item 4). Nothing is landed. This kit is the coordinator-approved **one-row probe** of the CQuestManager header round: a guarded add-only opt-in with FABLE_STATIC_ASSERT_AT pinned, and step 4b showing every other includer unchanged. The probe closed.

The kit was built with `naming_batch/respell_batch.py build --headers` and gated by the shared kit gate (stub `land_check.sh`).

- **1 landed row changes:** 0x004B9B90, in place.
- **1 shared header** is replaced: `engine/CQuestManager.h`, with an add-only change.
  - Before staging, I grepped every pending kit's FILES.tsv at origin for `CQuestManager.h`. No other pending kit stages it.
  - N1's current probes stage CEnginePrimitiveRenderUtil.h, not this header.
- **Tables:** no reloc_bindings change. `self_symbols.tsv` gets 1 replaced line.
- **0 tracker moves.** The tracker keeps 0x004B9B90 at split_fixable, but its spellings go from 3 to 2. The one left is 0x004BA740's `?Dtor_004b9b90@T@@QAEXXZ`, a TWO_HOMES_TRIAGE row and so outside the sweep.
- **Scope:** 0x004B9B90 is not on identity, K04-K07 or TWO_HOMES, and is in no pending N1_* / S2_* kit. No `??_7` / `??_R` / `??_G` / `??_E` symbol. No vftable is emitted.
- **Includer grep (case-insensitive):** no landed source or test includes the row's file. Its test is standalone.
- **Gated on origin/FullDecomp** after 620c90ea47 (`logs/GATED_AT.txt`). The last line of `logs/land_check.log` is `KIT_S1_QM1_GATES_PASS`.
  - Run 1 also passed. I re-gated after adding the four callers below to OWNER_DEFINERS (S2_CST-2). The run 1 log is in `logs/`.

## The change
**Row 0x004B9B90:**
- Before: `??1CActiveQuest@@QAE@XZ`, on a row-local 0x34-byte model.
- After: the Ego_r + FableWin `??1CActiveQuest@CQuestManager@@QAE@XZ`, defined on the shared header's nested CActiveQuest (FABLE_RETAIL_CQUESTMANAGER + _ACTIVEQUEST: the Ego_r member list and the shared CCountedPointer / STLport vector members).
- The body is empty: the members are destroyed implicitly. The row's local CCharString / CRetailVector / C2DCoordI / CActiveQuest models are gone.
- The `// Leaf:` line, which was a bare `??1CActiveQuest`, becomes the full self.

**Header (add-only):**
- `engine/CQuestManager.h` gains, inside the nested CActiveQuest, a guarded `~CActiveQuest();` declaration:
  `#if defined(FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST_DTOR) && !defined(FABLE_RETAIL_CQUESTMANAGER_ACTIVATEMULTIPLEQUESTS)`, 5 lines, before the `_ACTIVEQUEST_SCRIPT` block.
- The ACTIVATEMULTIPLEQUESTS block already declares the same destructor. That block was not used here because it pulls the CScriptBase / CWorld include set, and a trial compile of the row with it timed out at 150 s.
- The header's asserts are all `FABLE_STATIC_ASSERT_AT(<pinned line>, ...)`, already pinned, so the inserted lines rename no assert typedef.

**Proof:**
- LEAFEQ PASS: 113 bytes, 4 relocations, 1 map line (the self).
- Regrade RELOCATION_MATCH with test PASS (strict headers + strict leaf).
- **Step 4b:** 188 includers of 8 headers, 1 differs, and it is the kit row only.

## Copies and definers
- The object now emits 9 pick-any copies with no home: the STLport `vector<const CRegion*>` destructor chain (`??1?$vector@PBVCRegion@@...`, `_Vector_base`, `_STLP_alloc_proxy`, `allocator`, `deallocate`, `_Destroy` / `__destroy` / `__destroy_aux`, `__true_type`).
  - All 9 are unreached: the leaf inlines them, and its relocations are those of HEAD.
  - The gate lists them and does not stop (`logs/NOHOME_gained.txt`).
  - HEAD's object emitted its own row-local equivalents, `??1?$CRetailVector@PBVCRegion@@@@QAE@XZ` and the two CCountedPointer destructors. The CCountedPointer pair now grade EQ against their homes (pk_all EQ 2).
- pk_all: NEQ 0 gained; debt copies changed 0.
- **Hand definer check** (`orphan_check.py --symbols` on the new self): 216 candidates, 0 definers.
  - Four landed rows reference it and already bind the nested spelling: 0x004B3A20, 0x004B5500, 0x004BAEF0, 0x004BB200.
  - They are in OWNER_DEFINERS.txt (S2_CST-2). Step 7b: 1 owner + 4 definers, 0 LNK2005.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| include gate (step 1) | 1 changed source path, 0 includer lines |
| header policy | 0 gained warnings, 0 notes; HDR_AS_HEAD 1 row |
| tables | none; self_symbols 1 replaced; 2+-address symbols 1027 -> 1027 |
| 3d orphans | 1 symbol leaves the tables (`??1CActiveQuest@@QAE@XZ`), 217 landed candidates, 0 define or reference it |
| regrade | 1 / 1 RELOCATION_MATCH with test PASS |
| 4b header equivalence | 188 includers, 1 differs (kit row only: yes) |
| pk_all (step 5) | EQ 2, NOADDR 9, NEQ 0 gained |
| no-home copies | 0 stopping, 9 listed (unreached), 0 booked |
| vtgate2 | 0 objects with a vftable |
| 6b | 0 clashes, 0 HEAD debt, 0 selection changes; new-self check 1 self, 0 definers |
| 7d | LEAFEQ PASS 0x004B9B90 (113 B) |
| owner link 7b | 1 owner + 4 definers: 0 LNK2005, 0 LNK1169 (HEAD 0 / 0) |
| tracker | 0 moves = EXPECTED_MOVES |

**N1_TOOLS3 lines:**
- Debt copies changed: 0.
- No-home pick-any copies: 0 stopping, 9 listed (unreached), 0 booked.
- Orphan census: 1 symbol, 217 candidates, 0.

**LNK2005, kept apart from LNK1169:** 0 and 0. **Multi-target before / after:** 44 / 44.

## Rate per kind (this kit)
| kind | lines | passed | failed (T3) | LEFT | unopened |
|---|---|---|---|---|---|
| classmove (CQuestManager round, the 0x004B9B90 nest line) | 1 | 1 | 0 | 0 | 0 |

The probe closed, so the rest of the CQuestManager round can batch as one kit behind this one. It needs this header text as its base, so it must land after S1_QM1. The batch covers:
- 0x004B43D0 (nf304 / nf386: the private DeactivateQuest overload through the nested CActiveQuest);
- 0x005FD0F0 (ContainsRegion);
- 0x0056A980 (CBoast);
- 0x004AF6D0 / 0x004AFDD0 / 0x004B0540 / 0x004B14F0 (add-only declarations);
- the T3 S1 rows nf289 0x004AF3C0 and nf294 0x004B73A0.

## T3
- **Added:** none.
- **Fixed:** none. No T3 line names 0x004B9B90.

## S kit
No S kit follows. There is no COMDAT selection change.

## Landing
This kit is independent of the other pending kits. No other pending kit stages `engine/CQuestManager.h`.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S1_QM1 \
      "land: ~CActiveQuest moves onto engine/CQuestManager.h as CQuestManager's nested class, the CQuestManager header-round probe (PLAN3 kit S1_QM1)" \
      "N3 S1 round 4, item 4 probe: 0x004B9B90 takes the Ego_r + FableWin ??1CActiveQuest@CQuestManager@@QAE@XZ on the shared header's nested CActiveQuest (FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST), with the guarded add-only opt-in FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST_DTOR declaring the out-of-line destructor (FABLE_STATIC_ASSERT_AT already pinned). LEAFEQ 113 B; step 4b: 188 includers, only the kit row differs; 9 unreached no-home STLport vector copies listed; the 4 callers already binding the nested name link with the kit (0 LNK2005). 0 tracker moves (spellings 3 -> 2; the TWO_HOMES row 0x004BA740 keeps the last)."
