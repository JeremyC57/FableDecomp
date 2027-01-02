// CTCBoss::~CTCBoss() -- implicit destructor of the boss thing component: destroy the Effects and HelperCreatures intelligent-pointer vectors, release the boss def, then ~CTCBase
// Leaf: ??1CTCBoss@@UAE@XZ
// Option S thin row (owner ruling 2026-11-24) of 0x007AEFD0: the unit of the constructor of CTCBoss. FableWin.pdb has both in tc_boss.obj: the constructor with its lines (tc_boss.cpp 24 to 35), the destructor without any.
//   There the destructor is equal to retail with all call targets. The row had an empty constructor of its own before, strong against the real one.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (none).
#include "../src/compiled/00/7a/CTCBoss_CTCBoss_007aefd0.cpp"
