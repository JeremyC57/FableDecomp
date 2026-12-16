# Plan 3 kit S1_SIG5: both OnHeroBoast members take the nested CQuestManager::CBoast, and CAnimFilterOf3Groups::Clone becomes its PDB virtual

Staged and gated by N3 (S1 sweep, round 3). Nothing is landed. The kit mixes two kinds (allowed by ruling Q1) to save a gate round:
- the OnHeroBoast signature pair, which the coordinator assigned after S1_ECS landed;
- the one letters_virtual Clone row of the three already-virtual ones (round-2 note) whose object stores no vftable.

Built with `naming_batch/respell_batch.py` (prep / build) and gated by the shared kit gate.

- **3 landed rows change**, all below 0x00840000. No header, test or catalog change.
- **Tables:** `reloc_bindings.tsv` gets 3 adds and 1 delete. `self_symbols.tsv`: 3 replaced.
- **3 tracker moves** (`EXPECTED_MOVES.tsv` = the tracker; one of them was measured by the build, see FINDINGS.tsv).
- **Scope:**
  - No identity-screen, excl10, K04-K07 or two-homes entry; no pending kit names these rows; no T3 line.
  - No rename-map line holds a vftable symbol, and none of the 3 objects stores a vftable (vtgate2: 0 objects).
- **Includer grep** (EXTRA_RULES): no landed source or test includes any of the three files. No row is made thin, renamed or deleted. Gated on b54dd9b9f2, the N4_TOOLS2 tip, so step 1 ran include_gate.py.
- **Shared headers:** none staged. engine/CQuestManager.h is only included by the two rows (an existing retail branch, unchanged), so step 4b has nothing to compare and no pending kit overlaps.
- Gated on origin/FullDecomp b54dd9b9f2 (`logs/GATED_AT.txt`). The last line of `logs/land_check.log` is `KIT_S1_SIG5_GATES_PASS`.

## Changes (Ego_r + FableWin for every name)
| row | self / binding | change | proof |
|---|---|---|---|
| 0x00784920 CTCCreatureGroupBoastingCrowd::OnHeroBoast | self `?OnHeroBoast@CTCCreatureGroupBoastingCrowd@@QAEXPBVCBoast@CQuestManager@@@Z` (was `...PBUCBoast@@@Z`) | the local `struct CBoast` stand-in gives way to `engine/CQuestManager.h` (retail branch, `FABLE_RETAIL_CQUESTMANAGER`). Its nested CBoast has the Ego_r layout, Evil at +0x18, as the row read it | OBJEQ_RENAME PASS (1 map line) |
| 0x00783C50 CTCBoastingCrowdControl::OnHeroBoast | self `?OnHeroBoast@CTCBoastingCrowdControl@@QAEXPBVCBoast@CQuestManager@@@Z` (was `...QAEXJ@Z`) and its call to 0x00784920 (was `...CTCCreatureGroupBoastingCrowd@@QAEXJ@Z`) | the `long` stand-in parameter becomes `const CQuestManager::CBoast*` through the same header | OBJEQ_RENAME PASS (2 map lines) |
| 0x0073E2F0 CAnimFilterOf3Groups::Clone | self `?Clone@CAnimFilterOf3Groups@@UBEPAVCAnimFilterBase@@XZ` (was `...UAEPAU1@XZ`) | const, with the virtual's base-typed return (CAnimFilterBase forward declared). The copy is handed back as its base view (offset 0) | OBJEQ_RENAME PASS (1 map line) |

Each row carries a `// Naming (N3 S1_OHB)` or `// Naming (N3 S1_LV2)` comment with its evidence.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 3 staged sources, 0 gained warnings |
| tables | 4 lines (3 add, 1 delete), misses 0; multi-target 44 -> 44, none new; self_symbols 3 replaced, 2+-address symbols 1027 -> 1027 |
| 3d orphans | 4 symbols lose their last address; 27 landed candidate objects; 0 orphans |
| regrade | 3 / 3 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| pk_all (step 5) | NEQ 0 gained; debt copies changed 0 |
| no-home copies | 0 gained |
| vtgate2 | 0 objects with a vftable |
| 6b | 0 clashes, 0 HEAD debt, selection changes 0. New-self check: 3 new selves, 0 definers |
| 6b blind-spot check (coordinator interim rule, partial: the cache covers about 62 % of rows) | no `$S/orphan_cache` object defines (`D`) any of the 3 new selves |
| 7c | OBJEQ_RENAME PASS 3 / 3 |
| owner link 7b | 3 owner objects: 0 LNK2005, 0 LNK1169 (HEAD 0 / 0) |
| tracker | 3 moves = EXPECTED_MOVES; no address gains a spelling outside it |

**N1_TOOLS3 lines:**
- Debt copies changed: 0.
- No-home pick-any copies: 0 gained, 0 booked, 0 stopping.
- Orphan census: 4 symbols, 27 candidates, 0 orphans.

**LNK2005, kept apart from LNK1169:** 0 and 0 (HEAD 0 and 0). **Multi-target before / after:** 44 / 44.

**Earlier gate runs, as S1_LV2** (`logs/land_check_lv2_run1.log`, `logs/land_check_lv2_run2.log`):
- The two other already-virtual Clone rows, 0x004AB210 and 0x0073EA70, passed OBJEQ_RENAME.
- Each stopped at vtgate2, "owner differs from its HEAD verdict". The row emits its class's vftable, and the respell removes one BAD slot from it.
- Both are dropped from this kit. The coordinator has since ruled an improvement-only VT_ACCEPT allowed, so they move to the next S1 kit (the Alloc kit) with VT_ACCEPT files (LEFT.tsv says so).

## Tracker moves (3)
- 0x0073E2F0: rtti_identified -> agree_pdb.
- 0x00784920: split_unknown -> agree_pdb.
- 0x00783C50: split_unknown -> split_fixable. The self is now the PDB spelling, but 0x0056A980 still binds its stand-in `?OnHeroBoast@CTCBoastingCrowdControl@@QAEXPBUCBoast@@@Z`. The build's tracker check measured this move; respell_batch had not predicted it, and it is copied into EXPECTED_MOVES.

## Rate per kind
| kind | lines | passed | failed (T3) | LEFT | unopened |
|---|---|---|---|---|---|
| letters_virtual (round 2: 12 left) | 3 opened here | 1 (0x0073E2F0) | 0 | 2 moved to the Alloc kit (0x004AB210, 0x0073EA70; built, dropped here at vtgate2, then the improvement-only VT_ACCEPT ruling) | 9: the 7 other Clone rows (S2_LV1 header-port precedent), 0x004FB2B0, 0x00698430 |
| signature (OnHeroBoast, coordinator-assigned, no pool line) | 3 (2 selves + 1 binding) | 3 | 0 | 0 | 0 |

## T3
- **Added** (`T3_ADD.tsv`): 0x0056A980 CTCBoastUI::BoastTaken. It is the last binder of 0x00783C50's stand-in spelling, and it needs its local CBoast / CBoastList models ported onto engine/CQuestManager.h.
- **Fixed:** none. T3_PORT_QUEUE.tsv has no line for these rows.

## S kit
No S kit follows. No COMDAT selection change.

## Landing
    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S1_SIG5 \
      "land: both OnHeroBoast members take the nested CQuestManager::CBoast, and CAnimFilterOf3Groups::Clone becomes its PDB virtual (PLAN3 kit S1_SIG5)" \
      "N3 S1 kit: 0x00784920 and 0x00783C50 take their Ego_r + FableWin OnHeroBoast spellings through engine/CQuestManager.h (nested CBoast), and the 0x00783C50 -> 0x00784920 call moves with them; 0x0073E2F0 Clone takes the const base-typed virtual spelling. OBJEQ_RENAME 3/3; 4 table lines; 3 tracker moves (0x0073E2F0 rtti_identified and 0x00784920 split_unknown -> agree_pdb, 0x00783C50 split_unknown -> split_fixable); 1 T3 line (0x0056A980)."
