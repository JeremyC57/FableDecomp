# ABIL
## Name
- 005edea3 ?GetAbilityMaximumLevel@CTCInventoryAbilities@@QBEJW4EHeroAbility@@@Z: Ego_r.pdb 0x0057CB0E, FableWin.pdb 0x01EBAAA2 (read). Self changes; 12 landed rows and both callers use the name already.
## Shape: Option S unit, one text
- Owner 005edea3: sr/SR11/recipes/ab_005edea3.cpp holds the whole unit (size mode, y off around the home, y back on after it). It stays strong.
- Thin rows 005eeee6 (UpgradeAbility) and 005eef84 (ForceAbilityLevelTo): own Leaf line plus `#include` of the owner's file. ab_005eeee6.cpp and ab_005eef84.cpp differ from the owner's recipe only in the Leaf; all three graded RELOCATION_MATCH.
- This removes the strong copies of the home in both callers.
## Two more rows, edited in place
- 005f3eca, 005f3f14 call 005eef84 as a member of CTCInventoryAbilities_Retail, so the link misses it. Rename the local struct to `class CTCInventoryAbilities { public:`, add `enum EHeroAbility { };`, declare ForceAbilityLevelTo(EHeroAbility, long) and IsAbilityPotentiallyAvailable(EHeroAbility) const (self of 005ee02e), cast at the calls. Their selves become ?ForceAllAbilitiesToLevel@CTCInventoryAbilities@@QAEXJ@Z and ?ForceAllAbilitiesToNextLevel@CTCInventoryAbilities@@QAEXXZ (both PDBs). No model gets wider.
- If one of them fails, leave it out; the unit does not need it.
## Settled
- Parents first: before the build list the strong copies of other landed rows in the owner object.
- First Option S kits get a look by A before queueing.
- Unclaimed: 005f3eca 005f3f14. No other sheet touches these rows.
## Tables and tests
tables.tsv holds the lines; respell_batch writes self_symbols, a reloc_bindings line leaves when its last binder is respelt (note column says KEEP where another row still needs it). Each row's test (rebuild/tests/<same path>_test.cpp) holds a copy of the row text: respell it with the row.

STATUS: READY TO TRY (compile the two thin rows in the include form, and 005f3eca 005f3f14)
