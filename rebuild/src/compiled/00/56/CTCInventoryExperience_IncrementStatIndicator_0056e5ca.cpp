// CTCInventoryExperience::IncrementStatIndicator() -- moves the stat-spending indicator down one entry, stopping at the last
// Leaf: ?IncrementStatIndicator@CTCInventoryExperience@@QAEXXZ
// Retail: Fable.exe @ 0x0056E5CA, 20 bytes; called from CTCInventoryExperience::ProcessInventoryInputDown 0x0056ECCB.
// Thin row of 0x0056ECCB (Option S): both functions belong to one unit. ProcessInventoryInputDown does not load `this` again after this call,
//   which VC7.1 does only when it has compiled this function (ecx untouched) before it in the same unit.
#include "../src/compiled/00/56/CTCInventoryExperience_ProcessInventoryInputDown_0056eccb.cpp"
