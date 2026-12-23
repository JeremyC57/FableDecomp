# C_IPRIM_1: the class tables of the engine's internal primitives name retail's own functions

Account C kit (builder CB2), from plan C5, group IPRIM: 42 rows, 26 shared headers, 20 names. Eight of the rows (0x00BBA140 and the 2D viewport's 0x00BE1B90, 0x00BE1E20, 0x00BE2190, 0x00BE2260, 0x00BE24D0, 0x00BE2540, 0x00BE25D0) are not in the plan; section 1 says why they are needed. Built with `respell_batch.py prep / build` (names in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at 02b1acd3ae. It needs no other open kit.

One more row changes with the kit and is not in its list, because its text is as at HEAD: 0x00BA7FF0 only includes 0x00BEBC50. Its object was checked with the others.

**Order.** Four of the headers are also changed by C_IPRIM_2 (CEngineInternalPrimitive2DMorphedAnimatedMesh.h, CEngineInternalPrimitiveMeshBase.h, CEngineInternalPrimitiveMorphedAnimatedMesh.h, CEngineInternalPrimitiveMorphedStaticMesh.h) and eleven by C_IPRIM_3. This kit lands first, then C_IPRIM_2, then C_IPRIM_3; both are built on it. C_PMAN_1 also comes after it: its class table for 0x00BC34D0 names 0x00BC3410.

## 1. What changes, and why

**Problem.** An internal primitive is what the engine makes from a primitive of the game: a sprite, a text, a mesh, a particle group. The rows that create one expand its constructor, and the compiler writes the class's function table into the same object. In these rows the classes were small stand-ins with one made-up virtual function (`v00`), so the table had one slot in place of 27, and that slot pointed at a function that does not exist. In a link such a table is taken as readily as a right one, and every virtual call through it goes wrong.

**Edit.** The classes get their virtual functions in retail's slot order, with the signatures of the PDBs. The six particle-group rows (0x00BB8690, 0x00BBEA70, 0x00BC1420, 0x00BC3410, 0x00BC4CD0, 0x00BE1A00) and 0x00BE21F0 now use the shared headers' classes in place of their own models. 0x00BC5B70, 0x00BC68B0, 0x00BCA8B0 and 0x00BCD600 complete the classes that they already describe; no new class model is added. In the shared headers all of it stands behind switches that are off by default.

**Result.** The tables in the 42 rows had 77 wrong slots before (`vtgate2.py` on the objects of 02b1acd3ae) and have none now.

**Names.** Each virtual function stands in its class's table at the slot of that name.

| Row | Name now | PDBs |
|---|---|---|
| 0x00B9C650 | CEngineInternalPrimitiveOcclusionBase::GetAsOcclusionPrimitive | Ego_r, FableWin |
| 0x00B9D980 | CEngineInternalPrimitiveStaticMesh::GetBoundingBoxTransform | Ego_r, FableWin |
| 0x00BBEA70 | CEnginePrimitiveManagerParticleSpriteTrailGroup::CreateInternalPrimitive | Ego_r, FableWin |
| 0x00BC2460 | CEngineInternalPrimitiveParticleMeshGroup::PrimTypeMatchesGroup | Ego_r, FableWin |
| 0x00BC3410 | CEnginePrimitiveManagerParticleMeshGroup::CreateInternalPrimitive | Ego_r, FableWin |
| 0x00BE1B80 | CEngineInternalPrimitive2DViewport::GetRenderLayerMask | Ego_r, FableWin |
| 0x00BEC8B0 | CEngineInternalPrimitiveMeshBase::CollectStats | Ego_r, FableWin |
| 0x00BE1B90 | CEnginePrimitive2DViewportManager::RenderPrimitive | Ego_r, FableWin |
| 0x00BE2260 | CEnginePrimitive2DViewportManager::CreateInternalPrimitive | Ego_r, FableWin |
| 0x00BC7A00 | ~CEngineInternalPrimitiveText | FableWin only |
| ten deleting destructors | next table | next table |

**Rows that only include another row.** These functions are made by the compiler itself: deleting destructors and one destructor. Each row now includes the row that constructs the class (its unit) and has no code of its own.

| Row | Function | PDBs | Place of the address | Unit |
|---|---|---|---|---|
| 0x00BBF180 | CEngineInternalPrimitiveParticleSpriteTrailGroup, scalar deleting destructor | FableWin only | slot 0 of 0x012A5BFC | 0x00BBEA70 |
| 0x00BC2240 | CEngineInternalPrimitiveParticleSpriteGroup, the same | FableWin only | slot 0 of 0x012A5E54 | 0x00BC1420 |
| 0x00BC3BE0 | CEngineInternalPrimitiveParticleMeshGroup, the same | FableWin only | slot 0 of 0x012A61FC | 0x00BC3410 |
| 0x00BC53E0 | CEngineInternalPrimitiveParticleLineGroup, the same | Ego_d only | slot 0 of 0x012A6474 | 0x00BC4CD0 |
| 0x00BC5F30 | CEngineInternalPrimitiveChanger, the same | Ego_d only | slot 0 of 0x012A662C | 0x00BC5B70 |
| 0x00BC7AB0 | CEngineInternalPrimitiveText, the same | Ego_r, FableWin | slot 0 of 0x012A676C | 0x00BC68B0 |
| 0x00BC7AE0 | CEngineInternalPrimitive2DText, the same | Ego_d only | slot 0 of 0x012A67E4 | 0x00BC68B0 |
| 0x00BC7A00 | ~CEngineInternalPrimitiveText | FableWin only | the call in 0x00BC7AE0 | 0x00BC68B0 |
| 0x00BCC320 | CEngineInternalPrimitiveSpriteTrail, scalar deleting destructor | Ego_r only | slot 0 of 0x012A6A4C | 0x00BCA8B0 |
| 0x00BCDE20 | CEngineInternalPrimitiveWeaponTrail, the same | Ego_d only | slot 0 of 0x012A6B24 | 0x00BCD600 |
| 0x00BE1B30 | CEngineInternalPrimitive2DParticleGroup, the same | FableWin only | slot 0 of 0x012A7E3C | 0x00BE1A00 |

The unit is in each case the manager's function CreateInternalPrimitive, which makes the object with `new`. For each of the eleven, the function in the row's object is byte-equal to retail, and the target of every call and every table store in the object was compared with Fable.exe (gate steps 4c and 4d, run ahead); none is wrong.

Four more rows had this form before and change with their unit: 0x00BB9960 (unit 0x00BB8690), 0x00BC2100 (0x00BC1420), 0x00BC5320 (0x00BC4CD0) and 0x00BA7FF0 (0x00BEBC50). Their own text is as at HEAD.

**0x00BC7A00 had the wrong class.** The row was called ~CEngineInternalPrimitive2DText. The row's line "Identity (proven)" and `ghidra_out/labels_familypass7_2026-10-27.tsv` concluded that from the caller only: the one caller is 2DText's deleting destructor. The function destroys the string at +0x60, and the string is a member of the base class Text:

- FableWin's ~CEngineInternalPrimitiveText (object Engine_Primitive_Manager_Text.obj) has 75 bytes, which is a member and a base. Ego_d gives ~CEngineInternalPrimitive2DText only 19 bytes.
- In the unit's object, compiled with the two classes as the PDBs have them, 2DText's deleting destructor calls ~CEngineInternalPrimitiveText, and Text's own has the body expanded. That is retail's picture: 0x00BC7AE0 calls 0x00BC7A00, and 0x00BC7AB0 has the same body in place.

The names table of the tracker and the catalog follow (MANIFEST_RELABEL.tsv, CATALOG_EDITS.tsv, LABELS.tsv). The label file above is not edited here; its line for 0x00BC7A00 is for account A.

**Compiler-generated destructors** (owner decision of 2026-12-19). 0x00BC7A00 and 0x00BBA140 land in the implicit form. The four conditions for 0x00BC7A00:

1. Ego_r and FableWin both mark ~CEngineInternalPrimitiveText and ~CEngineInternalPrimitive2DText as compiler-generated (compgen=1).
2. The body stores no table of its own class. It stores only 0x012354D0, the table of the root base.
3. The implicit form equals retail, 19 bytes. The class declares no destructor, and the row's old `novtable` model is gone.
4. The name is the PDB's. It is reached through slot 0 of 0x012A67E4 (0x00BC7AE0, which calls it) and stands expanded in slot 0 of 0x012A676C (0x00BC7AB0). `inline_places.py` says FOUND for 0x00BC7A00 in 0x00BC7AB0.

And for 0x00BBA140, ~CEngineInternalPrimitiveParticleGroup:

1. Ego_r and FableWin both mark it as compiler-generated (compgen=1).
2. The body stores only 0x012354D0, the table of the root base, and not the group's own table.
3. The implicit form equals retail, 62 bytes. The class declares no destructor, and the row's old `novtable` model is gone.
4. The name is the PDB's. The six deleting destructors in slot 0 of the derived groups' tables call it.

The rows of the derived groups hold a copy of this destructor now, and the row allowed no second copy; the link would stop. So it includes the unit 0x00BB8690, which emits it, and turns pick-any. Ego_r has both functions in one object, engine_primitive_manager_particle_decal_group.obj.

**C2DAlphaMaskInfo: three functions of one object.** 0x00BE21F0, the constructor of the 2D viewport primitive, expands the constructor of C2DAlphaMaskInfo (0x00BE2540) and its Reset (0x00BE24D0). With the bodies in the shared header, its object would hold a second Reset, and the link would stop. FableWin has all three in engine_primitive_2d_viewport.obj. They are one unit now: 0x00BE21F0 defines the other two as ordinary functions, with an opt-in in engine/C2DAlphaMaskInfo.h that only declares them, and the two rows include it.

Three more landed rows of the same retail object held a copy of Reset or of the constructor: the viewport manager's constructor 0x00BE1E20, its RenderSubPrimitive 0x00BE2190 and its deleting destructor 0x00BE25D0. The unit defines the first two as well, all three rows include it, and the class models that 0x00BE2190 described itself are gone. The manager's table 0x012A7ED8 now comes into each object of the unit. Two of its 13 slots named stand-ins of two other rows, at HEAD too: slot 1 (0x00BE2260) and slot 7 (0x00BE1B90). Both rows are written on the shared headers with their PDB names.

All eight functions are byte-equal to retail, and no selection changes.

**COMDAT selection.** The nine deleting destructors 0x00BBF180, 0x00BC2240, 0x00BC3BE0, 0x00BC53E0, 0x00BC5F30, 0x00BC7AE0, 0x00BCC320, 0x00BCDE20 and 0x00BE1B30 and the destructors 0x00BC7A00 and 0x00BBA140 turn pick-any, as every such function that the compiler makes itself. The selection of the other 31 rows is as before.

**Constructors in the factories.** The constructors with FABLE_FORCEINLINE in the six particle and mesh factories stood there at HEAD (3, 2, 3, 3, 3 and 3 of them); 0x00BE1A00 has two now. The kit adds the class tables around them and no new device.

**Shared headers: size checks.** The headers' 30 size checks stay, in 14 headers. They are written `FABLE_STATIC_ASSERT_AT(<line>, ..)` with the line number that they had, because the check's name contains it; so the text of the other including rows does not change.

**Shared headers for the next kits.** Eleven of the 26 headers get declarations that no row here uses yet (2DAnimatedMesh, 2DMorphedAnimatedMesh, 2DStaticMesh, AnimatedMesh, AnimatedMeshFromFile, Group, MorphedAnimatedMesh, MorphedStaticMesh, OcclusionGroup, RepeatedZSprite, StaticMeshFromFile). They are one family with one base and were checked together; C_IPRIM_2 and C_IPRIM_3 use them. The opt-in FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_CTORS is for C_IPRIM_3 too; no row here defines it.

## 2. Evidence

- Each row was compiled at HEAD and with the kit. The row's own function is byte-equal in all 42.
- Every table was compared slot by slot with Fable.exe (`vtgate2.py`): 32 objects with a table, all pass.
- Every new or changed copy of a function that has a landed row was compared with Fable.exe. One differs, in 15 rows; it is the next point.

**One unused copy that is not retail's (PK_DEBT).** 15 rows gain a copy of the constructor of STLport's `_List_base<long>` with an allocator argument. The shared headers' `list<long>` brings it, and its bytes differ from the landed 0x0042AB58. The 15 rows are 0x00BB8690, 0x00BB9960, 0x00BBA140, 0x00BBEA70, 0x00BBF180, 0x00BC1420, 0x00BC2100, 0x00BC2240, 0x00BC3410, 0x00BC3BE0, 0x00BC4CD0, 0x00BC5320, 0x00BC53E0, 0x00BE1A00 and 0x00BE1B30. For each row:

- Nothing in the object reaches the copy; the only reference is the one of its own debug section. This was checked in each of the 15 objects (`logs/PK_DEBT_REACH.txt`).
- The copy is identical to the one that the landed row 0x0053DCD0 already holds (`logs/COMDAT_CMP_list_base.txt`).
- Each row carries a PK_DEBT line and a `// Pick-any:` note, or includes a unit that has the note.

**Copies that differ from retail before and after.** One. 0x00BE25F0, the deleting destructor of the 2D viewport primitive, has a class of its own, and its object holds a copy of the constructor 0x00BE21F0 with 24 bytes for 105 (pick-any). HEAD's object has the same copy; the kit does not change it. The row can include the unit 0x00BE21F0 like the others; that comes with C_IPRIM_2.

**Two texts to compare.**

- Account A's research RS2 has texts for some of these rows (0x00BE25F0 is taken from A). For the others plan C5's texts are used: they have the same tables and use the shared headers.
- Account B wrote a text for 0x00BC3410 too. Ours is kept: it uses the shared headers, and all its tables have 27 slots.

**Types that stay local.** 0x00BC5B70, 0x00BC68B0, 0x00BCA8B0 and 0x00BCD600 keep the class models that they had. `local_models.py` finds no new one in the 42 rows.

## 3. Checks

- Build: 42 rows proven, 0 lines left. Behaviour tests: 42 PASS (`logs/kit_tests.log`).
- Includers of the 26 headers: 309 rows include one of them, directly or through another header. The text that the compiler sees changes in 30; all of them are rows of this kit.
- Pre-check with LAND_PRE=1 (`logs/precheck.log`): passed. 23 predicted moves in the tracker, 23 found; no residual binder. Two are destructors outside the kit, 0x00BC5F50 and 0x00BCC340: their deleting destructors here called them by a second name, which is gone.
- Full gate: `logs/land_check.log`.

**Outside copies.** None. The gate's list of landed rows outside the kit that hold a differing copy of a function named here (OUTSIDE_COPIES.txt) is empty; the 19 copies that landed rows and the kit's own rows hold are identical to their homes.

**Not checked, open.** Tables of the same classes in rows outside this kit are not touched; C_IPRIM_2 and C_IPRIM_3 follow.

**Changed `// Leaf:` comments.** They follow the names of the kit. A full name in place of a wrong or short one: 0x00B9D980, 0x00BBA140, 0x00BBF180, 0x00BC2240, 0x00BC3BE0, 0x00BC53E0, 0x00BC7A00, 0x00BCDE20 and 0x00BE1B30. A new line: 0x00B9C650, 0x00BBEA70, 0x00BC2460, 0x00BC3410, 0x00BC5F30, 0x00BC7AB0, 0x00BC7AE0, 0x00BCC320, 0x00BE1B80 and 0x00BEC8B0. A full name in place of a stand-in: 0x00BE1B90 and 0x00BE2260. No `// Flags:` line changes.

## Landing

- Queue subject: land: class tables of 42 internal primitive rows name retail's functions
- Body: 42 rows create or destroy an engine primitive and emitted class tables with one made-up slot in place of 27. The classes now have the virtual functions of the PDBs in retail's order; 20 functions get their PDB names, and 0x00BC7A00 is ~CEngineInternalPrimitiveText, not 2DText. The additions to 26 shared headers are off by default.
