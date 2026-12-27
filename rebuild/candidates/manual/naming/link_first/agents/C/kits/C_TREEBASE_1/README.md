# C_TREEBASE_1: the constructors of empty STLport maps get their names

Account C link-first kit, 16 rows, no header, 16 names.

## What was wrong

Fourteen small functions of Fable.exe build the empty tree of a map. They stood under names like `ListNode_Init_J`, `Alloc_24ByteStruct_7`, `TextureFormat_Handler_10` and `HashBucket_Init`, each with node and owner structs of its own. Their callers, the map constructors, have the right names already and called them under other spellings.

## What to read

- **0x0059B32A** has a source of its own: one explicit instantiation of the map constructor.
- **The other 15 rows are thin rows.** Each includes the landed file whose object holds the function: the file of the map constructor, or, for 0x00451135, 0x00451957 and 0x00456CFF, that of 0x00456CE1. The map constructor 0x00453447 is a thin row of 0x00456CE1 itself, so the three name one file and make one unit in the link.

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

- **Bytes.** All 16 rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** 3 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py).
- **Copies that the rows use.** usedcopies.py: 0 used copies and 0 unused copies differ from their home.
- **Copies outside the kit (step 6b).** 243 objects read, 24 define one of the 16 names: 20 copies are identical to the home, 4 differ and are as at HEAD (0x00679560 and 0x0067C570, each with copies of 0x00451135 and 0x00451957). Nothing uses the four; see "Open work" and DIFFCOPY_OK.txt.
- **Selection change (step 7d).** 16 homes, 0x00451135, 0x00451182, 0x00451957, 0x00451998, 0x00456CFF, 0x004DBA62, 0x004DBBBA, 0x004DD383, 0x004DD4B1, 0x00593351, 0x00593B3F, 0x0059AF5F, 0x0059B06E, 0x0059B32A, 0x005BAC2E, 0x005BB066, go from strong to pick-any. 1 of them is a deleting destructor (0x00456CFF), which VC7.1 always makes pick-any. 15 are members of class templates (0x00451135 0x00451182 0x00451957 0x00451998 0x004DBA62 0x004DBBBA 0x004DD383 0x004DD4B1 0x00593351 0x00593B3F 0x0059AF5F 0x0059B06E 0x0059B32A 0x005BAC2E 0x005BB066): the language rule makes them pick-any. No other home changes.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 16 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Rows that include the headers (--headers).** none, the kit changes no header.
- **Call targets (step 4c).** 18 references to landed or bound functions, 0 to a wrong address or value, 0 to a home with another name. The copies of `clear` for EOpinionDeedType call 0x00450828, whose row has a wrong name (see "Open work"); the bytes are equal.
- **Things (ROWDATA).** 16 rows read, 0 rows differ, 0 not read.
- **Local models.** local_models.py: 16 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv has 16 addresses that got a name: 14 end as agree_descriptive, 2 end as agree_pdb.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): no name with another signature.

**LEFT.tsv.** No line: the build proved all 16 rows that have a HEAD object.

**Not checked.** The game was not run.

## Open work

- **0x00450828** is `_Rb_tree<EOpinionDeedType>::_M_erase` by its bytes and by its call from `clear` in the objects of 0x00451182 and 0x00451998. The row still has the name `CTree::BuildTreeArray`. It is not in the kit.
- 0x004301C9, 0x0043006F and 0x0043024E are the same three functions of one more map. 0x0043024E has no caller in Fable.exe, so the type of the map is not known.
- **0x00679560 and 0x0067C570,** two rows outside the kit, hold copies of 0x00451135 (27 bytes, the home 22) and of 0x00451957 (56 bytes, the home 42), as at HEAD. No relocation in the two objects refers to them. The constructor 0x00679560 is compiled for speed and has its eight trees expanded, so VC7.1 writes the unused copies for speed too. DIFFCOPY_OK.txt has the proof lines (emu_valid.py: same behaviour, 90 runs each).
- Cures tried for 0x00679560 0x00451135 and 0x00451957: `#pragma optimize("s", on)` at the end of the file makes these copies equal, but seven other copies that are equal now differ then; explicit instances of the seven for speed before that pragma change nothing; `extern template` of the trees does not keep the copies out, because they are expanded in the row.
- **0x00456CE1,** outside the kit, writes out the constructor of COpinionReactionMaskDef on a class of its own, though engine/COpinionReactionMaskDef.h exists. Ego_r.pdb and FableWin.pdb mark the constructor as the compiler's own, and the line table of FableWin.pdb has no line for it. So it should be an implicit member of the shared class and pick-any; that needs a MAY line and its own kit.

**Gate.** The full gate passed on FullDecomp-C 5eb9a6a18c; stage sha cd96281cab6033c6f72841797bf9881c3549a643.

## Landing

- Queue subject: land: 14 tree constructors of STLport maps get their names
- Body: 16 rows. The functions that build an empty map (ListNode_Init_J, Alloc_24ByteStruct_7, TextureFormat_Handler_10 and others) are the instances of STLport's _Rb_tree and _Rb_tree_base constructors that the map constructors need. The rows include the files that already hold them. All 16 tests run the row's object now.
