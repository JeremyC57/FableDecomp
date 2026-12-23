# C_PMAN_1: the class tables of the engine's primitive managers name retail's own functions

Account C kit (builder CB2), from plan C5, group PMAN: 31 rows, 7 shared headers, 10 names. Eight more rows change only through a row that they include. Built with `respell_batch.py prep / build` (names in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at 3ababfc083. It builds on C_COMP_1 and C_IPRIM_1, which have landed.

The kit also helps to close 0x0099A300: 0x00BB18B0 called it `CEnginePrimitiveManagerSprites_dtor` and calls it `??1CBaseClassNonCopyable@@MAE@XZ` now.

## 1. What changes, and why

**Problem.** The rows that build or destroy a primitive manager emit the class's function table. The classes had made-up or missing virtual functions, so the table pointed at functions that do not exist, or at the base class. In a link such a table is taken as readily as a right one, and every virtual call through it goes wrong.

**Edit.** The classes get retail's virtual functions, in slot order and with the signatures of the PDBs. In the shared headers they stand behind switches that are off by default. Where a row describes a class itself, that class is completed in place; no new class model is added.

**Result.** The tables in these rows had 22 wrong slots before (`vtgate2.py` on the objects of 3ababfc083); none is wrong now, in all 24 objects that hold a table.

**Names.** Each address stands in the class's table at the slot of that name.

| Row | Name now | Place | PDBs |
|---|---|---|---|
| 0x00B4A4A0 | CEngineLightingManager, scalar deleting destructor | slot 0 of 0x012A2274 | Ego_r, FableWin |
| 0x00B4A480 | the same class, thunk for the component base | slot 0 of 0x012A223C | Ego_d only |
| 0x00BB18B0 | CEnginePrimitiveManagerSprites, scalar deleting destructor | slot 0 of 0x012A55B4 | FableWin only |
| 0x00BBF1A0 | CEnginePrimitiveManagerParticleSpriteTrailGroup, scalar deleting destructor | slot 0 of 0x012A5D94 | Ego_r, FableWin |
| 0x00BBF1C0 | ~CEnginePrimitiveManagerParticleSpriteTrailGroup | called by 0x00BBF1A0 only | Ego_r, FableWin |
| 0x00BC5400 | CEnginePrimitiveManagerParticleLineGroup, scalar deleting destructor | slot 0 of 0x012A6590 | Ego_r, FableWin |
| 0x00BEDA90 | CEnginePrimitiveManagerMeshBase, scalar deleting destructor | slot 0 of 0x012A815C | Ego_d, FableWin |
| 0x00BAA4D0 | CEnginePrimitiveManagerRepeatedZSprites::RenderSubPrimitive | table 0x012A5314 | Ego_r, FableWin |
| 0x00BBDDC0 | CEnginePrimitiveManagerParticleSpriteTrailGroup::RenderSubPrimitive | table 0x012A5D94 | Ego_r, FableWin |
| 0x00BC34D0 | CEnginePrimitiveManagerParticleMeshGroup constructor, parameter `CArray<CEngineScene*>&` | stores 0x012A63B8 | Ego_r, FableWin |

A name that stands in one PDB counts as proven; the table notes it. 0x00B4A480 was filed under a stand-in name without a class; MANIFEST_RELABEL.tsv, LABELS.tsv and CATALOG_EDITS.tsv move it to CEngineLightingManager. FINDINGS.tsv shows the tracker's state before these three files are applied (catalog_standin); with them the row counts as agree_pdb, as EXPECTED_MOVES.tsv says, and the pre-check confirms that. 0x00B47B50, 0x00BC5420 and 0x00BCE4B0 are now called by the names of their landed rows.

**The other edits in the shared headers.** All are off by default.

- Destructors that retail does not have. Three deleting destructors call the base's destructor directly, so their class has no destructor of its own in retail and the declared one goes. FABLE_RETAIL_CENGINEPRIMITIVEMANAGERMESHBASE_IMPLICIT_DTOR (new; 0x00BEBC30 and 0x00BC34D0): 0x00BEDA90 calls ~CEnginePrimitiveManagerOcclusionBase 0x00B38590, and so does ~CEnginePrimitiveManagerParticleMeshGroup 0x00BC3C20. engine/CEnginePrimitiveManagerSprites.h (0x00BACF70, 0x00BCE160): 0x00BB18B0 calls ~CBaseClassNonCopyable 0x0099A300, and ~CEnginePrimitiveManagerFlareSprites 0x00BCE160 ends in a jump to it. engine/CEnginePrimitiveManagerParticleSpriteTrailGroup.h: 0x00BBF1A0 calls the compiler's own destructor 0x00BBF1C0, which stores no table of the class and ends in 0x0099A300. The last two use the existing switch FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS together with the new one of the class.
- engine/CEnginePrimitiveManagerFlareSprites.h gets a second, complete form of the class (base, virtual functions, members) before the flat one, because the flat one has no base. FABLE_RETAIL_CENGINEPRIMITIVEMANAGERFLARESPRITES_TYPED_MEMBERS (new; 0x00BCE160) gives its map and its shader their PDB types, which the destructor destroys. The size check of the flat form is FABLE_STATIC_ASSERT_AT(20, ...) now: it keeps the line number that it had, so the text of the other rows does not change.
- engine/CEnginePrimitiveManagerRepeatedZSprites.h: the new switch turns ..._TYPED_PASS26 off with an #undef. That switch selects another form of the class in the same header, for the rows of its render function; the virtual functions belong to the form ..._CLASS.

**Classes of the rows that are gone.** The shared headers take their place:

| Row | Gone | Shared header |
|---|---|---|
| 0x00BCE160 | its whole model: base, shader classes, map and tree node; the `novtable` of the base goes with it | engine/CEnginePrimitiveManagerFlareSprites.h |
| 0x00BACF70 | CEnginePrimitiveManager, CEnginePrimitiveManagerSprites | engine/CEnginePrimitiveManagerSprites.h |
| 0x00BEBC30 | CEnginePrimitiveManagerOcclusionBase, CEnginePrimitiveManagerMeshBase | engine/CEnginePrimitiveManagerMeshBase.h |
| 0x00BBEAF0 | CEnginePrimitiveManager | engine/CEnginePrimitiveManager.h |
| 0x00BC34D0 | the base class CEnginePrimitiveGroupManager (made-up name) | engine/CEnginePrimitiveManagerMeshBase.h |
| 0x00987E50 | CPixelShader, CPixelShaderData | engine/CPixelShader.h |
| 0x00BB6E00, 0x00BC4D90 | CBaseClassNonCopyable, CVertexCompressionParams, CVertexBufferBase, CVertexBufferWin32 | engine/CVertexBufferWin32.h |

**FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE** is on in the rows with shader members (0x00BAD040, 0x00BABE60, 0x00BB6E00, 0x00BBEAF0, 0x00BCE160, 0x00BC4D90, 0x00BC34D0, 0x00BC6B50). These rows also emit the tables of CPixelShader (0x0129A054) and CVertexShader (0x0129B3D0). Retail has CShaderBase::GetDebugName (0x00987CF0) in slot 1 of both; the overrides that the header declares by default exist in the debug builds only. With the switch the header leaves them out, and slot 1 names retail's function. 0x00BABE60 describes the shader classes itself; they get the missing functions there.

**Rows that only include another row.** These rows are functions that the compiler makes itself. Each includes the row of the class's constructor or destructor (its unit) and has no code of its own.

| Row | Function | Unit |
|---|---|---|
| 0x00B4A4A0, 0x00B4A480 | CEngineLightingManager, deleting destructor and its thunk (`sub ecx,0Ch`, then a jump to 0x00B4A4A0) | 0x00B482A0 |
| 0x00BB18B0 | CEnginePrimitiveManagerSprites, deleting destructor | 0x00BACF70 |
| 0x00BBF1A0, 0x00BBF1C0 | CEnginePrimitiveManagerParticleSpriteTrailGroup, deleting destructor and destructor | 0x00BBEAF0 |
| 0x00BC3C00, 0x00BC3C20 | CEnginePrimitiveManagerParticleMeshGroup, deleting destructor and destructor | 0x00BC34D0 |
| 0x00BC5400 | CEnginePrimitiveManagerParticleLineGroup, deleting destructor | 0x00BC4D90 |
| 0x00BEDA90 | CEnginePrimitiveManagerMeshBase, deleting destructor | 0x00BEBC30 |

For each of them the function in the row's object is byte-equal to retail. The target of every call and every table store was compared with Fable.exe as well (gate steps 4c and 4d, run ahead); none is wrong.

0x00BBD660 (deleting destructor of CEnginePrimitiveManagerParticleGroup) includes 0x00BBBF40, as it did before.

Eight more rows include a row of this kit and change only through it: 0x00BA92B0, 0x00BACDE0, 0x00BB18E0, 0x00BB9980, 0x00BC7B00, 0x00BC7B20, 0x00BD8680 and 0x00BD86A0. Their text is the text at HEAD, so they are not in the kit's row list. They were compiled with the kit all the same: their functions are byte-equal, no copy differs from retail, their behaviour tests pass, and all their tables are right (each had wrong slots before).

**Compiler-generated destructor.** 0x00BBF1C0 lands in its implicit form under the rule of 2026-12-19. The four conditions: (1) Ego_r and FableWin both flag it as compiler-made (compgen=1). (2) The body stores only 0x0129B3D0, the table of the shader members, and ends in 0x0099A300; the class's own table 0x012A5D94 is stored at one place, 0x00BBEB08 in the constructor. (3) The class declares no destructor, and the compiler's own equals retail. (4) The spelling is the PDBs', and the deleting destructor 0x00BBF1A0 in slot 0 of 0x012A5D94 calls it.

**CPixelShader::operator= (0x00987E50) is an inline function.** Fable.exe has its code expanded at 0x00B8B630, in another object (engine_billboard_generator.obj) than the row's (engine_landscape.obj). Three rows here (0x00BBF1A0, 0x00BBF1C0, 0x00BC5400) hold a copy of it, and a home that allows no second copy would stop the link. So the row uses the shared engine/CPixelShader.h, where the body stands in the class, and turns pick-any (HOME_CHANGE.tsv; the address is on the list of `home_change.py`). A small function in an unnamed namespace makes the row's object emit the operator; a comment says that it is not retail's. Every other copy in the objects of the landed rows was compared: all 35 are identical (`logs/PIXELSHADER_COPIES.txt`).

**0x00BC34D0, 0x00BC3C00 and 0x00BC3C20.** The text comes from account B, with their agreement. Two things were added: the shader base's GetDebugName, so that the shader tables are right, and the compiler's own destructor in place of a declared one (compgen=1 in both PDBs), which the two thin rows need.

**COMDAT selection.** Pick-any now: the deleting destructors 0x00B4A4A0, 0x00BB18B0, 0x00BBF1A0, 0x00BC5400 and 0x00BEDA90, as the compiler emits every such function; the compiler-made destructor 0x00BBF1C0; and 0x00987E50. No other row's selection changes.

## 2. Evidence

- Each row was compiled at HEAD and with the kit. The row's own function is byte-equal in all 31.
- Every table was compared slot by slot with Fable.exe (`vtgate2.py`).
- Every new or changed copy of a function that has a landed row was compared with Fable.exe. None differs.
- Account A has texts for 0x00B482A0, 0x00B4A480, 0x00B4A4A0 and 0x00B47B50 (research RS2). For the first three they are the same as here. For 0x00B47B50 this kit keeps its own text: every table in its object passes.

**Copies that differ from retail before and after.** None among the copies of functions that have a landed row.

**Outside copies.** 43 copies of the functions with a new name, in the objects of landed rows outside the kit, were compared with their homes: all are identical (gate step 6b, `OUTSIDE_COPIES.txt` is empty). The 35 copies of 0x00987E50 are identical too (see above).

## 3. Checks

- Build: 31 rows proven, 0 lines left. Behaviour tests: 31 PASS (`logs/kit_tests.log`).
- Pre-check with LAND_PRE=1 (`logs/precheck.log`): passed.
- Full gate: `logs/land_check.log`.

**Not here, open.** 0x009E27E0, the constructor of CVertexBufferBase, was planned here and is out (LEFT.tsv): its copies in other rows have 55 bytes, retail has 61, and all of them have to change together. 0x00BC99E0 needs engine/CEnginePrimitiveManagerLines.h, which account B edits in kit K1_20; it follows after that.

**Changed `// Leaf:` comments.** They follow the names of the kit. Another spelling: 0x00B4A480, 0x00BBF1C0, 0x00BC34D0, 0x00BCE160. A new line: 0x00B4A4A0, 0x00BAA4D0, 0x00BB18B0, 0x00BBDDC0, 0x00BBF1A0, 0x00BC5400, 0x00BEDA90. No `// Flags:` line changes.

## Landing

- Queue subject: land: class tables of the engine's primitive managers name retail's functions
- Body: 31 rows build or destroy a primitive manager and emitted a class table with made-up or missing functions. The classes now have the virtual functions of the PDBs in retail's order, and ten functions get their PDB names. CPixelShader::operator= moves to the inline form of the shared header, as Fable.exe shows. The additions to the shared headers are off by default.
