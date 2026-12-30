# C_NR407_5: 39 rows under the names of their real types (inventory pages, tavern and food, spline and attractor, tree and pointer functions)

Account C link-first kit, 39 rows, two of them new, seven switches in four shared headers. No row gets a new pragma or inline control in its own text; header switches that hold one are new in rows of the kit (first point below). Drafts of the combined order; hand work and tests by CB1.

**On top.**

- **Header switches with a pragma or a forced inline control that are new in a row.** All of them stand in shared headers at HEAD and are used by landed rows; the kit writes none of its own.
  - `FABLE_RETAIL_TAVERN_TABLE_POINTER_OWNER_PASS33` and `FABLE_RETAIL_WELL_POINTER_CTOR_OWNER_PASS29` in 0x007B85F0 and 0x008D5480 (engine/CIntelligentPointer.h, `#pragma optimize("s",on)` round one function each; the second is marked "Fidelity: scaffolding, not retail"). They serve copies only: without them both rows keep their bytes, but the copy of the deleting destructor differs from 0x0065D7BA and the copy of the constructor from 0x0065E133.
  - `FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCREATUREDEF_SIZE_BODY`, `FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY` and `FABLE_RETAIL_CDEFPOINTER_CCREATUREDEF_SIZE_BODY` in 0x00602E30 and 0x0072DC70 (engine/CDefClassBase_GetSubDef.h and engine/CDefPointer.h, the same pragma, marked "Fidelity: scaffolding, not retail"). They serve copies only: without them both rows keep their bytes, but the copies differ from 0x00485815, from 0x00485033 and 0x0048550C, and from 0x00485015, 0x004854AF and 0x00485657. The size-optimised rows of the family (0x0057713F, 0x0059C8F2, 0x005C3057, 0x005CD33F, 0x005F4A86) do without all three; the last two had them at HEAD.
  - `FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE` (forced inline `Insert`) in 0x005F66D9 and 0x005F9EEA, `FABLE_RETAIL_CVECTORMAP_VALFIND` and `FABLE_RETAIL_CVECTORMAP_FORCEINLINE_FIND` in 0x005F66D9 (engine/CVectorMap.h). At HEAD 0x005F66D9 forced the same three functions in classes of its own; 0x005F9EEA had none.
  - `FABLE_RETAIL_CCOUNTEDPOINTER_EXPAND_ASSIGN_PASS33` in 0x00B22310 (engine/CCountedPointer.h, forced inline assignment, marked "Inline-budget"; at HEAD the row forced the release function `Clear` of a class of its own). `FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD` in the five size-optimised inventory rows and `FABLE_RETAIL_CTHING_GETTC_EXPANDED` in 0x005CD33F and 0x00923510 have forced inline bodies; `FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY` in the seven inventory rows has a noinline body.
  - The switches that only select a class of a shared header (CTHING, CARRAY, DEF_CLASS_BASE, CDATAINPUTSTREAM) also bring the inline controls that stand in these classes at HEAD.
- **Four shared headers get seven switches, all off by default, no layout change.** engine/CAIStateGroup_ServeFood.h: `WalkTo` and `MakeFood` (0x00923510) as declarations and the serving place, set and mode with their types (`C3DVector`, `CRightHandedSet`, `CTCTavernTable::ServingMode`) at the same offsets; names in Ego_r.pdb and FableWin.pdb. 0x00923510 loses its local class with it. engine/CTCTavernTable.h: declarations of `GetSeatState` (0x007B8570) and `SetFood` (0x007B85F0), names in Ego_r.pdb and FableWin.pdb; the first one also takes the place of the body in the class. engine/CEngineInternalPrimitiveBase.h: the inline function `SetOverrideFadeDistance` of FableWin.pdb (one PDB); 0x00B9D8E0 stands on the shared mesh classes with it. engine/CPSCSplineBase.h: the constructor of `CSplinePosParamData` as a declaration only; `Copy` of both nested classes and `InterpolateTo` of the random offsets; `ReadBinary` of `CSplinePosParamData`. All these names stand in Ego_r.pdb and FableWin.pdb. With them 0x00B22310, 0x00B22530 and 0x00B22B40 lose their local spline classes, and the constructor and `CSplinePosParamData::Copy` are written once. The reader comparison read 399 rows that include one of the four headers: none gets another text.
- **Fable.exe also has `CSplinePosParamData::Copy` out of line, at 0x00B217B0 (25 bytes), and no row has it yet (open work, not in this kit).** In the header it is inline; both rows expand it.
- **Two more rows join the kit, each as the unit of a small function that it expands:** 0x00B22670 (`CPSCSplineBase::DatabaseSerialise`) defines the constructor 0x00B21A00, and 0x007B8CC0 (`CTCTavernTable::GetServingPoint`) defines `GetSeatState` 0x007B8570. FableWin.pdb has each pair in one object file. 0x00B21A00 and 0x007B8570 are thin rows of these files, so both functions stay strong definitions, as at HEAD. Without 0x007B8CC0 in the kit, its copy of `GetSeatState` and the definition 0x007B8570 cannot be linked together (the strong-definition check of the pretrial said so).
- **0x00B22B40 (`CPSCSplineBase::ReadBinary`) is a thin row of 0x00B22670 as well.** It expands the constructor 0x00B21A00 too, and as a file of its own it carried a pick-any copy of it beside the strong definition, which the strong-definition check of the pretrial refuses. FableWin.pdb has the constructor among the ordinary functions of psc_spline_base.obj (number 15) and DatabaseSerialise and ReadBinary as numbers 44 and 45, so the file now holds the three in this order. ReadBinary drops the two data parts with `Reset(0)`, as DatabaseSerialise does, in place of `ReleaseData()`: with the release function of this file only that gives the order of Fable.exe (the count block is cleared first).
- **One unit inside the kit:** 0x00640E60 (`CTCLight::SetLightDef`) defines `SetOverridden` 0x00640DF0 as an ordinary member and expands it; 0x00640DF0 is a thin row of that file. FableWin.pdb has both in one object file. At HEAD both rows wrote the body.
- **9 rows of the order's list are not in the kit:** 0x00732780 0x00732C90 0x007C25A0 0x00A6A540 0x0121A360 0x0121F430 0x01228B70 0x01229E80 0x00BCD660. Other kits have done the work already: the prepared text is the text of HEAD.
- **Three model tests stay (open work):** 0x009236C0 0x00BAD670 0x00BC7F70. Only names change in the objects of these rows (0x009236C0 also has the serving mode of its own class as the type of the table now). Their tests hold a copy of the function and do not run the row (MODEL_TESTS.tsv).
- **Two new rows, both functions of Fable.exe: 0x0075F6A0 (copy constructor) and 0x00B15BB0 (`operator=`) of `CArray<C3DVector>`**, 19 bytes each, forwarding to `std::vector<C3DVector>` 0x006F0810 and 0x0075B8D0. Both names stand in FableWin.pdb and Ego_d.pdb. They are thin rows of 0x0075DDF0 and 0x00B149D0, whose objects write these copies from engine/CArray.h; they are members of a class template, so pick-any. 0x00B15BB0 sets the switch FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA before the include: without it the unused copy of `CCountedPointer<CCardinalSpline>::ReleaseData` in the object differs from its function 0x0075F060. The bytes in NEW_ROWS.tsv come from the compiled objects, which equal Fable.exe in all 19 bytes and in the function called (exe.py and retail.sh). Nothing in Fable.exe refers to either function.
- **Two wrong bindings leave.** reloc_bindings.tsv had the two names at 0x006F0810 and 0x0075B8D0, the addresses of the vector functions, because three rows wrote a `CArray` of their own: 0x00B21DD0, 0x00BD8B30 and 0x00B21630. All three use engine/CArray.h now and call the vector function, as Fable.exe does. 0x00BD8B30 and 0x00B21630 join the kit for this only. 0x00BD8B30 also stands on the shared tree of stlport/fable_map.h, because engine/CArray.h brings the shared vector and the made-up tree beside it does not compile with that; the name of its function is the same as at HEAD. The comments of two landed rows outside the kit, 0x00BCD660 and 0x00BCDEE0, still give the two old addresses as the home of these copies (open work, comment lines only).
- **Every copy of the two functions equals its home, bytes and target:** 16 in rows of the kit and 30 in 23 landed rows outside. No unused copy of the kit differs from its home.
- **Two descriptive names:** 0x00764E90 `std::__copy` and 0x00BCD8F0 `std::fill`, instances of STLport templates that are in no PDB name list (DESCRIPTIVE.tsv).
- **One name of one PDB:** 0x005F9EEA `CVectorMap<long, long>::Insert` (FableWin.pdb). It was called Add. Nothing in Fable.exe calls it or points to it. The bytes show two types of 4 bytes, not which ones.
- **One catalog name outside the kit:** 0x00641EB0 is listed as `CCountedPointer<CTCLight::CLightInfo>::Reset` now (ORACLE_EDITS.tsv), the name that its own symbol has at HEAD; it was `CCountedPointer_006409a0::Reset`.
- **One flag is new:** 0x00BCD8F0 is compiled with /Gr. Fable.exe passes its first two arguments in ecx and edx.
- **Classes that a row writes itself although a shared header has them:** 20 in 5 rows, all listed below. All of them stand in the same row at HEAD.

## Switches that steer the compiler

Each was taken out once and the row compiled again (SWITCHES.tsv: every new switch of a row whose name points to a body, a declaration, a mode or an inline control). The rows' own texts lose a pragma or an inline control in 12 rows and gain none.

| switch (FABLE_RETAIL_...) | rows | without it |
|---|---|---|
| CCHARSTRING_GETCRC_INLINE | 0x00B18110 | 596 bytes, game 640 |
| CCOUNTEDPOINTER_EXPAND_ASSIGN_PASS33 | 0x00B22310 | 452 bytes, game 539 |
| CCOUNTEDPOINTER_RESET_DECL_ONLY | 0x00640E60 0x00B22310 0x00B22530 | the rows stay equal and carry copies of Reset; no copy differs that does not differ with it |
| CDEFCLASSBASE_GETSUBDEF_BODY | 0x0057713F 0x0059C8F2 0x005C3057 0x005CD33F 0x005F4A86 0x00602E30 0x0072DC70 | 11, 11, 12, 11, 12, 18 and 18 bytes too long |
| CDEFCLASSBASE_GETSUBDEF_CCREATUREDEF_SIZE_BODY | 0x00602E30 0x0072DC70 | rows equal, the copy of 0x00485815 differs |
| CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY | 0x00602E30 0x0072DC70 | rows equal, the copies of 0x00485033 and 0x0048550C differ |
| CDEFPOINTER_CCREATUREDEF_SIZE_BODY | 0x00602E30 0x0072DC70 | rows equal, the copies of 0x00485015, 0x004854AF and 0x00485657 differ |
| CDEFPOINTER_SETDYNAMICCAST_REREAD | 0x0057713F 0x0059C8F2 0x005C3057 0x005CD33F 0x005F4A86 | rows equal, the copy of 0x00485657 differs |
| CPERSISTCONTEXT_GETDEFAULTVAL_BODY | 0x00B18110 | 608 bytes, game 640 |
| CPSCSPLINEBASE_POSPARAM_CTOR_DECL | 0x00B22310 0x00B22530 0x00B22670 | the first two stay equal, the copies of resize 0x00464931 and erase 0x0046496F differ; 0x00B22670 does not compile |
| CTHING_COMPONENT_QUERY_PASS27 | 0x005CD33F | the row stays equal, the copy of HasTC 0x004118C0 differs |
| CTHING_GETTC_EXPANDED | 0x005CD33F 0x00923510 | 0x005CD33F: 216 bytes, game 244; 0x00923510 does not compile |
| CVECTORMAP_FORCEINLINE_FIND | 0x005F66D9 | 157 bytes, game 186 |
| CVECTORMAP_INSERT_KEYVALUE | 0x005F66D9 0x005F9EEA | do not compile |
| CVECTORMAP_INSERT_VALUE_TYPE | 0x005F66D9 0x005F9EEA | the rows stay equal and carry a copy of make_pair |
| CVECTORMAP_SORT_OUTOFLINE | 0x005F66D9 | does not compile |
| CVECTORMAP_VALFIND | 0x005F66D9 | does not compile |
| STLP_VECTOR_ASSIGN | 0x00764E90 0x00B21DD0 0x00BCD8F0 | 74 bytes, game 66; 196, game 181; 49, game 37 |
| STLP_VECTOR_ERASE_OUTOFLINE | 0x005F66D9 | the row stays equal and carries a copy of erase |
| STLP_VECTOR_ERASE_RANGE_OUTOFLINE | 0x00BCBC00 | differs at 0x104; the copy of erase 0x00BCBF20 differs |
| STLP_VECTOR_N_OUTOFLINE | 0x00B22670 | the row stays equal; `ReadBinary` 0x00B22B40 in the same file has 640 bytes, game 594 |
| STLP_VECTOR_PUSHBACK_OUTOFLINE | 0x005F66D9 0x005F9EEA | the copies of push_back 0x005947B6 and _M_insert_overflow 0x0059400C differ |
| STLP_VECTOR_RESIZE_ONE_DECL | 0x00BCBC00 | the row stays equal and carries a copy of resize |
| STLP_VECTOR_RESIZE_VALUE_DECL_ONLY | 0x00B18110 0x00B18390 0x00B21DD0 | copies differ: 0x0066E370 and 0x0075BB00 |
| STLP_TREE_MCOPY_BODY | 0x00BD8B30 | does not compile |
| TAVERN_TABLE_POINTER_OWNER_PASS33 | 0x007B85F0 0x008D5480 | rows equal, the copy of 0x0065D7BA differs |
| WELL_POINTER_CTOR_OWNER_PASS29 | 0x007B85F0 0x008D5480 | rows equal, the copy of 0x0065E133 differs |

## Tests

- 34 rows and the two new ones have a test that links the object of the row; the other three are named on top. All 39 tests pass.
- **Control.** 1663 objects with one changed instruction in the function of the row (34 rows and the two new ones): the tests failed on 1592. The 71 that pass are listed in controls.tsv in 17 groups with one reason for each group (read in the code, not proven one by one): values that the compiler writes again before they are read, unset points, the upper half of a stream position that is always 0, constants that show only with 2 GB of points. No group is left where the test does not look. 19 tests got better input for this.

## Proof

- **Bytes.** All 39 rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** 7 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py). Each table that leaves a row has its line in VT_GONE.tsv.
- **Copies that the rows use.** usedcopies.py: 0 copies differ from their home, used or not.
- **Tables that leave.** 0x007B85F0 and 0x008D5480 wrote the table 0x0125A858 under the made-up name `CIntelligentPointer`; it is `CIntelligentPointer<CThingObject>` now, as in the type information of Fable.exe.
- **Copies outside the kit (step 6b).** 39 objects, 0 clashes; 2 lines that stand at HEAD too: the copy of `CDefClassBase::GetSubDef<CCarryableDef>` 0x005CC10E in 0x009236C0, and `CTCCameraPointScriptedSpline::InitialiseSpline` 0x0075D050 in 0x0075F6A0 (its parent file 0x0075DDF0 carries it). 15 names are new in the kit. 45 landed objects define one of them: all 45 identical.
- **Selection change (step 7d).** 37 rows measured, 34 unchanged, 3 strong to pick-any: 0x005F9EEA, 0x00764E90 and 0x00BCD8F0, all three members or instances of a template. The two new rows have no HEAD object to compare with.
- **Step 7b (owner link).** 34 new objects read, 0 double definitions gained.
- **Tests.** 39 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Call targets (step 4c).** 415 references read, 0 to a wrong address or value.
- **Things (ROWDATA).** 39 rows read, 38 constants, strings and tables compared, 0 differ.
- **Local models.** local_models.py: 39 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv has 25 addresses that change their state: 17 end as agree_pdb, 5 end as agree_std, 2 end as agree_descriptive, 1 end as split_fixable. 0x006F0810 loses the wrong name `CArray<C3DVector>` and stays open (split_fixable), because the landed row 0x00953BC0 binds the old spelling `CRetailVector<C3DVector>` to it.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**LEFT.tsv.** No line: the build proved all 37 rows that have a HEAD object.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C c7db4e2842; stage sha 905ebfd3cd2e740d6c5fa20be4443318301f3c3a.

## Landing

- Queue subject: land: inventory pages, tavern seats and food, spline and attractor functions on the shared types
- Body: 39 rows. The rows use the shared classes and templates under the names of the PDBs. 0x00B22670, 0x007B8CC0 and 0x00640E60 define the small functions 0x00B21A00, 0x007B8570 and 0x00640DF0, which they expand; 0x00B22670 also holds 0x00B22B40. Two new rows: the copy constructor and operator= of CArray<C3DVector>, 0x0075F6A0 and 0x00B15BB0. All but three rows have a test that runs the code of the row.

## Local classes that stay

Each class was tried with the shared header. The rest is in this table.

| row | class | why it stays |
|---|---|---|
| 0x0057713F | CTCInventoryExperience | the switch with the typed value tables does not declare ResetStatIndicatorValues; the two switches that do declare the virtual functions a second time (C2535) |
| 0x0057713F | ExperienceSpendEvent | stands in the same header as CTCInventoryExperience, tried together |
| 0x0057713F | ExperienceSpendInfo | stands in the same header as CTCInventoryExperience, tried together |
| 0x009236C0 | CAIBrain | with the shared state group and things the row has 747 bytes, game 756 |
| 0x009236C0 | CAIStateGroupBase | with the shared state group and things the row has 747 bytes, game 756 |
| 0x009236C0 | CAIStateGroup_ServeFood | with the shared state group, things and MakeFood and WalkTo declared the row has 747 bytes, game 756 |
| 0x009236C0 | CThing | with the shared state group and things the row has 747 bytes, game 756 |
| 0x009236C0 | CThingCreatureBase | with the shared state group and things the row has 747 bytes, game 756 |
| 0x009236C0 | CThingObject | with the shared state group and things the row has 747 bytes, game 756 |
| 0x00B21630 | CCardinalSpline | tried together with CPSCSplineBase |
| 0x00B21630 | CDataOutputStream | tried together with CPSCSplineBase |
| 0x00B21630 | CPSCBase | tried together with CPSCSplineBase |
| 0x00B21630 | CPSCSplineBase | the row equals with the shared headers once CPSCSplineBase.h declares WriteBinary of the two parts; that changes the names of the homes 0x00B20630 and 0x00B20B10 (parts nested in the class), which are not in this kit; for the kit that has the row next (C_NMIX_23) |
| 0x00B21630 | CSplinePosParamData | tried together with CPSCSplineBase |
| 0x00B21630 | CSplineRandomOffsetData | tried together with CPSCSplineBase |
| 0x00B21DD0 | CCardinalSpline | the header has the generated copy constructor; with it the row has 171 bytes, game 181 |
| 0x00B21DD0 | CPSCSplineBase | tried together with CCardinalSpline |
| 0x00B21DD0 | CSplineRandomOffsetData | stands in the same header as CPSCSplineBase, tried together |
| 0x00BCBC00 | CEngineInternalPrimitiveSpriteTrail | the trail entry of the header has no constructor from the entry of the description; with the header the row has 516 bytes, game 578 |
| 0x00BCBC00 | CSpriteTrailEntry | stands in the same header as CEngineInternalPrimitiveSpriteTrail, tried together |
