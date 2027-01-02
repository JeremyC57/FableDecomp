# C_USED_12: six constructors and their destructors stand in one unit each

12 rows change their source, all proven by the builder on b84a951d98. Their own functions were equal to Fable.exe before and still are. The builder also proves six rows whose files do not change: the deleting destructors 0x007AFF50, 0x007E0B00, 0x008AC4B0, 0x009AC7A0, 0x00A628B0 and 0x00B37410 were thin rows of these units already. No header changes and no compiler flag changes.

## The fault

The destructors of these six classes are written by the compiler. To get them, each of our destructor rows had an empty constructor of its own. That constructor is strong, like the real one, so a link reports it twice, and if the wrong one were taken the object would stay unset.

| Class | Constructor, the unit | Destructor, now a thin row |
|---|---|---|
| `CTCBoss` | 0x007AEFD0 | 0x007AFF70 |
| `CTCHeroSpecialMovement` | 0x007E08E0 | 0x007E0B20 |
| `NCreatureMode::CModeScreamerSuperAttack` | 0x008AC3F0 | 0x008AC4D0 |
| `NBankFileManager::CRetailBank` | 0x009AC4D0 | 0x009AC7C0 |
| `CShaderBankEntry` | 0x00A62120 | 0x00A628D0 |
| `CEnginePrimitiveRendererSharedData` | 0x00B36CE0 | 0x00B36EC0 |

The constructor's file had the class with a declared destructor or with stand-in members. It has the real members now, so the compiler writes the destructor there, equal to Fable.exe. The empty constructors are gone. Each of the six constructors was strong in two different units at the head, and is in one now. logs/ownlink_unit.log counts 13 lines at the head: those six, six more because the deleting destructors above are linked beside their own unit there (such pairs are not real, GOTCHAS 2026-11-24), and the closing line. Now it counts none.

## Names and evidence

- **One object in the PDBs:** FableWin.pdb has the constructor and the destructor of each class in the same object, and gives none of the six destructors source lines: the compiler wrote them. For `CRetailBank` and `CEnginePrimitiveRendererSharedData` Ego_r.pdb also has both in one object.

| Class | Object in FableWin.pdb | Lines of the constructor |
|---|---|---|
| `CTCBoss` | tc_boss.obj | tc_boss.cpp 24 to 35 |
| `CTCHeroSpecialMovement` | tc_hero_special_movement.obj | tc_hero_special_movement.cpp 18 and 19 |
| `CModeScreamerSuperAttack` | game_script_interface_actions.obj | creature_modes.hpp 957 |
| `CRetailBank` | lib_bank_file_manager.obj | lib_bank_file_manager.hpp 44 |
| `CShaderBankEntry` | lib_shader_data_bank.obj | lib_shader_data_bank.cpp 524 to 546 |
| `CEnginePrimitiveRendererSharedData` | Engine_Primitive_Renderer.obj | none |

- **Three of the constructors may not be ordinary functions in the original.** Those of `CModeScreamerSuperAttack` and `CRetailBank` stand in headers, so they were inline there, and that of `CEnginePrimitiveRendererSharedData` has no lines, so the compiler wrote it. Our rows 0x008AC3F0, 0x009AC4D0 and 0x00B36CE0 define them strongly, as before this kit. Changing that is a question for a later kit.
- **Still different, as before:** the copy of `CAnimFilterBase`'s deleting destructor 0x0041CCE4 in the unit of 0x008AC3F0. It does the same with other instructions (`add esp, 4` in place of `pop ecx`), nothing in the unit uses it, and link_order_first.tsv has the pair.
- **Shared headers:** `CTCBoss` is the class of engine/CTCBoss.h now, and `CRetailBank` is that of fable_retail_banks.h with the map of stlport/fable_map.h. In CTCBoss.h the constructor is declared behind FABLE_RETAIL_MAZE_FIXTURE_PASS27, so the row sets that switch; a switch with a fitting name would be a header change. `CModeScreamerSuperAttack` used its header before; only the switch for the compiler's own destructor is new.
- **Local classes that stay:** `CTCHeroSpecialMovement` and `CEnginePrimitiveRendererSharedData` are still local, as in both files before, but one copy less. The header of the first declares no constructor, and that of the second has bytes in place of the `CEngineInterpolationInfo` member, whose constructor is called here. Both would be header changes. `CShaderBankEntry` has no header.

## Tests

- **Unchanged,** all 12 pass. They run models and not the objects.
- **No new object tests:** in each unit both functions are byte for byte Fable.exe's, with all call targets.

## Checks

```
build: 18 rows proven, 0 renames, 18 leafeq, 0 self respells, 0 table lines, 0 predicted moves (tracker check: matches (0 moves)), 0 lines left
3d: orphan_check rc 0
strong-definition pre-check: 18 row objects, 120 self hits compiled, 0 clashes, 0 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
OWNLINK C_USED_12: 18 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=145 LNK2005/LNK1169 lines=13; gained 0
CALLTARGETS C_USED_12: 124 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
strict leaf + headers: 25 / 25 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_USED_12 18 rows, 0 not PASS
PKGATE C_USED_12 PASS
KIT_C_USED_12_PRECHECK_PASS
```

- home_change.py --report: no row changes from strong to pick-any or back.
- logs/copies.txt has every function of the objects that changed or is not equal to its home.
- Stage hash 04bb0eef709326c3ee30b28d465d7d6473e06a86 (12 files), the sha1 of the lines "path, tab, sha1" in FILES.tsv.

## Not checked

- The game was not built or started with these files, and no plain link of all objects was made.

## Landing

- Queue subject: `land: six destructors stand with their constructors, no more empty second constructors`
- Body: `Each of these destructor files had an empty constructor of its own, only to make the compiler write the destructor. It had the real constructor's name, so a link saw two. The constructors' files have the real members now, and the compiler writes the destructors there, as it did for Fable.exe. CTCBoss and CRetailBank use the shared headers.`
