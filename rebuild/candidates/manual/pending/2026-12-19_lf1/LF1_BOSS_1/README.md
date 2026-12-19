# LF1_BOSS_1: CTCBoss::GetStrikesSinceHitHero gets its PDB name

LF1 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF1_BOSS_1.tsv`, `logs/edits.patch`). Built at 9446cbbe11. Gated at 9446cbbe11: `KIT_LF1_BOSS_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x007AED40 `?GetStrikesSinceHitHero@CTCBoss@@QAEJXZ` (was `?DrawGetEnvironment@@YIHPBE@Z`).

**Headers.** Guarded add-only opt-in `FABLE_RETAIL_CTCBOSS_GETSTRIKESSINCEHITHERO` in rebuild/include/engine/CTCBoss.h: `long GetStrikesSinceHitHero();` (non-virtual: sizeof unchanged).


**Link items cleared (1).** each row stops defining the shared stand-in spelling (a group-1 collision) and defines its own PDB spelling.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 007aed40 split_unknown -> split_fixable.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CTCBoss::GetStrikesSinceHitHero gets its PDB name, 1 rows, 1 tracker moves (LF1 kit LF1_BOSS_1)`
- Body: `Link-first group 1: 0x007AED40 defined a shared stand-in; it now defines the Ego_r/FableWin CTCBoss::GetStrikesSinceHitHero (StrikesSinceHit) on the shared class header (guarded add-only opt-in FABLE_RETAIL_CTCBOSS_GETSTRIKESSINCEHITHERO). Built at 9446cbbe11: 1 moves expected (split_unknown -> split_fixable).`
