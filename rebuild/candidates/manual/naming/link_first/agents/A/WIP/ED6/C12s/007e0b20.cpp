// CTCHeroSpecialMovement::~CTCHeroSpecialMovement() -- implicit destructor: release the PHeroSpecialMovementDef def pointer (count down, delete at zero, clear), then ~CTCBase
// Leaf: ??1CTCHeroSpecialMovement@@UAE@XZ
// Option S thin row (owner ruling 2026-11-24) of 0x007E08E0: the unit of the constructor of CTCHeroSpecialMovement. FableWin.pdb has both in tc_hero_special_movement.obj: the constructor with its lines (tc_hero_special_movement.cpp 18 and 19), the destructor without any.
//   There the destructor is equal to retail with all call targets. The row had an empty constructor of its own before, strong against the real one.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (none).
#include "../src/compiled/00/7e/CTCHeroSpecialMovement_CTCHeroSpecialMovement_007e08e0.cpp"
