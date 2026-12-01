# HP38 landing (2026-12-01): F569-1 / -2 / -3, three add-only header opt-ins and three NF569 rows onto their PDB selves

Hand-back: `pending/2026-12-01_hp38_handback/UNITS/hp38_u1`. agree_pdb 32,676 -> 32,685 (10 expected moves, exactly).

## Headers (add-only, pin_asserts 0)
engine/CTCHeroExperience.h `FABLE_RETAIL_CTCHEROEXPERIENCE_COMBODECREASE`, engine/CTCInventoryExperience.h
`FABLE_RETAIL_CTCINVENTORYEXPERIENCE_SPENDACTIONS`, engine/CTCCombat.h `FABLE_RETAIL_CTCCOMBAT_FRAMEUPDATE`.

## Rows
- 0x006D8770 -> `?ResetExperiencePickUpMultiplier@CTCHeroExperience@@QAEXXZ` (catalog relabel; new self-contained test); binds
  UpdateComboMultiplier / OnComboMultiplierDecrease (0x006D7F20 / 0x006D7E70 close; two stand-in lines deleted).
- 0x00576C0B -> `?ProcessExperienceActionAssign@CTCInventoryExperience@@QAEXXZ`; three `_Methods` callee lines replaced.
- 0x00736AE0 -> `?FrameUpdate@CTCCombat@@EAEXXZ`; two `_Methods` lines replaced, one deleted.

## Coordinator checks
- Old-spelling census: the `_Methods` classes' other landed users (0x00572672 / 0x00572689 and nine CTCCombat_Methods rows) do not call the
  replaced callees (named only in comments); helper_6d7f20 / base_6d7e70 only in 0x006D8770.
- Independent includer sample (u1 hunks only, 9 rows disjoint from HP38's 11: two opt-in definers + one plain includer per header): grades
  equal HEAD v overlay, 18 / 18 objects SYMS_EQUAL / SECTIONS_EQUAL.
- land_all: pre, lander 3 / 0 held, multi-target 21 -> 21, tracker exactly 10 moves, pk clean, witness clean (no derived adds).
  T3: 6 lines closed (`naming/T3_CLOSED_HP38.tsv`).
