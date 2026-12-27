# C_BILLBOARD_1: the constructor and destructors of CEngineBillboardGenerator are one unit

**DRAFT, not ready (pause of 2026-12-24).** This stage is an older build and is out of date; the kit is built again before its gate.

Account C kit (builder CB2), from plan C5, group COMP: 6 rows, 1 shared header, 1 name. Built with `respell_batch.py prep / build` (names in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at BASEHASH. It builds on C_PMAN_1, which has landed and makes CPixelShader's assignment 0x00987E50 pick-any.

## 1. What changes, and why

**Problem.** The six functions come from one object of the original (engine_billboard_generator.obj in both PDBs). Each row had its own local models of the same classes. Two of the rows defined the class's constructor a second time with an empty body, only to make the compiler write the class tables, and the two definitions differ from the real one. The tables also pointed at missing or made-up functions.

**Edit.** The row of the constructor, 0x00B8B630, is the unit. It takes all its classes from the shared headers, and its object emits all six functions. The other five rows include it and have no code of their own.

| Row | Function | Place in Fable.exe |
|---|---|---|
| 0x00B8B630 | CEngineBillboardGenerator constructor | the unit |
| 0x00B8B5E0 | CEnginePrimitiveRenderUtil constructor | called from other objects; expanded in the unit at 0x00B8B639 |
| 0x00B8B600 | CEnginePrimitiveRenderUtil, scalar deleting destructor | slot 0 of 0x012A3BD0 and nowhere else |
| 0x00B8C7A0 | CEngineBillboardGenerator, scalar deleting destructor | slot 0 of 0x012A3BF4 |
| 0x00B8C790 | the same, thunk for the component base | slot 0 of 0x012A3BFC |
| 0x00B8C7C0 | ~CEngineBillboardGenerator | called by 0x00B8C7A0 |

**The name.** 0x00B8B600 was a method ScalarDeletingDestructor of a local class and is ??_GCEnginePrimitiveRenderUtil@@UAEPAXI@Z now (FableWin and Ego_d). It calls ~CBaseClassNonCopyable 0x0099A300 directly, because the class has no destructor of its own.

**~CEngineBillboardGenerator (0x00B8C7C0) is compiler-generated** (owner decision of 2026-12-19). The four conditions: (1) both PDBs flag it compgen=1; (2) in Fable.exe its body stores only the tables of its members CPixelShader and CVertexShader and of CShaderBase, none of its own class; (3) the class declares no destructor, and the compiler's own equals retail; (4) it has the PDB spelling, and slot 0 of the class's table (0x00B8C7A0) calls it.

**0x00B8B5E0 stays an ordinary function.** Both PDBs flag this constructor as compiler-generated too. The shared header writes it out in the class, so the unit's object would hold a pick-any copy of it, and other objects call it. `obj_homes.py` says OWN OBJECT ONLY for this home. So the unit defines it outside the class. VC7.1 still expands it in 0x00B8B630, as retail does, and the row remains its only strong home.

**Shared header.** engine/CEnginePrimitiveRenderUtil.h: FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_CTOR_DECL (new, off by default) only declares the constructor. No other row sees a change.

**Classes of the rows that are gone.** CCharString, CVertexShader, CPixelShader, their data classes, CShaderBase, CShaderResource, CEngineResourceManager, CBaseClassNonCopyable, CEnginePrimitiveRenderUtil, CEngineComponent and CEngineBillboardGenerator, each in two to four of the rows. FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE leaves out the shaders' own GetDebugName, which exists in the debug builds only: slot 1 of the shader tables names CShaderBase's 0x00987CF0, as in retail.

**VT_ACCEPT.tsv (six lines, one reason).** `vtgate2.py` finds two addresses for the table of CEnginePrimitiveRenderUtil, 0x012A3BD0 and 0x00CC076C, and stops there. The second is no table: it lies in .text, behind the call instruction at 0x00CC0768, whose bytes E8 C1 35 01 read as the address of the class locator 0x0135C1E8. The table is 0x012A3BD0, stored by 0x00B8B5E0 and at 0x00B8B643. Its only slot is 0x00B8B600, which each of the six objects emits with retail's bytes. All other tables pass.

## 2. Evidence

- Each row was compiled at HEAD and with the kit. The row's own function is byte-equal in all 6.
- Every new or changed copy of a function that has a landed row was compared with Fable.exe. None differs.
- Tables: WRONGBEFORE

**Copies that differ from retail before and after.** HEADNEQ

**Outside copies.** OUTSIDE

**COMDAT selection.** 0x00B8B600 turns pick-any, as every compiler-made deleting destructor. The other five rows are as before.

## 3. Checks

- Build: 6 rows proven, 0 lines left. Behaviour tests: 6 PASS (`logs/kit_tests.log`). No test file changes.
- Pre-check with LAND_PRE=1 (`logs/precheck.log`): passed.
- Full gate: `logs/land_check.log`.

**Changed `// Leaf:` comments.** They follow the names of the kit. A new line: 0x00B8B600. No `// Flags:` line changes.

## Landing

- Queue subject: land: the constructor and destructors of CEngineBillboardGenerator are one unit
- Body: six functions of engine_billboard_generator.obj had local models of the same classes, and two rows defined the constructor a second time. The constructor's row is the unit now, with the shared headers' classes, and the other five include it. 0x00B8B600 gets its PDB name.
