# C_TABLES_A: class tables of the data streams, navigation nodes, memory allocator and shader lights

Account C kit (builder CB2), from plan C5, groups STREAM, VSCONST, NAV, POOL and SHADER: 42 rows, 7 shared headers and one new one, 18 names. It also closes entry 239 of plan C7 (operator delete of the memory allocators). Built with `respell_batch.py prep / build` (names in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at 3d70b657ed. It needs no other open kit.

## 1. What changes, and why

**Problem.** The rows' classes had one or a few made-up virtual functions, so the function tables that their constructors and destructors store were too short or named functions that do not exist. The functions that belong in these tables were landed under names of their own, some as free functions.

**Edit.** Every class has all its virtual functions, in the order of retail's table and with the signatures and access of both PDBs. The tables in the kit's objects had 64 wrong slots before and have none now.

**Names (18).** All stand in Ego_r and FableWin, with one note.

| Address | Name now | Name at HEAD |
|---|---|---|
| 0x00994470 | `?Close@CFileDataOutputStream@@UAEXXZ` | a free function |
| 0x00A64530 | `?GetNoFreeAreas@CMemoryAllocatorVariableSize@@UAEKXZ` | GetNoAreas, not virtual |
| 0x00A65690 | `??1CMemoryAllocatorVariableSize@@UAE@XZ` | not virtual |
| 0x00A65C60 | `??_GCMemoryAllocatorVariableSize@@UAEPAXI@Z` | ScalarDeletingDestructor |
| 0x00A65E70 | `?RemoveChunkFromList@CMemoryAllocatorFixedSize@@IAEXPAVCMemoryAreaChunk@1@@Z` | DeleteChunk of the same class |
| 0x00A65EC0 | `?InsertChunkAtListHead@CMemoryAllocatorFixedSize@@IAEXPAVCMemoryAreaChunk@1@@Z` | CGuiWindowManager::AddWindow |
| 0x00A65F00 | `?InsertChunkAtListTail@CMemoryAllocatorFixedSize@@IAEXPAVCMemoryAreaChunk@1@@Z` | CGuiWindowManager::AddWindowToFront |
| 0x00A66160 | `?DeleteChunk@CMemoryAllocatorFixedSize@@IAEXPAVCMemoryAreaChunk@1@@Z` | public, another chunk type |
| 0x00A661D0 | `?CreateChunk@CMemoryAllocatorFixedSize@@IAEPAVCMemoryAreaChunk@1@PAX@Z` | public, another chunk type |
| 0x00A662A0 | `?Deallocate@CMemoryAllocatorFixedSize@@UAEXPAX@Z` | on a class FixedSizeAllocator, not virtual |
| 0x00A663D0 | `?NewChunk@CMemoryAllocatorFixedSize@@IAEPAVCMemoryAreaChunk@1@XZ` | on a class CMemoryAllocatorFixedSizeChunks |
| 0x00A66450 | `?Allocate@CMemoryAllocatorFixedSize@@UAEPAXK@Z` | on a class FixedSizeAllocator, not virtual |
| 0x00A66750 | `??3CMemoryAllocatorBase@@SIXPAX@Z` | a free function operator_delete |
| 0x00A75BE0 | `?GetRegionID@CNavSwitchableLeafNode@@UBEJXZ` | on a class CNavSwitchableLeafNode_Methods |
| 0x00A76270 | `?GetLeafNodeAt@CNavBlockedQuadTreeNode@@MBEPBVCANavQuadTreeNode@@ABVC2DVector@@@Z` | a free function |
| 0x00A76530 | `?HasNeighbours@CNavSwitchableLeafNode@@UBE_NXZ` | a free function |
| 0x00A77B80 | `?MakeRegion@CNavSwitchableLeafNode@@MAE_N...V?$allocator@...` | `U?$allocator` (struct) |
| 0x00A84E40 | `?IsSwitchableOn@CNavSwitchableLeafNode@@UBE_N_K@Z` | not virtual, not const |

0x00A65C60 stands in Ego_r as `??_G`; FableWin has the alias `??_E`.

**These functions are methods of the shared classes now.** Of the names outside the group of CMemoryAllocatorFixedSize, seven had a class or a structure of their own, or none. They use engine/CFileDataOutputStream.h, engine/CNavBlockedQuadTreeNode.h, engine/CNavSwitchableLeafNode.h and engine/CMemoryAllocatorVariableSize.h. 0x00A64530 counts the free areas (NoFreeAreas, +4 of a chunk); at HEAD the name said "areas" and the comment "areas".

**Two rows only follow.** 0x0098D990 and 0x00A7D990 are thin rows on the units 0x0098D490 and 0x00A76900, which this kit edits, so they are compiled and checked again with it. Their own text does not change.

**Five units with thin rows.** The rows on the left have no code of their own.

| Rows | Unit | Why there |
|---|---|---|
| 0x00A84EE0, 0x00A84F00: deleting destructor and destructor of CNavSwitchableLeafNode | 0x00A79A30, its constructor from a file | both PDBs have the constructor in lib_nav_quad_tree.obj; the compiler makes the two functions there with the table |
| 0x00A65C60: deleting destructor of CMemoryAllocatorVariableSize | 0x00A65690, its destructor | the compiler makes it with the table |
| 0x00A66600: deleting destructor of CMemoryAllocatorFixedSize | 0x00A65FF0, its constructor | the compiler makes it with the table |
| 0x00A65E70, 0x00A65EC0, 0x00A65F00, 0x00A66160, 0x00A662A0, 0x00A663D0: the chunk functions and Deallocate of CMemoryAllocatorFixedSize | 0x00A66450, Allocate | the calls between them need all bodies in one file |
| 0x00B49320, 0x00B49950: constructors of CShaderPointLight and CShaderDirectionalLight | 0x00B492C0, constructor of CShaderLight | FableWin has the three in engine_lighting.obj |
| 0x00B49300, 0x00B499E0, 0x00B499C0: deleting destructors of the three lights | 0x00B492C0 | the compiler makes them with the tables; at HEAD each included the row of its own constructor |

- **CNavSwitchableLeafNode.** At HEAD 0x00A84EE0 and 0x00A84F00 each defined the constructor again with an empty body (20 bytes, retail 255), only to make the compiler write the table. So one symbol had three strong definitions. Now it has one, and its table 0x0129DE04 is right in all 23 slots. The destructor stays implicit: compgen=1 in Ego_r and FableWin; retail's body stores no table; the implicit form matches; its name is FableWin's, and only the deleting destructor in slot 0 of 0x0129DE04 calls it (0x00A84EE3). The class declares no destructor. The two thin rows take the unit's flags, `/O2 /Oy /W3 /Gr` (`CATALOG_EDITS.tsv`).
- **Why the unit of 0x00A79A30 and not of 0x00A79930.** The class has two constructors in this file, one from the generator (0x00A79930) and one from a file (0x00A79A30), and each object holds the table. The object of 0x00A79930 also holds a pick-any copy of the constructor of CANavQuadTreeNode, whose home 0x00A76370 is strong. A thin row on that unit would add two more such copies, and step 6b stops there: the linker would see the function twice. The object of 0x00A79A30 has no copy, because this constructor calls its base constructor 0x00A772D0. The copy in 0x00A79930 stays as at HEAD.
- **A used copy that differed is cured: ~CNavSwitchableLeafNode in 0x00A79A30.** At HEAD that object had its own copy of the destructor, different from 0x00A84F00 and called there by its own deleting destructor, which the class table names. The row sets the six switches of 0x00A79930's class text now, so its copy equals 0x00A84F00, its table is right in all 23 slots, and its own function is unchanged (245 bytes, equal to Fable.exe).
- **CShaderLight.** `??0CShaderLight@@QAE@XZ` stands in FableWin only, and nothing in Fable.exe calls 0x00B492C0. The address is known from its body: base constructor 0x0099A2F0, then a store of the table 0x012A2108, whose type record is CShaderLight. Both derived constructors expand it, without a flag or keyword. The PDBs mark this constructor as compiler-generated. It is written out here, as at HEAD, because the rule for implicit forms does not cover default constructors. The symbol stays strong; no object outside the unit holds a copy.

Each deleting destructor stands in its class's table and nowhere else in Fable.exe. The calls and table stores of every thin row were compared with Fable.exe.

**operator delete, 0x00A66750.** It had four names in five rows. Fable.exe calls it from three places: 0x009F2342 (~CMemoryAllocator, 0x009F2310), 0x00A65C71 and 0x00A66610. All three rows are in the kit. 0x009F2310 deletes the allocators with `delete` now: CMemoryAllocatorBase has no virtual destructor, so only the class's operator delete runs, as in retail.

**DeleteChunk, 0x00A65390.** Its two callers 0x00A65690 and 0x00A65A50 bound it by made-up names. 0x00A65A50 Deallocate uses the shared class now and also calls CMemoryAreaChunk::FreeArea (0x00A658E0) by its name.

**CMemoryAllocatorFixedSize, table 0x0129DB64.** Ten rows use the shared engine/CMemoryAllocatorFixedSize.h with switches that stand at HEAD; that header does not change.

- 0x00A66600, the deleting destructor. The destructor is a written one in both PDBs, and retail expands it here. The compiler writes the function with the class table in the file of the constructor 0x00A65FF0, so the row includes that file and has no code of its own. The helper function that made the table in this row at HEAD is gone.
- 0x00A65FF0, the constructor. It had two sets of local classes and a destructor that was only declared, so its copy of the deleting destructor differed from the home 0x00A66600. With the shared class and the destructor expanded as in retail, the copy is equal to the home. The constructor's own bytes do not change.
- 0x00A66450 Allocate and 0x00A662A0 Deallocate, slots 0 and 1, and the six chunk functions behind them. At HEAD two of these had names of CGuiWindowManager; `CATALOG_EDITS.tsv` corrects the module of the two (0x00A65EC0, 0x00A65F00).
- `auto_inline(off)` in the file of 0x00A66450 keeps the calls that retail has between them. In NewChunk and DeleteChunk retail has the list code expanded, so it is written out there.

All slots of the table name retail's functions now, in every object that stores it.

**Rows with their own classes.** 0x0098D490, 0x00994430, 0x00994780, 0x00A76900 and 0x012243D0 described the class themselves; the class is completed there. In 0x00994780 slot 6 has the name of both PDBs, `?ReadNullTerminatedString@CDataInputStream@@UAE...`, which reloc_bindings.tsv has for 0x00994C80 too; the landed row 0x00994C80 itself still calls its class CDataInputStreamReader. That is as at HEAD and waits for that row's own kit. 0x00A65930 and 0x00A65AD0 change to the shared class. No row gets a class model that it did not have.

**Shared headers.** All additions are off by default:

- engine/CANavQuadTreeNode.h, engine/CNavNavigableLeafNode.h, engine/CNavBlockedQuadTreeNode.h, engine/CNavSwitchableLeafNode.h, engine/CMemoryAllocatorVariableSize.h: FABLE_RETAIL_VT_..., the classes with all virtual functions.
- engine/CNavSwitchableLeafNode.h: FABLE_RETAIL_CNAVSWITCHABLELEAFNODE_TABLE, the five virtual functions that the older set lacks (for 0x00A79930 and 0x00A79A30).
- engine/CMemoryAllocatorBase.h: the constructor with CPerformanceStats, and operator delete. engine/CMemoryAllocatorVariableSize.h: DeleteChunk, FreeArea and NewChunkDemandPaged.
- engine/CShaderLight.h: the constructor's declaration.
- engine/CShaderPointLight.h is new (an `add` line in FILES.tsv): CShaderPointLight and CShaderLightAttenuation with the members, access and signatures of both PDBs, declarations only. At HEAD the row 0x00B49320 wrote both classes itself. Only the unit 0x00B492C0 includes it. The unit takes CShaderDirectionalLight and CRGBFloatColour from their landed shared headers, unchanged.

The text that the compiler sees was compared for the 181 rows that include one of the seven headers: no row outside the kit changes. Eight static asserts of the headers keep the line number they had (FABLE_STATIC_ASSERT_AT), because the number is part of a name in the objects.

**0x0122AAD0 and its witness line.** 0x0122AAD0, the exit destructor of the static object CNavQuadTree::BlockedNode, only includes the file of 0x012243D0, the object's initializer, which this kit edits. rebuild/oracles/datum_witnesses.tsv has a line that says: the compiled `_$E2` of this row refers to the object at 0x013D2D2C, `CNavQuadTree::BlockedNode`. With it the tracker knows which object the nameless function belongs to. The line carries one hash over both files, so an edit of 0x012243D0 opens it. `DATUM_WITNESSES.tsv` renews it. Nothing is only replaced: the hash was computed anew from the two files of this kit, and step 4w of the pre-check and the gate computes it again, reads the relocation of `_$E2` in the object that the kit compiles, and compares its target with Fable.exe. The row's code does not change; one comment names the class table that it stores.

**`_$E1` for 0x012243D0.** The row is the initializer of that object. The compiler gives such a function the name `_$E1`, one per file. The row had this name at HEAD, only without a line in self_symbols.tsv; the kit adds the line, so the name stands at one more address there. `SELF_MULTI_OK.tsv` says so, in the form of the landed kit C_ATEXIT_1.

**COMDAT selection.** Of the 42 own functions one changes its selection: 0x00A65C60 goes from strong (NODUPLICATES) to pick-any, because the compiler makes `??_G` itself now. The other 41 are as at HEAD, the thin rows among them.

**Changed comments.** `// Leaf:` follows the names of the kit in the 18 renamed rows. A new `// Flags:` line stands in 0x00A84EE0 and 0x00A84F00. The headers of the rewritten rows are shorter; what they said about the shape of the code is kept.

## 2. Evidence

- Each row was compiled at HEAD and with the kit. The row's own function is byte-equal in all 42.
- **Copies that differ from retail.** None in the kit's objects now (`pk_all.py`, all 42 objects). At HEAD there were six in five objects: 0x00A65FF0 held `??_GCMemoryAllocatorFixedSize` (home 0x00A66600), 0x00A79930 `??_GCANavQuadTreeNode` (home 0x00A19C00) and `??1CNavNavigableLeafNode` (home 0x00A76A80), 0x00A79A30 the second of these, and 0x00A84EE0 and 0x00A84F00 the constructor with the empty body (home 0x00A79930).
- **Copies of functions with a strong home, as at HEAD.** The linker would see these twice; the kit adds none and takes none away: ??0CShaderConstantRange (home 0x00987D50) in 0x0098D490 and 0x0098D990; ??1CDataStream (0x00993B10) in 0x00994430 and 0x00994780; ??0CANavQuadTreeNode (0x00A76370) in 0x00A76900, 0x00A79930, 0x00A7D990, 0x012243D0 and 0x0122AAD0; ??0CNavBlockedQuadTreeNode (0x00A768C0) in 0x012243D0 and 0x0122AAD0. Open work.
- **Used copies (`usedcopies.py`, NONAME lines).** One is real and stands at HEAD too: in 0x0098D490 the deleting destructor of CShaderConstantRange (home 0x0098C390) calls `??1CShaderConstantRange`, and Fable.exe calls 0x0099A2E0, ~CBaseClass, there, because the destructor is implicit in retail. No landed row defines that name. Open work. The other five lines (in 0x00A65690, 0x00A65930 and 0x00A65FF0) only show the old names of 0x00A65690 and 0x00A66750, which this kit replaces.
- **One reference by another spelling.** 0x00A79A30 calls the constructor 0x00A772D0 with the PDBs' `std::list<CNavRegion>` in the signature; the landed name of 0x00A772D0 has a stand-in struct CRegionList there. That row gets its name in C_R4NAMES_07. Step 4c counts it as a stand-in, not as wrong.
- **Outside copies.** Gate step 6b, run ahead: 1,105 objects outside the kit were read or compiled and compared with the 29 names that are new at their address; 3 define one. All three copies are identical to the home. No clash of strong definitions.
- **Class tables.** 22 of the 42 objects hold tables, and all 22 are right in every slot. At HEAD 21 objects held tables, with 64 wrong slots.
- Names against the PDBs' signatures (`pdb_sig_check.py`): 46 names checked. One has another signature in a PDB: 0x00A84E80, CVectorMap::LowerBound (its row is not in the kit; the kit only calls it). FableWin has the debug library's iterator classes in it, retail's STLport has plain pointers.

## 3. Checks

- Build: 42 rows proven, nothing left out. Behaviour tests: 42 of 42 pass (`logs/kit_tests.log`). No test file changes.
- Pre-check with LAND_PRE=1 (`logs/precheck.log`), call targets (133 references, none wrong) and row data against Fable.exe: passed. `logs/precheck.log` ends with CHAIN_STOP tracker, because the pre-check counts the names before step 4w: it sees 0x0122AAD0 with its old witness hash. With `DATUM_WITNESSES.tsv` applied, as the gate does in step 4w, the tracker shows the 22 moves that `EXPECTED_MOVES.tsv` lists and no other. Full gate: `logs/land_check.log`.
- Full gate: passed at 27056059e3 (`logs/land_check.log`), stage sha 3225b19a0d.

## Landing

- Queue subject: land: streams, navigation nodes, memory allocator and shader lights store retail's class tables
- Body: 42 rows. The classes declare every virtual function of the PDBs, so the tables in the objects name retail's functions. Eighteen functions get their PDB names, among them the memory allocators' operator delete, which had four names, and two functions that were called CGuiWindowManager's. The constructor of CNavSwitchableLeafNode had three strong definitions, two of them empty; now it has one, and the two destructors are rows on its file. Additions to seven shared headers are off by default.
