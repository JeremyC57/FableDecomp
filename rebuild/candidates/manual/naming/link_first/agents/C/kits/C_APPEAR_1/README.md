# C_APPEAR_1: appearance components, the look, the rigid body, the projectile trap and the bed with their whole class tables

Account C kit (second builder machine): the last kit of components from the list of open class tables between 0x00727000 and 0x00B10000. 26 rows, five changed headers of `engine/`, four new ones. Built with `respell_batch.py prep / build` at dadc03fe30, gated at cb7d2c4003.

**On top: what needs reading**

- **One home goes from strong to pick-any (`HOME_CHANGE.tsv`): 0x007A6650, constructor of `NTCMessages::CMessageOnMeshReplaced`: pick-any.** It is written in the class: FableWin.pdb gives it the source line `tc_messages.hpp` 82, a header (`srclines.py`). Fable.exe expands it in 0x007A69F0; no call or jump goes to 0x007A6650, and no word of the file holds its address. FableWin.pdb has it as function 14 of `tc_graphic_appearance_replaceable_mesh.obj`, directly behind its only user, `ReplaceMeshByIndex` (13); `fwcallers.py` shows the same. It is a thin row of 0x007A69F0 now.
- **Eight deleting destructors get their real names** and are thin rows of the file that writes the class table; they are pick-any without a line in `HOME_CHANGE.tsv`, because the compiler makes them: 0x007276D0, 0x00728590, 0x00755460, 0x0075C020, 0x007894EF, 0x007A6BE0, 0x007A6DF0 and 0x007E1AA0, each pick-any.
- **0x00727C20 and 0x007E1990, two `GetMeshesUsed`, get their real names:** the argument is `std::vector<NGraphicAppearance::CMeshInfo>&`. They named two other vector types, and slot 2 of 0x01266520 and 0x0126FFB4 stayed open for that reason.
- **`/Gr` for 0x00727C20 and 0x007E1990 (`CATALOG_EDITS.tsv`).** Fable.exe calls STLport's `__uninitialized_copy` 0x004C2AD0 in the vector's function 0x007091A0 with its arguments in ecx and edx; STLport gives this function no calling convention. The rows' own functions are not affected.
- **Four new headers:** `CTCSimpleAppearanceMorph.h` (0x14 bytes), `CTCProjectileTrap.h` (0x74), `NTCMessages_CMessageOnMeshReplaced.h` (4) and `NGraphicAppearance_CTCGraphicAppearanceMultipleStaticMeshes.h` (0x20). Functions and access letters come from the class records of Ego_r.pdb and FableWin.pdb, which agree; slots from Fable.exe; members from Ego_r.pdb. 0x007E1990 reads `CMultiStaticMeshDef.h` of C_OPENTAB_2, which only declares the class of the entries, so the row includes `CMultiStaticMeshEntryDef.h` before it.
- **Five changed headers, each by a switch that is off by default:** `CTCRandomAppearanceMorph.h`, `CTCPhysicsRigidBody.h`, `CTCActionUseBed.h` and `NGraphicAppearance_CTCGraphicAppearanceReplaceableMesh.h` get one switch `FABLE_RETAIL_VT_...` for the constructor, the destructor and every virtual function; `NGraphicAppearance_CMeshInfo.h` gets `FABLE_RETAIL_CMESHINFO_CONSTRUCT` for the two constructors that both PDBs have. Fable.exe has the first one only expanded.
- **0x007EBDD0 and 0x004DAC1A, destructor and deleting destructor of `CTCActionUseBed`, are left out.** With the right name 0x004DAC1A (28 bytes, compiled for size) would have a differing copy (83 bytes) in the object of 0x007EBDD0, which the class table there uses: VC7.1 takes the destructor in line. With the destructor compiled for size the copy is equal, but the destructor is not; with the destructor kept out of line the copy has 30 bytes. HEAD's object has the 83 bytes already. So slot 0 of 0x0123F784 in the object of 0x004DABBC has the right bytes, and its home keeps the old name.
- **One descriptive name stays: `g_bLookConstructedOnce`, 0x013BAD59, in 0x00753170,** as at HEAD. It is no static of the constructor: Fable.exe uses the address there (0x00753279, 0x00753283) and in the function 0x00751790 (0x00751791, 0x0075179B), 17 bytes that test and set it and have no row, no caller and no pointer. Very likely 0x00751790 is `CTCLook::InitialiseConsoleVariables`, expanded in the constructor, and the variable is its static `initialised` (`local_statics.tsv`: Ego_r.pdb and FableWin.pdb, `tc_look.obj`). Open work for a later kit, because it needs a new row.
- **`// Leaf:` and `// Flags:` lines written by the build:** none. The two lines `// Flags: /Gr` were written with the sources.

## 1. What changes, and why

**Problem.** The rows had local classes that listed one or a few virtual functions. The compiler then writes a class table that is too short, and a link may take it for the right one. A table counts as right when the names of all its slots fit and no copy that it uses differs from its home; in this kit both hold for all tables but one name, that of 0x004DAC1A.

**Change.** The rows use the shared headers, or they are thin rows of a file that has the whole class.

| Table | Class | Rows | Slots |
|---|---|---|---|
| 0x012664A4 | `CTCSimpleAppearanceMorph` | 0x00727580, 0x007276D0 | 30 |
| 0x0126653C, 0x01266520 | `CTCRandomAppearanceMorph` | 0x00728000, 0x00727B40, 0x00728590 | 30, 5 |
| 0x01269744, 0x012697B8 | `CTCLook` | 0x00753170, 0x00753290, 0x00755460 | 28, 5 |
| 0x0126996C | `CTCPhysicsRigidBody` | 0x0075AA80, 0x0075A480, 0x0075C020 | 98 |
| 0x0126B90C | `CTCProjectileTrap` | 0x00787DDC, 0x007894EF | 32 |
| 0x0126CB54 | `NTCMessages::CMessageOnMeshReplaced` | 0x007A69F0, 0x007A6650, 0x007A6BE0 | 2 |
| 0x0126CB7C, 0x0126CB60 | `NGraphicAppearance::CTCGraphicAppearanceReplaceableMesh` | 0x007A66A0, 0x007A66F0, 0x007A6DF0 | 28, 5 |
| 0x0126FFCC, 0x0126FFB4 | `NGraphicAppearance::CTCGraphicAppearanceMultipleStaticMeshes` | 0x007E14C0, 0x007E1510, 0x007E1AA0 | 28, 5 |
| 0x0123F784 | `CTCActionUseBed` | 0x004DABBC | 32 |

- The second table of the four classes with two is that of the base `CAGraphicAppearanceComponent`, at +0x0C in the object.
- **Records (`VT_GONE.tsv`):** 0x00728000 and 0x007A6650 no longer write a table under a name that the class does not have.
- **0x0071EE70, `CCountedPointer<CTCAppearanceMorphBase::CMeshMorphSet>::~CCountedPointer`:** 0x007276D0 calls it by this name, and its home has it too: `??1?$CCountedPointer@VCMeshMorphSet@CTCAppearanceMorphBase@@@@QAE@XZ` instead of a name with an invented pointee. The name stands in FableWin.pdb and in Ego_d.pdb. The pointee follows from the only caller in Fable.exe, 0x007276D6 in 0x007276D0, which destroys the member `PMeshMorphSet` of `CTCSimpleAppearanceMorph`. The binding line of the old name goes with the kit. `reloc_alias_fixes.tsv` and `reloc_audit.tsv` still have old lines on 0x0071EE70 and 0x007276D0, with names that no source has now. Tools wrote these lists; the kit leaves them.

## 2. Evidence

- Slots and lengths were read from Fable.exe by the builder's table check and by gate step 6 on the finished objects: 24 OK, 2 BETTER.
- Names: those of 24 rows stand in Ego_r.pdb, FableWin.pdb and Ego_d.pdb, those of 0x0071EE70 and 0x007A6650 in FableWin.pdb and Ego_d.pdb.
- Access letters: `access_def.py`, which compares the access and virtual letter of every name in the objects with the PDBs: 26 of 26 objects, 0 names with another letter, before and after the build.
- Copies: every function that the objects reach was compared with Fable.exe by the addresses in its own code, without any name of HEAD: 33 functions, none differs.
- Names in those copies: the copy of `std::vector<CMeshInfo>::_M_insert_overflow` in 0x00727C20 and 0x007E1990 calls `__uninitialized_copy<CMeshInfo*, CMeshInfo*>`, and the home 0x004C2AD0 has the name of the instance for `const CMeshInfo*`. This is right: the home 0x007091A0 calls the same name, and `reloc_bindings.tsv` has both names at 0x004C2AD0, where the two instances have the same bytes. All other names are those of the homes.
- Copies that a row gains against HEAD and that differ from their home: none, on the trial objects.
- Header readers with the switches off: 324 rows can reach one of the changed headers. Their text and that of their tests after the preprocessor is the same before and after, values of `__LINE__` included. They were not compiled.
- Checks before the gate, with the kit applied at dadc03fe30: pre-check PASS; step 4: 30 of 30 rows; step 4c: 105 references, 0 BAD; step 4d: 26 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 26 rows, 0 not PASS. Each of the 26 rows has a new test that links the row's own object. The old ones tested a model and not the row.
  - The constructors run on memory filled with 0xAB: each byte that the constructor has to set is compared, and each other one has to stay.
  - The destructors run with a living and a dead thing and with every combination of members that are empty, the last holder or one of several.
  - `GetMeshesUsed` runs with 0 to 5 meshes and with and without room in the list.
  - 24 deliberate errors, each in a copy of a row: all 24 tests failed. The functions made by the compiler have none.
  - All tests were run once more with every freed block filled with 0xDD: all pass, so none of them reads freed memory.
  - The callees are stand-ins, so the tests say nothing about them.

## 3. Not checked

- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

1 in 1 rows. The bytes of the copy equal Fable.exe. The name that it calls is right and stands in the table at the top; its home has another name at HEAD, so no landed row defines the name. Each object has a copy of the function itself, compiler-made and equal to Fable.exe.

| Row | Copy | It calls | Fable.exe calls | At HEAD already |
|---|---|---|---|---|
| 0x00727580 | `??_GCTCSimpleAppearanceMorph@@UAEPAXI@Z` | `??1?$CCountedPointer@VCMeshMorphSet@CTCAppearanceMorphBase@@@@QAE@XZ` | 0x0071EE70 `??1?$CCountedPointer@VCUnprovenPointee_0071ee70@@@@QAE@XZ` | yes |

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: appearance components, look, rigid body, projectile trap and bed with whole class tables (C_APPEAR_1)`
- Body: `Fifteen constructors, destructors and one member function had local classes, and the class tables in their objects were short. They use the shared headers now, four of them new. Eight deleting destructors, two GetMeshesUsed, one constructor and one destructor of a counted pointer get their real names. No row's own function changes a byte.`
