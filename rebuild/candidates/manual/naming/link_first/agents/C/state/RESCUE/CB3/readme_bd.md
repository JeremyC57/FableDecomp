# C_BLOCKDEF_1: the family of CCombatAbilityBlockDefBase under its PDB names

Account C kit (builder CB3). 18 rows and 2 shared headers; no compiler flag changes. Built with `respell_batch.py prep / build` (`--model`, `--hand`, `--headers`) at BASESHA, gated at GATEDSHA.

**1. The homes 0x00453E51 go from strong to pick-any** (`HOME_CHANGE.tsv`; one home, `~CCombatAbilityBlockDefBase`). The four conditions of `EXTRA_RULES.md` (2026-12-19) hold:

- The type records of Ego_r.pdb and of FableWin.pdb both flag the destructor as compiler-generated (attribute 107).
- The bytes in Fable.exe store no class table of the class itself, only those of its bases. A destructor written by hand stores its own first.
- The implicit form gives the bytes and the calls of Fable.exe.
- Ego_r.pdb and FableWin.pdb both have the name.

**2. Rows outside the kit that include an edited row:** JOINED

**3. The header `engine/CCombatAbilityBlockingData.h` was on the list of A's editor ED1 (mentioned there, not edited) and is taken from it.**

## 1. What changes, and why

**Problem.** The class tables of `CCombatAbilityBlockDefBase` and of its four attack classes name a deleting destructor, `Copy` and `GetSizeofClass`. These functions were landed under made-up names, two of them of other classes: 0x00453E51 was `CAIStateGroup_HoverWanderAroundThing_dtor`, and 0x00463BDB was `CCombatAbilityFlourishCounterAttackDef::Copy`. The four constructors had their own cut-down copies of the classes, so their class tables had one slot.

**Change.** The whole family is on the shared headers and has its PDB names.

**5 deleting destructors, now thin rows of the constructor** (slot 0 of the class table; "`??_E` in" names the PDBs that have the vector form of the same function, Fable.exe has one function for both):

| Row | Name at HEAD | Name now | PDB | `??_E` in | Class table | Row it includes | Bytes |
|---|---|---|---|---|---|---|---|
| 0x004549CE | `?ScalarDeletingDestructor@CCombatAbilityBlockDefBase@@QAEPAXI@Z` | `??_GCCombatAbilityBlockDefBase@@UAEPAXI@Z` | Ego_d | Ego_r, FableWin | 0x01232E04 | 0x00453E2D | 28 |
| 0x00454A00 | `?ScalarDeletingDestructor@CCombatAbilityBlockUnarmedAttackDef@@QAEPAXI@Z` | `??_GCCombatAbilityBlockUnarmedAttackDef@@UAEPAXI@Z` | Ego_d | FableWin | 0x01232E6C | 0x00453E6A | 28 |
| 0x00454A32 | `?ScalarDeletingDestructor@CCombatAbilityBlockLightWeaponAttackDef@@QAEPAXI@Z` | `??_GCCombatAbilityBlockLightWeaponAttackDef@@UAEPAXI@Z` | Ego_d | FableWin | 0x01232ED4 | 0x00453E84 | 28 |
| 0x00454A64 | `?ScalarDeletingDestructor@CCombatAbilityBlockHeavyWeaponAttackDef@@QAEPAXI@Z` | `??_GCCombatAbilityBlockHeavyWeaponAttackDef@@UAEPAXI@Z` | FableWin | Ego_d | 0x01232F3C | 0x00453E9E | 28 |
| 0x00454A96 | `?CCombatAbilityBlockProjectileWeaponAttackDef_scalar_deleting_destructor@@YIPAXPAVCCombatAbilityBlockProjectileWeaponAttackDef@@HI@Z` | `??_GCCombatAbilityBlockProjectileWeaponAttackDef@@UAEPAXI@Z` | FableWin | Ego_d | 0x01232FA4 | 0x00453EB8 | 28 |

**1 destructor that the compiler writes, now a thin row of the constructor:**

| Row | Name at HEAD | Name now | PDB | Row it includes | Bytes |
|---|---|---|---|---|---|
| 0x00453E51 | `?CAIStateGroup_HoverWanderAroundThing_dtor@@YIXPAUCAIStateGroup_HoverWanderAroundThing@@@Z` | `??1CCombatAbilityBlockDefBase@@UAE@XZ` | Ego_r, FableWin | 0x00453E2D | 25 |

**The four attack classes** (`CCombatAbilityBlock...Def`):

| Class | Class table | Constructor | `Copy`, slot 19 | `GetSizeofClass`, slot 20 |
|---|---|---|---|---|
| `UnarmedAttack` | 0x01232E6C | 0x00453E6A | 0x00463BDB | 0x00453E80 |
| `LightWeaponAttack` | 0x01232ED4 | 0x00453E84 | 0x00461B98 | 0x00453E9A |
| `HeavyWeaponAttack` | 0x01232F3C | 0x00453E9E | 0x00461D0D | 0x00453EB4 (landed, not in the kit) |
| `ProjectileWeaponAttack` | 0x01232FA4 | 0x00453EB8 | 0x00461D2C | 0x00453ECE (landed, not in the kit) |

- The four constructors keep their names, bytes and calls. They are on the shared header of their class with its existing switch `..._DEF_OVERRIDES`, and all 25 slots of each class table are right.
- `Copy` is `*this = static_cast<const Class&>(*other)`. The two base assignments stand in line and call 0x00431F10 and 0x00461BB7. Each function is compiled with the speed setting: with the size setting VC7.1 writes a jump to the base class's assignment. 0x00461B98 called 0x00431F10 and 0x00461BB7 under made-up names of its own.
- 0x00461BB7 is `??4CCombatAbilityBlockingData@@QAEAAV0@ABV0@@Z` (was `CCombatAbilityBlockingData_Retail`), the assignment that the compiler writes. A helper in an anonymous namespace has the one assignment that makes the compiler write it. It calls 0x00453F18 under its PDB name `??4CCombatAbilityData@@QAEAAV0@ABV0@@Z`; the landed row of 0x00453F18 still has a made-up name (A's row), so this call has a binding line.
- 0x00453E2D, the constructor of `CCombatAbilityBlockDefBase`, is on the shared header and calls 0x00453DE0 under that row's landed PDB name. The header with the base class stands in a region compiled for size, because the copy of the deleting destructor 0x0044C45E of `CCombatAbilityData` ends in `pop ecx` in Fable.exe.

**Two shared headers get switches, off by default.** With the switch off, every including row compiles the text it had.

| Header | Switch | What it does | Used by |
|---|---|---|---|
| `engine/CCombatAbilityBlockDefBase.h` | `FABLE_RETAIL_CCOMBATABILITYBLOCKDEFBASE_CTOR` | declares the constructor and leaves the destructor to the compiler | 0x00453E2D, the four constructors, `Copy` and `GetSizeofClass` rows |
| `engine/CCombatAbilityBlockingData.h` | `FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA_ASSIGN` | declares the assignment, so that it is a call: undeclared, the four `Copy` objects hold a copy of 81 bytes against 55 in Fable.exe | the four `Copy` rows |

**Effect, measured on the objects before and after** (every section except debug data): EFFECT

**Records.** `RENAME.tsv`, `SELF_SYMBOLS.tsv` and the binding lines of the callers: the new names. 

**Comments.** The 13 renamed rows have a `// Leaf:` comment with the new name; the 6 thin rows also have a `// Name:` line with the PDB.

## 2. Evidence

- **Names**: both PDBs for `~CCombatAbilityBlockDefBase`, `??4CCombatAbilityBlockingData`, `Copy` of the projectile class and `GetSizeofClass` of the light class. FableWin.pdb only (one PDB) for the other three `Copy` functions and for `GetSizeofClass` of the unarmed class.
- **Addresses**: each virtual function stands in the table of its class at the slot given above and nowhere else in Fable.exe.
- **0x00453E80 and 0x00453E9A are functions of their own.** Each constructor ends in `ret` right before (0x00453E7F, 0x00453E99), each of the two is `push 0x58; pop eax; ret`, and slot 20 of the class table points at it. FableWin.pdb lists constructor, `Copy` and `GetSizeofClass` of each class as three separate functions; Ego_r.pdb has `GetSizeofClass` of the light class as a function of its own at 0x00462325. The landed twins 0x00453EB4 and 0x00453ECE have the same place behind their constructors.
- **Bytes and calls**: every function of the kit equals Fable.exe at its address, call targets included.
- Checks before the gate, with the kit applied at PREBASE: STEPS
- Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

## 3. Counts by list entry

- The kit closes these lines of the list of names without a landed function: 4, in the constructors 0x00453E6A, 0x00453E84, 0x00453E9E and 0x00453EB8, which call `~CCombatAbilityBlockDefBase` by its name. The function 0x00453E51 has that name now.

## 4. Not checked, and left out

- 0x00453F18 keeps its landed name; it is not a row of this kit.
- `CCombatAbilityBlockCounterAttackDef` and `CCombatAbilityFlourishCounterAttackDef` have another base class and are not here.
- The order of functions in a linked image was not looked at.

## Landing
- Queue subject: `land: the CCombatAbilityBlockDefBase family takes its PDB names and the shared headers (C_BLOCKDEF_1)`
- Body: `The class tables of CCombatAbilityBlockDefBase and its four attack classes name functions that were landed under made-up names, two of them of other classes. Five deleting destructors, one destructor, four Copy functions, two GetSizeofClass functions and the assignment of CCombatAbilityBlockingData take their PDB names; the five constructors are on the shared headers, so their class tables are complete. The homes 0x00453E51 go from strong to pick-any, because the original compiler wrote it. No function changes a byte.`
