# C_BILLBOARD_1: CEngineBillboardGenerator and CEngineClothRenderer, one unit each

Account C kit (builder CB2), from plan C5, group COMP: 6 rows, and 2 rows of the cloth renderer that hold copies of two of these functions. Together 8 rows, 1 shared header, 1 name. Built with `respell_batch.py prep / build` (names in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at BASEHASH. It builds on C_PMAN_1, which has landed and makes CPixelShader's assignment 0x00987E50 pick-any, and on C_BASEDTOR_2, which has landed and lets 0x00B8B600 call ~CBaseClassNonCopyable by name.

## 1. What changes, and why

**Problem.** The first six functions come from one object of the original (engine_billboard_generator.obj in both PDBs). Each row had its own local models of the same classes. Two of the rows defined the class's constructor a second time with an empty body, only to make the compiler write the class tables, and the two definitions differ from the real one. The tables also pointed at missing or made-up functions.

**Edit.** The row of the constructor, 0x00B8B630, is the unit. It takes all its classes from the shared headers, and its object emits all six functions. The other five rows include it and have no code of their own.

| Row | Function | Place in Fable.exe |
|---|---|---|
| 0x00B8B630 | CEngineBillboardGenerator constructor | the unit |
| 0x00B8B5E0 | CEnginePrimitiveRenderUtil constructor | nothing in Fable.exe calls it; expanded in the unit at 0x00B8B639 |
| 0x00B8B600 | CEnginePrimitiveRenderUtil, scalar deleting destructor | slot 0 of 0x012A3BD0 and nowhere else |
| 0x00B8C7A0 | CEngineBillboardGenerator, scalar deleting destructor | slot 0 of 0x012A3BF4 |
| 0x00B8C790 | the same, thunk for the component base | slot 0 of 0x012A3BFC |
| 0x00B8C7C0 | ~CEngineBillboardGenerator | called by 0x00B8C7A0 |
| 0x00BB5040 | CEngineClothRenderer constructor | the second unit |
| 0x00BB6730 | ~CEngineClothRenderer | called by the deleting destructor in slot 0 of 0x012A56EC |

**One rename: 0x00B8B600.** It was a method ScalarDeletingDestructor of a local class and is ??_GCEnginePrimitiveRenderUtil@@UAEPAXI@Z now (FableWin and Ego_d). It calls ~CBaseClassNonCopyable 0x0099A300 directly, because the class has no destructor of its own.

**~CEngineBillboardGenerator (0x00B8C7C0) is compiler-generated** (owner decision of 2026-12-19). The four conditions: (1) both PDBs flag it compgen=1; (2) in Fable.exe its body stores only the tables of its members CPixelShader and CVertexShader and of CShaderBase, none of its own class; (3) the class declares no destructor, and the compiler's own equals retail; (4) it has the PDB spelling, and slot 0 of the class's table (0x00B8C7A0) calls it.

**0x00B8B5E0 turns pick-any (`HOME_CHANGE.tsv`).** It is the constructor of CEnginePrimitiveRenderUtil. Both PDBs flag it compgen=1, and the shared header has it in the class. Nothing in Fable.exe calls it; two constructors have it expanded:

| Place | In Fable.exe | `inline_places.py` |
|---|---|---|
| 0x00B8B630, CEngineBillboardGenerator | 0x00B8B639 calls 0x0099A2F0, 0x00B8B643 stores the table 0x012A3BD0. A call follows before the own table is stored, so both stores stay | FOUND |
| 0x00BB5040, CEngineClothRenderer | 0x00BB504F calls 0x0099A2F0, 0x00BB5054 stores the own table 0x012A56EC | MISSING, lacks 012a3bd0 |

MISSING does not count against the second place: the own table's store follows at once and overwrites the same word, so the compiler leaves the base's store out. A constructor that only called 0x00B8B5E0 would have a call to it there. `obj_homes.py 00b8b5e0:00bb5040` says INLINE: the constructor is in engine_billboard_generator.obj, the place in engine_primitive_manager_cloth.obj, so two source files knew the body. The copies in the objects of 0x00B8B630 and 0x00BB5040 are identical to the home (`comdat_cmp.py`). An earlier state of this kit kept the home strong, because both tools had been asked for the place in the home's own object only.

**The cloth renderer: 0x00BB5040 (constructor) and 0x00BB6730 (~CEngineClothRenderer).** 0x00B8B600 turns pick-any too, and the object of 0x00BB5040 had a copy of it that called a destructor ~CEnginePrimitiveRenderUtil which retail does not have. The row leaves that destructor and its own class's destructor to the compiler now, as both PDBs have them (compgen=1), and the copy is identical to the home. The same object then holds ~CEngineClothRenderer with retail's 537 bytes. So 0x00BB6730 includes this row and has no code of its own any more. Before, its object had local models of ten classes and a stand-in of the constructor 0x00BB5040 with an empty body (169 bytes for 4824, a strong definition). The four conditions of 2026-12-19 for 0x00BB6730: (1) compgen=1 in both PDBs; (2) its body stores no table of its own class; (3) the class declares no destructor, and the compiler's own equals retail; (4) it has the PDB spelling and is called by slot 0 of the class's table. It was compiler-made before this kit as well. Its caller 0x00BB6710, the deleting destructor, stays as it is (`LEFT.tsv`).

**Shared header.** engine/CEngineClothRenderer.h: FABLE_RETAIL_CENGINECLOTHRENDERER_IMPLICIT_DTOR (new, off by default) leaves out the declared destructor. The other 11 rows that include the header read the same text as before.

**Classes of the rows that are gone.** CCharString, CVertexShader, CPixelShader, their data classes, CShaderBase, CShaderResource, CEngineResourceManager, CBaseClassNonCopyable, CEnginePrimitiveRenderUtil, CEngineComponent and CEngineBillboardGenerator, each in two to four of the rows. FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE leaves out the shaders' own GetDebugName, which exists in the debug builds only: slot 1 of the shader tables names CShaderBase's 0x00987CF0, as in retail.

**VT_ACCEPT.tsv (six lines, one reason).** `vtgate2.py` finds two addresses for the table of CEnginePrimitiveRenderUtil, 0x012A3BD0 and 0x00CC076C, and stops there. The second is no table: it lies in .text, behind the call instruction at 0x00CC0768, whose bytes E8 C1 35 01 read as the address of the class locator 0x0135C1E8. The table is 0x012A3BD0, stored by 0x00B8B5E0 and at 0x00B8B643. Its only slot is 0x00B8B600, which each of the six objects emits with retail's bytes. All other tables pass.

## 2. Evidence

- Each row was compiled at HEAD and with the kit. The row's own function is byte-equal in all 8.
- Every new or changed copy of a function that has a landed row was compared with Fable.exe. None differs.
- Tables: WRONGBEFORE

**Copies that differ from retail before and after.** HEADNEQ

**Outside copies.** OUTSIDE

**COMDAT selection.** 0x00B8B600 turns pick-any, as every compiler-made deleting destructor, and 0x00B8B5E0 by its `HOME_CHANGE.tsv` line. The other six rows are as before.

## 3. Checks

- Build: 8 rows proven, 0 lines left. Behaviour tests: 8 PASS (`logs/kit_tests.log`). No test file changes.
- Pre-check with LAND_PRE=1 (`logs/precheck.log`): passed.
- Full gate: `logs/land_check.log`.

**Changed `// Leaf:` comments.** They follow the names of the kit. A new line: 0x00B8B600. No `// Flags:` line changes.

## Landing

- Queue subject: land: CEngineBillboardGenerator and CEngineClothRenderer, one unit each
- Body: six functions of engine_billboard_generator.obj had local models of the same classes, and two rows defined the constructor a second time. The constructor's row is the unit now, with the shared headers' classes, and the other five include it. The cloth renderer's destructor 0x00BB6730 comes from the unit of its constructor 0x00BB5040, whose copy of 0x00B8B600 has retail's bytes now. 0x00B8B600 gets its PDB name; it and 0x00B8B5E0 are pick-any.
