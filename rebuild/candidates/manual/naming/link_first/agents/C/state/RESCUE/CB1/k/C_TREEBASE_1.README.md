# C_TREEBASE_1: the constructors of empty STLport maps get their names

Account C link-first kit, @@NALL@@ rows, no header, 16 names.

## What was wrong

Fourteen small functions of Fable.exe build the empty tree of a map. They stood under names like `ListNode_Init_J`, `Alloc_24ByteStruct_7`, `TextureFormat_Handler_10` and `HashBucket_Init`, each with node and owner structs of its own. Their callers, the map constructors, have the right names already and called them under other spellings.

## What to read

- **0x0059B32A** has a source of its own: one explicit instantiation of the map constructor.
- **The other 15 rows are thin rows.** Each includes the landed file whose object holds the function: the file of the map constructor, or of 0x00456CE1.

| Map | Tree constructor | Constructor of the tree base | Called from map constructor |
|---|---|---|---|
| map<EOpinionReactionType, bool> | 0x00451957, was `ListNode_Init_J` | 0x00451135, was `ListNode_AllocateNode_Variant_J` | 0x00453447 |
| map<EOpinionDeedType, bool> | 0x00451998, was `ListNode_Init_K` | 0x00451182, was `ListNode_AllocateNode_Variant_K` | 0x00453465 |
| map<EObjectAugmentationType, long> | 0x004DD383, was `TextureFormat_Handler_10` | 0x004DBA62, was `Alloc_24ByteStruct_7` | 0x004DF8E9 |
| map<void*, float> | 0x004DD4B1, was `TextureFormat_Handler_15` | 0x004DBBBA, was `Alloc_24ByteStruct_11` | 0x004DF9A0 |
| map<CDateAndTime, CWideString> | 0x00593B3F, was `HashBucket_Init` | 0x00593351, was `Alloc_48ByteStruct_2` | 0x00594803 |
| map<FRONTEND_SCREEN, NUISystem::CComponent*> | 0x0059B06E, was `Render_InitializeNode_24Byte` | 0x0059AF5F, was `Allocate_24Byte` | 0x0059B32A |
| map<EClothingSuitPart, bool> | 0x005BB066, was `List_InitializeEmpty_24Bytes` | 0x005BAC2E, was `Allocate_24Bytes` | 0x005BB3D1 |

The same functions of four more maps are in two other kits: 0x00485AC5, 0x004857BC and 0x00486055 of map<CWideString, bool> in C_OPENTAB_5, and the tree bases 0x004DB97B, 0x004DB9C8 and 0x004DBAAF in C_CARDVEC_1.

The two other rows:

- 0x0059B32A is map<FRONTEND_SCREEN, NUISystem::CComponent*>::map(). It was `map_T_0059b32a::map`.
- 0x00456CFF is ``COpinionReactionMaskDef::`scalar deleting destructor'``. It was a free function with a class of its own. It is slot 0 of the class table 0x01233D84 in the file that 0x00451957 and 0x00451135 include, so it is in the kit.

**On top.** Nothing was changed beside the task.

## Names

- **How the types are known.** Every tree constructor has one call, from its map constructor, and every base has one call, from its tree constructor. The map constructors have their names from FableWin.pdb and Ego_d.pdb.
- **0x0059B32A** is called at 0x0059541D for `CFrontEndManager::m_mapScreens`. FableWin.pdb and Ego_d.pdb have the name.
- **0x00456CFF** stands in all three PDBs.
- **The 14 tree names** are in no PDB, because the PDB builds use another STL. They have lines in descriptive_names.tsv, as the three tree constructors of C_OPENTAB_2.

## Tests

- **All 16 tests are new.** They were models that ran a copy of the code in the test itself; now each links the row's object.
- The tests have a malloc and a free of their own. They check: one allocation of the right size, the result, the header pointer, what is written to the node and to the tree, and that nothing else is written. The test of 0x00456CFF checks the order: the nodes freed, the header node freed, the base destructor, and operator delete only when bit 0 of the flag is set.
- Four of the objects name operator delete in functions that do not run here (0x00451135, 0x00451957, 0x00593351, 0x00593B3F). Their tests define operator delete themselves and fail when it is called; /alternatename would not do, because the C library has one too.
- **Controls.** 54 wrong objects fail (four of them call operator delete at the end) and the 16 right models pass. For every tree and base constructor one of them asks for a node of the wrong size; the full set (11 wrong ones for a tree or map, 7 for a base, 9 for the destructor) ran on 0x00451957, 0x0059B32A, 0x00451135 and 0x00456CFF.

## Proof

- **Bytes.** All @@NALL@@ rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** @@TABLES@@
- **Copies that the rows use.** @@COPIES@@
- **Copies outside the kit (step 6b).** @@OUTSIDE@@
- **Selection change (step 7d).** @@SELG@@
- **Step 7b (owner link).** @@STEP7B@@
- **Tests.** @@TESTS@@
- **Rows that include the headers (--headers).** @@INCL@@
- **Call targets (step 4c).** @@CALLS@@
- **Things (ROWDATA).** @@ROWDATA@@
- **Local models.** @@LOCALS@@

**Names closed.** @@MOVES@@

**NONAME lines** (calls to a name without a home, in the objects of the rows): @@NONAMEX@@

**Signature check** (pdb_sig_check.py): @@SIG@@

**LEFT.tsv.** @@LEFTX@@

**Not checked.** The game was not run.

## Open work

- 0x004301C9, 0x0043006F and 0x0043024E are the same three functions of one more map. 0x0043024E has no caller in Fable.exe, so the type of the map is not known.
- **0x00679560 and 0x0067C570,** two rows outside the kit, hold copies of 0x00451135 (27 bytes, the home 22) and of 0x00451957 (56 bytes, the home 42), as at HEAD. No relocation in the two objects refers to the copies. There the compiler makes the tree functions for speed, in Fable.exe for size. The kit does not touch the two files.
- COpinionReactionMaskDef has no shared header; its class stands in the file of 0x00456CE1.

## Landing

- Queue subject: land: 14 tree constructors of STLport maps get their names
- Body: @@NALL@@ rows. The functions that build an empty map (ListNode_Init_J, Alloc_24ByteStruct_7, TextureFormat_Handler_10 and others) are the instances of STLport's _Rb_tree and _Rb_tree_base constructors that the map constructors need. The rows include the files that already hold them. All 16 tests run the row's object now.
