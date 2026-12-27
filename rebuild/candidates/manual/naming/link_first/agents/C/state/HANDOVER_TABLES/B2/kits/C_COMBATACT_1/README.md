# C_COMBATACT_1: combat actions of the hero and the guildmaster with their whole class tables

Account C kit (second builder machine): the second kit from the list of open class tables between 0x00727000 and 0x00B10000. 28 rows, five changed headers of `engine/`, three new ones. Built with `respell_batch.py prep / build` at 7664050240, gated at cc78c03793.

**On top: what needs reading**

- **Four homes go from strong to pick-any (`HOME_CHANGE.tsv`):**
  - 0x0085C360, copy constructor of `CCombatAction_ControlledStrafeJump`: pick-any. Ego_r.pdb and FableWin.pdb mark it as the compiler's; Clone calls it at 0x0085C347.
  - 0x00868430, copy constructor of `CCombatAction_GenericStrikeResponseKnockdown`: pick-any. Marked the same way in both PDBs; Clone calls it at 0x00868417.
  - 0x008E48D0, constructor of `CCombatAction_Guildmaster_ShieldFollowersRelease`: pick-any. It stands in the class: Fable.exe expands it in 0x008E20F0, and nothing in Fable.exe calls it or points to it. FableWin.pdb shows that it is written in the class, in a header: in `creature_modes.obj` it stands directly behind its first user (function 274 is 0x008E20F0, 275 the constructor, 276 to 279 `Clone` and the compiler's functions), while `Initialise` and `FinishAction` of the class stand in `combat_action_rival_heroes.obj`.
  - 0x008E4940, constructor of `CCombatAction_Guildmaster_SpeedUpFollowersRelease`: pick-any. The same, expanded in 0x008E24F0. In `creature_modes.obj` function 284 is 0x008E24F0, 285 the constructor, 286 to 289 the same four.
- **Eight more constructors are written in the class in retail as well, but stay strong and only declared here.** No other file of HEAD writes a copy, so one home is right; it is not meant as a statement about retail. FableWin.pdb has each behind its first user:
  - 0x008E4860 `CCombatAction_Guildmaster_HealFollowersRelease`: function 265 of `creature_modes.obj`, behind the FrameUpdate of the Heal mode (264); called at 0x008E003D.
  - 0x00956760 `CCombatAction_WillShieldInto`: 38 of `ai_state_group_maze.obj`; called at 0x00955BFE, 0x009564AA and 0x00977E93.
  - 0x009567F0 `CCombatAction_WillEnflameInto`: 26 of the same file; called at 0x009554F6.
  - 0x009784A0, 0x00978510 and 0x00978580, the three "into" actions of the guildmaster: 10, 15 and 20 of `ai_state_group_guildmaster.obj`; called at 0x00978043, 0x00978066 and 0x0097801D.
  - 0x008E43A0 `CCombatAction_RecoverFromDazed`: 38 of `creature_modes.obj`; called at 0x008DE62F.
  - 0x008C3930 `CCombatAction_WillHealRelease`: 66 of `combat_action_rival_heroes.obj`, behind `CCombatAction_WillHealInto::FinishAction` 0x008C2AD0 (65), which calls it at 0x008C2C0F.
- **0x00868350, the deleting destructor of `CCombatAction_GenericStrikeResponseKnockdown`, had an invented class and name.** Its home was pick-any before and stays so. It is a thin row of the constructor 0x008679C0 now.
- **Three new headers:** `CCombatAction_WillHealRelease.h`, `CCombatAction_RecoverFromDazed.h` and `CCombatAction_Guildmaster_FollowersInto.h` (three classes, like the three of `CCombatAction_Guildmaster_FollowersRelease.h`). Functions and access letters come from the class records of Ego_r.pdb and FableWin.pdb, which agree; slots from Fable.exe. `engine/_quarantine/` has a generated file with the name of the second; it was not used.
- **Sizes are those that Clone allocates in Fable.exe:** 0x114 for the classes without members, 0x118 `CCombatAction_WillEnflameInto`, 0x11C `CCombatAction_WillShieldInto`, 0x130 `CCombatAction_ControlledStrafeJump`, 0x13C `CCombatAction_GenericStrikeResponseKnockdown`. `CCombatActionBase` has 0x12C bytes in Ego_r.pdb and 0x114 in Fable.exe, so members stand 0x18 lower than in Ego_r.pdb.
- **Seven thin rows (`OPTION_S.tsv`):** 0x0085C360, 0x00868350, 0x00868430, 0x008E48D0 and 0x008E4940 are new; 0x008E4D40 and 0x008E4D60 were thin before.
- **0x008E4D40 and 0x008E4D60 joined after the first build, with unchanged text.** They are functions of the files of 0x008E50A0 and 0x008E50D0 (`Clone`). With the constructor in the class those objects have their functions in another order, and the builder compares whole objects. Five more thin rows of the same kind were claimed for this kit in case the build needs them (0x008E4BE0, 0x008E4D20, 0x009785F0, 0x00978610, 0x00978630); the builder took them, and 0x008C3B70 beside them, as rows to compare, because their file includes one that the kit changes. Their own source and test do not change and are not in `FILES.tsv`; `ROWS.txt` has 34 rows for this reason. **Nothing of these six rows is touched by this kit.**
- **`/Gr` for 0x008E20F0 and 0x008E24F0 and their thin rows 0x008E48D0 and 0x008E4940 (`CATALOG_EDITS.tsv`).** Fable.exe calls STLport's `__uninitialized_copy` 0x00768FC0 in the vector's function 0x0076ADA0 with its arguments in ecx and edx; STLport gives this function no calling convention. The rows' own functions are not affected.
- **Comment lines the build wrote:** `// Leaf:` is new in 0x008E43A0 and 0x00868350, and has the full name now in 0x0085C360 and 0x00868430; `// Flags:` is new in 0x008E20F0, 0x008E24F0, 0x008E48D0 and 0x008E4940.

## 1. What changes, and why

**Problem.** 15 rows had local classes with one or 70 virtual functions where the class has 81. The compiler then writes a class table that is too short, and a link may take it for the right one. A table counts as right when the names of all its slots fit and no copy that it uses differs from its home; in this kit both hold for all tables.

**Change.** The rows use the shared headers, or they are thin rows of a file that has the whole class. All tables below have 81 slots.

| Table | Class | Rows whose object had it wrong | Slots there |
|---|---|---|---|
| 0x01276974 | `CCombatAction_ControlledStrafeJump` | 0x0085C360 | 1 |
| 0x01277344 | `CCombatAction_GenericStrikeResponseKnockdown` | 0x008679C0, 0x00868430 | 1 |
| 0x01280644 | `CCombatAction_WillHealRelease` | 0x008C3930 | 1 |
| 0x01285C94 | `CCombatAction_RecoverFromDazed` | 0x008E43A0 | 1 |
| 0x012869BC | `CCombatAction_Guildmaster_HealFollowersRelease` | 0x008E4860 | 1 |
| 0x01286B04 | `CCombatAction_Guildmaster_ShieldFollowersRelease` | 0x008E20F0, 0x008E48D0 | 70, 1 |
| 0x01286C4C | `CCombatAction_Guildmaster_SpeedUpFollowersRelease` | 0x008E24F0, 0x008E4940 | 70, 1 |
| 0x0129461C | `CCombatAction_WillShieldInto` | 0x00956760 | 1 |
| 0x01294764 | `CCombatAction_WillEnflameInto` | 0x009567F0 | 1 |
| 0x0129846C | `CCombatAction_Guildmaster_HealFollowersInto` | 0x009784A0 | 1 |
| 0x012985B4 | `CCombatAction_Guildmaster_ShieldFollowersInto` | 0x00978510 | 1 |
| 0x012986FC | `CCombatAction_Guildmaster_SpeedUpFollowersInto` | 0x00978580 | 1 |

- **Why the other 13 rows come along:**
  - 0x0085C330 and 0x00868400 are `Clone`; their files write the copy constructors, which are thin rows now.
  - 0x00868350 is the deleting destructor that 0x008679C0 writes.
  - Eight `Clone` rows (0x008C3CB0, 0x008E4E00, 0x008E5070, 0x008E50A0, 0x008E50D0, 0x00978650, 0x00978680, 0x009786B0) had right tables, but each had its own local class; these classes stand in a shared header now.
  - 0x008E4D40 and 0x008E4D60: see the top.
- **Changed headers, each by switches that are off by default:** `CCombatAction_Guildmaster_FollowersRelease.h`, `CCombatAction_WillShieldInto.h`, `CCombatAction_WillEnflameInto.h`, `CCombatAction_ControlledStrafeJump.h`, `CCombatAction_GenericStrikeResponseKnockdown.h`.
- 0x00867A70 stays out: its table is right.

## 2. Evidence

- Slots and lengths were read from Fable.exe by the builder's table check and by gate step 6 on the finished objects: 34 OK.
- Names: those of all 28 rows stand in Ego_d.pdb as text.
- Access letters: `access_def.py`: 34 of 34 objects, 0 names with another letter, before (28 rows) and after the build.
- Copies: every function that the objects reach was compared with Fable.exe by the addresses in its own code, without any name of HEAD: 62 functions on the trial objects, 64 on the finished ones, none differs. Every name that a row calls is the one that HEAD has for that address.
- Header readers with the switches off: 66 rows can reach one of the changed headers. Their text and that of their tests after the preprocessor is the same before and after. They were not compiled.
- Checks before the gate, with the kit applied at 7664050240: pre-check PASS; step 4: 39 of 39 rows; step 4c: 217 references, 0 BAD, 2 calls whose name is not that of the home: 0x008E20F0 and 0x008E24F0 call `std::sort` by its real name, as at HEAD, and the row of its home 0x0076C1A0 still has an invented one; step 4d: 34 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- All 28 tests were run once more on the trial objects with every freed block filled with 0xDD: all pass, so none of them reads freed memory.
- Behaviour tests, `logs/kit_tests.log`: 34 rows, 0 not PASS. Each of the 28 rows has a new test that links the row's own object. 21 deliberate errors, each in a copy of a row: all 21 tests failed. The thin rows are functions of their parents' files. The callees are stand-ins, so the tests say nothing about them.

## 3. Not checked

- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: combat actions with their whole class tables (C_COMBATACT_1)`
- Body: `15 rows of combat actions had local classes, and the class tables in their objects were short. They use the shared headers now, three of them new. One deleting destructor gets its real name. No row's own function changes a byte.`
