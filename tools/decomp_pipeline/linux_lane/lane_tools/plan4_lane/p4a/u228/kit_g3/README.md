# PLAN5 kit P4A_U228: CPersistContext::Transfer<CDefString> (0x0045228F), 1 tracker move

PLAN5 agent A, round 17 (2026-12-17). Built alone at the coordinator's direction (step-5 answer of 2026-12-17), outside the under-five bar.

- **Queue subject:** `land: CPersistContext::Transfer<CDefString> binders respelt onto the member template, 1 tracker move (PLAN5 kit P4A_U228)`
- **Body:** `0x0045228F is the CDefString instance of the one-argument member template CPersistContext::Transfer<T> (best-evidence; both PDBs name the template, not this instance). Binders 0x00463BFF, 0x00458D6F, 0x004E5D08 and 0x007E1E30 drop the non-template stand-in ?Transfer@CPersistContext@@QAEXAAVCDefString@@@Z. One reloc_bindings replace line (old -> new), so land_check step 5 maps HEAD's copy of the inline under its new name; 0x007E1E30's inline copy (pick-any, 60 bytes v retail 55) is HEAD's existing debt. 1 DESCRIPTIVE add.`

## Tracker move: 1
| address | from | to | name |
|---|---|---|---|
| 0x0045228F | split_unknown | agree_descriptive | `??$Transfer@VCDefString@@@CPersistContext@@QAEXAAVCDefString@@@Z` |

## Owners (4, leafeq at step 7d with the stand-in -> template map)
0x007E1E30 CCarriedReadableDef::Transfer, 0x00463BFF CMeleeCombatAbilityDef::Transfer, 0x00458D6F CThingShotDef::Transfer, 0x004E5D08 CTrapDef::Transfer.

## Tables
- reloc_bindings: 1 replace (`?Transfer@CPersistContext@@QAEXAAVCDefString@@@Z -> ??$Transfer@...`, target 0x0045228F, witness 0x00463BFF).
- DESCRIPTIVE: 1 add (0x0045228F).
- RESIDUAL_OK: 1 line (textual census hits in other rows; step 3d finds no landed object that defines or references the stand-in).

## Gate history
- Round 16 (inside P4A_MIX16 g3): step 5 pk NEQ on 0x007E1E30's copy (a delete plus an add, unmapped). Rebuilt with one replace line.
- g2 (base 2112f5f022): CHAIN_STOP pk NEQ 1: HEAD's stand-in copy graded NOADDR and was not mapped by the replace line (gate blind spot; coordinator fix 8407f689fe).
