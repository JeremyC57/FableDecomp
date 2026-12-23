# C_COMP_2: class tables of the engine components, second part, and the inline ~CIndexBuffer

Account C kit (builder CB2), from plan C5, group COMP: 11 rows, 1 name. Two small repairs with two rows each come with it: a reference type (0x00BBEAF0) and one unit for two functions (0x00AD92E0). The build compiles 18 rows. 12 of them have new text, and one of these, 0x00BBE090, only loses a comment line. The other 6 are in it because they include a changed file or header: 0x00B33B50, 0x00B38D10, 0x00BBDDC0, 0x00BBEA30, 0x00BBEA70, 0x00BBF180. Built with `respell_batch.py prep / build` (names in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at c19fe081ec. It builds on C_COMP_1, C_PMAN_1 and C_SETNONCACHED_1, which have all landed.

## 1. What changes, and why

**Problem and edit.** The same as in C_COMP_1. A row that builds or destroys an engine component emits the class's function table. Its classes had made-up or missing virtual functions, so the table pointed at the wrong functions. The classes get retail's virtual functions, in slot order and with the PDBs' signatures. No new class model is added.

**Result.** The tables in the objects of the 18 rows had 32 wrong slots before (`vtgate2.py` on the objects of c19fe081ec) and have 9 now. The 9 are in 0x00B33B50, the constructor of CEnginePrimitiveRenderer. This kit does not touch that row's text, and its object has the same 9 at HEAD: 2 in the table of CEnginePrimitiveOcclusionGroupManager 0x012A1308, 6 in 0x012A1348 of CEnginePrimitiveRenderer, 1 in 0x0129A054 of CPixelShader. They are open work of that row. In all other objects every table is right.

**Rows with an edit.**

| Row | Function | What changes |
|---|---|---|
| 0x00B2D1B0 | ~CEngineSurfaceCompositionManager | tables of the component, the shaders and the shader base |
| 0x00B2F5D0 | the class's deleting destructor, thunk for the component base | includes 0x00B2D1B0 now and has no code of its own |
| 0x00B52250 | CEngineWeatherRenderer constructor | component table; the vertex buffer comes from engine/CVertexBufferWin32.h |
| 0x00B564E0 | ~CIndexBuffer | body in the class (engine/CIndexBuffer.h), see below |
| 0x00B621A0 | ~CEngineSkyRenderer | tables of the component, shaders, index buffer and vertex buffers |
| 0x00B66E70 | CEngineSkyRenderer, scalar deleting destructor | includes 0x00B621A0 |
| 0x00B86C00 | CEngineScreenEffectDisplacementRenderer constructor | component table; ~CSurface as in 0x0041C9C0 and 0x009FBD00 |
| 0x00B8D780 | CEngineOcclusionManager constructor | component table; the vertex buffer comes from engine/CVertexBufferWin32.h |

0x00B56690, 0x00B89050 and 0x00B8F930 are deleting destructors that already include the constructor rows 0x00B52250, 0x00B86C00 and 0x00B8D780. Their text stays; their objects change with those rows.

**Names.**

| Row | Name now | Place | PDBs |
|---|---|---|---|
| 0x00B66E70 | CEngineSkyRenderer, scalar deleting destructor | slot 0 of 0x012A293C and nowhere else | the class: Ego_r, FableWin |

0x00B66E70 includes the row of the class's destructor and has no code of its own. The function in its object is byte-equal to retail and calls ~CEngineSkyRenderer 0x00B621A0.

**0x00B2F5D0 held a second text of 0x00B2D1B0.** Both files defined ~CEngineSurfaceCompositionManager as an ordinary function, so the two could not be linked together. The builder's own run of step 6b found it. The two objects were the same in all 32 functions, the thunk among them, so 0x00B2F5D0 only includes the other file now (`OPTION_S.tsv`).

**~CIndexBuffer (0x00B564E0) is an inline function.** Retail has its code expanded in 0x00B621A0. With a declaration only, 0x00B621A0 cannot be right. With the body in the class, its object holds a pick-any copy, and the row 0x00B564E0, which allowed no second copy, would stop the link. So the row uses the shared header with the body and turns pick-any (HOME_CHANGE.tsv; the address is on the list of `home_change.py`). The two tools say:

- `inline_places.py`: `00b564e0 at 00b621a0: FOUND: the place holds 00ac1ee0 0129b860 0129ef2c`
- `obj_homes.py`: `INLINE 00b564e0 FableWin: engine_landscape.obj ??1CIndexBuffer@@UAE@XZ place 00b621a0 in engine_sky_renderer.obj (FableWin)`

20 objects of landed rows outside the kit's own hold a copy of ~CIndexBuffer. Each was compared with the new home, and all are identical (`logs/OUTSIDE_COPIES_CMP.txt`). The object of 0x00BB6710 holds none at HEAD. A small function in an unnamed namespace makes the row's object emit the destructor; a comment says that it is not retail's.

**COMDAT selection.** 0x00B564E0 and 0x00B66E70 turn pick-any. The selection of the other rows is as before.

**A reference type (0x00BBEAF0, 0x00B33B50).** The constructor of CEnginePrimitiveManagerParticleSpriteTrailGroup takes its second parameter as a plain reference: Ego_r and FableWin have ??0CEnginePrimitiveManagerParticleSpriteTrailGroup@@QAE@AAV?$CArray@PAVCEngineScene@@@@AAV?$CCountedPointer@VCEnginePrimitiveManagerSpriteTrails@@@@@Z. Our row and engine/CEnginePrimitiveManagerParticleSpriteTrailGroup.h had `const` there. Row, header and the only caller, the constructor of CEnginePrimitiveRenderer 0x00B33B50, change together. The caller's text stays; it gets the declaration from the header. 0x00B38D10 is a thin row of the caller, so its object has the new called name as well; its text and its own function do not change. 0x00BBE090 includes the header too, and nothing changes in its object. It loses the comment line `// Flags: default`, which the build tool cannot compare with the catalog; the catalog has no flags for the row, and the next comment line says the same.

**One unit for two functions (0x00AD92E0, 0x00AD9F10).** CVertexGroupBlockOptimiser::AddBlocks (0x00AD9F10) calls InsertBlock (0x00AD92E0). Both PDBs have them in lib_vertex_group_block.obj. The row of AddBlocks held a second InsertBlock with other bytes (147 for 155). Both definitions are strong, so the two rows could not be linked together. InsertBlock is an ordinary function of the unit of AddBlocks now, and its row includes that unit.

- Why the bytes differed: a switch kept STLport's map find out of line in the whole unit. With STLport's plain inline find, VC7.1 calls it in AddBlocks and expands it in InsertBlock, as retail does in both.
- What goes from 0x00AD9F10: that noinline switch (FABLE_RETAIL_STLP_TREE_CONSTFIND_NOINLINE) and the pair of `#pragma auto_inline` around InsertBlock. The `space < 0` exit stays: without it the function has 870 bytes for 806.
- What goes from 0x00AD92E0: its own models of the class, the vector, the array and the map with its nodes.
- Three switches of the shared STLport header are new in the unit. They select STLport's own reserve, through _M_allocate_and_copy. The unit's copy of vector<CBlockInfo>::reserve (0x00ADB960) is retail's with them; it had 179 bytes for 209.
- Comments: the Grade line of 0x00AD9F10 says that InsertBlock is an ordinary function of the unit and gives the new number for the exit; the Shape lines describe find as above. The declaration's note on an old spelling of InsertBlock is gone.
- The unit is compiled with `/Gr`. The row 0x00AD92E0 had no flag and gets this one: a `// Flags: /Gr` line and a line in CATALOG_EDITS.tsv. For the build the catalog line was one local commit, which was dropped afterwards; pre-check and gate run on plain FullDecomp.
- Proof: both own functions are byte-equal and both tests pass. Every copy in the unit was compared with its landed row and with HEAD: reserve is right now, and nothing that was right changes. No landed row includes 0x00AD9F10; after the kit only 0x00AD92E0 does.

**One kept copy (PK_DEBT.tsv).** The object of 0x00AD92E0 gains a copy of `_Rb_tree::_M_find` for map<unsigned long, long>, because it is the same unit as 0x00AD9F10.

- It differs from retail's 0x005D83B3 (56 bytes for 54), because that one comes from an object that was built for size.
- Nothing in the object refers to it. It is pick-any and identical to the copy that 0x00AD9F10 emits at HEAD (`logs/COMDAT_CMP_00ad92e0_tree_find.txt`).
- The home links first: in rebuild/oracles/link_order.txt 0x005D83B3 is line 12036, 0x00AD92E0 line 39624 and 0x00AD9F10 line 39689.
- Gain and cost: one differing copy that the unit uses goes (reserve), and one that nothing uses comes. Six landed objects hold this copy of _M_find before the kit (0x008DDAD0, 0x00AD8C30, 0x00AD8CA0, 0x00AD9770, 0x00AD9980, 0x00AD9F10), seven with it.
- It could be cured: the switch FABLE_RETAIL_STLP_TREE_ULONG_LONG_SIZE_OWNER, which the unit already uses, would have to cover _M_find too. This kit does not do that, because stlport/fable_map.h has thousands of includers and 0x00A96DA0 and 0x00ADD020 use the switch as well. It is in LEFT.tsv.

## 2. Evidence

- Each row was compiled at HEAD and with the kit. The row's own function is byte-equal in all 18.
- Every table was compared slot by slot with Fable.exe (`vtgate2.py`); every object with a table passes, except that of 0x00B33B50 (above).
- Every new or changed copy of a function that has a landed row was compared with Fable.exe. None that the kit adds or changes differs, except the kept copy above.

**Copies that differ from retail and stay.** All of them are pick-any and the same at HEAD, byte for byte and in their references. This kit does not change them.

| Row | Function | Landed row | Bytes in the copy | Bytes in retail | Used by the row's function |
|---|---|---|---|---|---|
| 0x00AD9F10 | _Rb_tree::_M_find of map<unsigned long, long> | 0x005D83B3 | 56 | 54 | no |
| 0x00B2D1B0, 0x00B2F5D0 | CGraphicFrame::UnInitialise | 0x0041C150, 0x00A00B90 | 28 | 94 | no |
| 0x00B33B50 | _M_insert_overflow of vector<CCountedPointer<CEnginePrimitiveManager>> | 0x00B38BB0 | 254 | 218 | through another copy |
| 0x00B33B50 | ~CEnginePrimitiveRenderer | 0x00B33520 | 1381 | 1469 | no |
| 0x00B38D10 | the same _M_insert_overflow | 0x00B38BB0 | 254 | 218 | no |
| 0x00B38D10 | ~CEnginePrimitiveRenderer | 0x00B33520 | 1381 | 1469 | yes |
| 0x00BBEA70, 0x00BBF180 | copy constructor of _List_base<long> | 0x0042AB58 | 32 | 27 | no |

Two of these copies are used. `inretail.py` finds neither form in Fable.exe, so retail has no such second copy. They are open work, together with the 9 table slots of 0x00B33B50:

- ~CEnginePrimitiveRenderer in 0x00B38D10 (1381 bytes). 0x00B38D10 only includes 0x00B33B50, so 0x00B33B50 is the row that has to cure it: its class needs the destructor as in 0x00B33520.
- _M_insert_overflow in 0x00B33B50 (254 bytes). The row's constructor reaches it through AddPrimitiveManager and push_back. 0x00B33B50 has to cure it as well.

**Outside copies.** Landed rows outside the kit hold 22 copies of functions that this kit names: ~CIndexBuffer, the deleting destructor 0x00B66E70 and the thunk 0x00B2F5D0. All are IDENTICAL to the home (`comdat_cmp.py`).

## 3. Checks

- Build: 18 rows proven, 0 lines left. Behaviour tests: 18 PASS (`logs/kit_tests.log`). No test file changes.
- Pre-check with LAND_PRE=1 (`logs/precheck.log`): passed.
- Full gate: `logs/land_check.log`.

**Changed comments.** The `// Leaf:` lines of 0x00AD92E0 and 0x00BBEAF0 follow the new spelling, and 0x00B66E70 gets one. The `// Flags:` lines of 0x00AD92E0 (new, `/Gr`) and 0x00BBE090 (gone) are explained above.

## Landing

- Queue subject: land: class tables of eleven more engine component rows, ~CIndexBuffer as retail's inline function
- Body: 11 rows emitted class tables with made-up or missing functions; the classes now have the virtual functions of the PDBs in retail's order. ~CIndexBuffer moves into its class, as 0x00B621A0 shows, and its row turns pick-any. 0x00B66E70 gets its PDB name. The constructor 0x00BBEAF0 takes its second parameter as a plain reference, as in the PDBs. InsertBlock 0x00AD92E0 and its caller 0x00AD9F10 become one unit, so InsertBlock is defined once.
