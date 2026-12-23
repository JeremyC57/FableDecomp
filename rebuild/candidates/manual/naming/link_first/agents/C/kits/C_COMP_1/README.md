# C_COMP_1: the class tables of the engine components name retail's own functions

Account C kit (builder CB2), from plan C5, group COMP: 39 rows, 12 shared headers, 11 names. Built with `respell_batch.py prep / build` (names in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at 71b8c7bcc6. It needs no other open kit.

Rows of group COMP that are not here: 0x00B2B820, 0x00B2D1B0, 0x00B2F5D0, 0x00B52250, 0x00B86C00 and 0x00B8D780 follow in C_COMP_2, which builds on this kit. 0x00B423F0 and 0x00B44440 are in C_SETNONCACHED_1. 0x00B28BC0, 0x00B8CEE0, 0x00B59B60, 0x00B4AC10, 0x00B28CF0 and 0x00B8CFD0 need work by hand.

Eight rows were planned here and are out; LEFT.tsv has the reason per row. In short: with the edit, their objects would hold a second copy of a function that another landed row defines as the only one, and the link would stop.

- 0x00B621A0 and 0x00B66E70 (~CIndexBuffer, home 0x00B564E0) follow in C_COMP_2.
- 0x00B8B630, 0x00B8C790, 0x00B8C7A0 and 0x00B8C7C0 (homes 0x00987E50 and 0x00B8B5E0) follow in C_BILLBOARD_1.
- 0x00B5A0D0 and 0x00B5BB00 go to account B, who corrects this class in one kit with its constructor 0x00B5A1D0.

## 1. What changes, and why

**Problem.** The rows that build or destroy an engine component store the address of its function table, and the compiler writes that table into the same object. The row's class had made-up or missing virtual functions, so the table pointed at functions that do not exist, or at the base class. In a link such a table is taken as readily as a right one, and every virtual call through it goes wrong.

**Edit.** The class gets its virtual functions in retail's slot order, with the signatures of the PDBs. Where a shared header exists the row uses it. Otherwise the class that the row already describes is completed in place; no new class model is added. In the shared headers the virtual functions stand behind a switch that is off by default (FABLE_RETAIL_VT_<class>), so no other row changes.

**Result.** The tables in the 39 rows had 59 wrong slots before (`vtgate2.py` on the objects of 71b8c7bcc6). One is left, in 0x00B3ECA0 (section 2).

**Names.** Each address stands in the class's table at the slot of that name.

| Row | Name now | PDBs |
|---|---|---|
| 0x00987CF0 | CShaderBase::GetDebugName | Ego_r, FableWin |
| 0x00B2AEE0 | CEngineSurfaceCompositionManager::LoadNewScene | Ego_r, FableWin |
| 0x00B2F7C0 | CEnginePrimitiveOcclusionManager::FrameStart | Ego_r, FableWin |
| 0x00B3EC90 | CEngineResourceManager::FrameEnd | Ego_r, FableWin |
| 0x00B662F0 | CEngineSkyRenderer::Render | Ego_r, FableWin |
| 0x00B80790 | CEngineSimulationManager::WorldFrameUpdate | Ego_r, FableWin |
| 0x00B819E0 | CEngineSimulationManager::FrameEnd | Ego_r, FableWin |
| 0x00B88BC0 | CEngineScreenEffectDisplacementRenderer::ShowDisplacementTexture (not virtual; called by Render) | Ego_r, FableWin |
| 0x00B88ED0 | CEngineScreenEffectDisplacementRenderer::Render | Ego_r, FableWin |
| 0x00B8DBE0 | CEngineOcclusionManager::FrameStart | Ego_r, FableWin |
| 0x00B83FA0 | CEngineSimulationManager, scalar deleting destructor | Ego_r |

Their callees are respelt with them: 0x009B8350, 0x00B3B870, 0x00B64550, 0x00B66190, 0x00B81CF0, 0x00B87870, 0x00B88BC0 and 0x00B8F780 are now called by the name of their landed row.

One helper in 0x00B819E0 has a name of its own: RemoveUnused, a function that is always expanded and has no address in retail. No PDB has it, so it is a descriptive name, and the row's text says so. The three lists that it is called for have their PDB names.

**Rows that only include another row.** Nine rows are functions that the compiler makes itself: deleting destructors and the thunks to them. Each now includes the row of the class's constructor or destructor (its unit) and has no code of its own.

| Row | Function | Place of the address | Unit | What the unit is in retail |
|---|---|---|---|---|
| 0x00B2FAF0 | CEnginePrimitiveOcclusionManager, scalar deleting destructor | slot 0 of 0x012A124C | 0x00B2F760 | the class's constructor |
| 0x00B3ADC0 | CEnginePrimitiveAttachmentManager, scalar deleting destructor | slot 0 of 0x012A1AB0, and the jump of 0x00B3AAD0 | 0x00B39F70 | the class's destructor |
| 0x00B3AAD0 | the same, thunk for the second base | slot 0 of 0x012A1A78 | 0x00B39F70 | the class's destructor |
| 0x00B5A090 | CEngineLocalDetailGenerator, scalar deleting destructor | slot 0 of 0x012A2588 | 0x00B59BE0 | the class's destructor |
| 0x00B5EB00 | CEngineScreenEffectRadialBlurRenderer, scalar deleting destructor | slot 0 of 0x012A2658 | 0x00B5C050 | the class's destructor |
| 0x00B61A20 | CEngineScreenEffectGlowRenderer, scalar deleting destructor | slot 0 of 0x012A27CC | 0x00B5F090 | the class's constructor |
| 0x00B83FA0 | CEngineSimulationManager, scalar deleting destructor | slot 0 of 0x012A3984, and the jump of 0x00B83D20 | 0x00B81CF0 | the class's destructor |
| 0x00B8FB60 | CEnginePrimitiveTypeInfo, scalar deleting destructor | slot 0 of 0x012A3D14, and the jump of 0x00B8FB50 | 0x00B8FAA0 | the class's constructor |
| 0x00B8FB50 | the same, thunk for the second base | slot 0 of 0x012A3D4C | 0x00B8FAA0 | the class's constructor |

For each of the nine, the function in the row's object is byte-equal to retail. The target of every call and every table store in the object was compared with Fable.exe as well (gate steps 4c and 4d, run ahead); none is wrong. 0x00B2FAF0 and 0x00B61A20 had this form before and change with their unit.

Before, the rows had to build the class's table themselves, and some defined a constructor a second time for that. 0x00B5A090 and 0x00B5EB00, for example, had a constructor with an empty body, although the constructors have rows of their own (0x00B59B60 and 0x00B5C460). These second definitions are gone.

**COMDAT selection.** 0x00B83FA0 turns pick-any, as every deleting destructor that the compiler makes itself. The selection of the other 38 rows is as before.

**One body with a forced inline.** 0x00B39F30, the constructor of CEnginePrimitiveAttachmentManager, needs the body of the class's destructor in the class (opt-in `FABLE_RETAIL_CENGINEPRIMITIVEATTACHMENTMANAGER_DTOR_INLINE`; no other row uses it). In both PDBs the destructor is not compiler-made (compgen=0). Plain C++ was tried first:

| Destructor body in the class | 0x00B39F30's own function | Deleting destructor in the same object |
|---|---|---|
| plain | byte-equal | 30 bytes, calls the destructor: not retail |
| `FABLE_FORCEINLINE` | byte-equal | 83 bytes, destructor expanded: identical to 0x00B3ADC0 |

## 2. Evidence

- Each row was compiled at HEAD and with the kit. The row's own function is byte-equal in all 39.
- Every table was compared slot by slot with Fable.exe (`vtgate2.py`). 28 of the 29 objects with a table pass. VT_ACCEPT.tsv records the other one: 0x00B3ECA0 holds a copy of CEngineComponent's deleting destructor that calls the destructor, where retail's 0x00B59780 has it expanded. The copy was there before and this kit does not change it.
- Every new or changed copy of a function that has a landed row was compared with Fable.exe. None that the kit adds or changes differs. The copy in 0x00B3ECA0 above is the only one in the 39 objects that differs from retail.

**Copies that change:**

| Row | Change |
|---|---|
| 0x00B39F30 | gains the deleting destructor of CEnginePrimitiveAttachmentManager and its thunk, equal to 0x00B3ADC0 and 0x00B3AAD0 |
| 0x00B81BC0 | gains the thunk of CEngineSimulationManager, equal to 0x00B83D20 |
| 0x00B8DA80 | ~CMovableResource is virtual now; gains its deleting destructor (0x00BDF720, 0x009D5110) |
| 0x00B5C460, 0x00B5F090, 0x00B61A20 | lose the destructor copies that have the rows 0x00B5C050 and 0x00B5EE80 |
| 0x00B5A090, 0x00B5EB00 | lose the made-up constructors, which differed from retail |

0x00B39F30 differs from the plan. The plan's text gave a deleting destructor of 30 bytes that calls the destructor, where retail's has 83 and expands it. The row now uses the shared header and an opt-in for the destructor body, and the copy equals retail's.

**Account A's texts for the same rows** (research RS2, texts for 8 of the rows here). They were compared and this kit keeps its own: A's leave the tables of CShaderBase, CVertexShader and CPixelShader with one slot, here they also have GetDebugName and CountReferences. A takes CEngineComponent from the shared header where some rows here complete their own class; the tables are the same.

## 3. Checks

- Build: 39 rows proven, 0 lines left. Behaviour tests: 39 PASS (`logs/kit_tests.log`). No test file changes: the tests of the renamed rows carry their own copy of the function and link by themselves, so none of them uses the old name of the row.
- Pre-check with LAND_PRE=1 (`logs/precheck.log`): passed. 18 predicted moves in the tracker, 18 found; no residual binder.
- Full gate: `logs/land_check.log`.

**Not checked, open.** Both PDBs call ~CShaderBase protected; its landed row 0x00987D10 is public, and this kit follows the landed row. Tables of the same classes in rows outside this kit are not touched.

**Changed `// Leaf:` comments.** They follow the names of the kit. A full name in place of a short or wrong one: 0x00B2AEE0, 0x00B39F30, 0x00B513B0, 0x00B5EE80, 0x00B662F0, 0x00B81BC0, 0x00B81CF0, 0x00B870A0, 0x00B88BC0, 0x00B88ED0 and 0x00B8DA80. A new line: 0x00987CF0, 0x00B2F7C0, 0x00B3EC90, 0x00B80790, 0x00B819E0, 0x00B83FA0 and 0x00B8DBE0. No `// Flags:` line changes.

## Landing

- Queue subject: land: class tables of 39 engine component rows name retail's functions
- Body: 39 rows build or destroy an engine component and emitted a class table with made-up or missing functions, 59 wrong slots. The classes now have the virtual functions of the PDBs in retail's order; 11 functions get their PDB names. The additions to 12 shared headers are off by default.
