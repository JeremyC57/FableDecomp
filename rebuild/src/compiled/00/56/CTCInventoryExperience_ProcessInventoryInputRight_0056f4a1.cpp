// CTCInventoryExperience::ProcessInventoryInputRight() -- drop the pending experience spend, then the base inventory's ProcessInventoryInputRight
// Leaf: ?ProcessInventoryInputRight@CTCInventoryExperience@@UAEXXZ
// Option S thin row (owner ruling 2026-11-24) of 0x0056F03D: FableWin.pdb has both functions in tc_inventory_experience.obj, and retail's code shows that the compiler had seen 0x0056F03D when it wrote this one.
//   The row had a copy of that function before, unrolled by the speed mode, strong against the real one.
//   The unit is included below with no code of its own, and compiled with that unit's catalog flags (none).
#include "../src/compiled/00/56/CTCInventoryExperience_ResetExperienceSpendValues_0056f03d.cpp"
