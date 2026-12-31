# C_NCURE_14: @@NALL@@ rows on the shared classes and the shared STLport text (particles, engine scene, sound, cutscenes, state groups)

Account C link-first kit, @@NALL@@ rows, small switches in @NHDR@ shared headers. No function of these rows changes its bytes. The kit joins two orders: C_NCURE_14 (@N14@ rows) and C_NCURE_15 (@N15@ rows). They share no file.

**On top.**

- **@NHDR@ shared headers change,** only by switches that are off by default. No layout changes. The list is below.
- **@NUSED@ copies that the rows use still differ from their homes,** in @NUSEDR@ rows. Every one of them is at HEAD too. HEAD has @HUL@ such copies in @HUR@ rows. The list is below ("Copies that differ"). Open work.
- **@NUN@ copies in @NUNR@ rows differ and are not used.** They differ the same way at HEAD.
- **@NMD@ rows keep the test of HEAD,** which holds a copy or a model of the function and links without the object of the row. In these rows only copies of other functions changed or left the object; the function itself equals Fable.exe, as at HEAD. MODEL_TESTS.tsv lists them. Open work.
- **@NENUMR@ cutscene rows keep local types** (@NENUM@ lines in the table of local classes: enums, and the class `CIsVariableFalse`) that shared headers have. The shared ones give the same bytes (tried), but a changed source would need a test of the whole cutscene. Later work.
- **0x0121F86F keeps @NAI@ local classes:** state groups of which the row only needs `GetName` and `Alloc`. @NAIH@ of them have a shared header, but it lacks one of the two functions or does not compile in this file (each was tried). Later work.
- **Five rows get a helper that is not in Fable.exe,** marked "Fidelity: scaffolding, not retail". HEAD's rows do not have it. Nobody calls it. It makes the compiler write the form of a copy that Fable.exe has. Each was taken out once; the own function stays equal, the copy does not:
  - 0x00AF6550: names `~CComponentInstance` once. Without it the deleting destructor 0x00AF6B90 (a row of this kit) has 40 bytes instead of 81: it calls the destructor instead of expanding it.
  - 0x00BBDAD0: builds one `CEnginePrimitiveHandle`. Without it `Clear` 0x0041BE70 has 40 bytes instead of 57 and the deleting destructor 0x0041C500 has 51 instead of 114. The landed row 0x0041BE50 has a helper of the same kind.
  - 0x00C3D7B0 and 0x00C3F760: an array `new` of the class in a static function that leaves no function in the object. Without it slot 0 of the class table is the scalar deleting destructor (30 bytes) instead of the vector one of Fable.exe (0x00C3D9A0, 84 bytes; 0x00C3F6B0, 87 bytes). The landed row 0x00C3CE50 has a helper of the same kind.
  - 0x00F38990: names two destructors. Without the first the deleting destructor of `CRenderTarget` 0x009FBD00 has 30 bytes instead of 60, without the second the one of `CSurfaceCompositor` 0x00F39D10 has 48 instead of 30.
- **0x00B942A0 (`CEngineScene::RenderSceneAndCheckVisibility`) has a static helper `RenderCellAndCheck`.** HEAD had it as a member of `CEngineSceneGrid`; the class is in all three PDB files, a function of this name in none. FableWin.pdb has no function between the two either: 0x02E1E7E0 calls `RenderCellClippedAndCheckVisibility` itself. Written like that in the row (16 forms tried), 12 of 321 bytes differ at best (0x77 to 0x82, the order of one store and the pushes). So the helper stays, with a descriptive name.
- **Rows with text of their own that steers the compiler and that HEAD does not have.** Each piece was taken out once and the row compiled again. The own function stays equal unless a line says something else:
  - `noinline` on `IsValid` 0x00CD23B9, in size mode: 0x00EB3BA0 (without `noinline` the row has 175 bytes instead of 187; without the size mode the copy differs).
  - `auto_inline(off)` round `~CEntityScriptBase`: 0x00F35B40 (without it the deleting destructor 0x00CDEBF0 has 98 bytes instead of 30).
  - `inline_depth(0)` round one `resize` call: 0x00F3A890 (without it the copy of `TestRedundantBitStrip` differs).
  - Size mode at the end of the file, and one specialized constructor: 0x00D17A80, `CSpawnedFunc<CQ_BountyHuntScript>`, with the text of engine/CSpawnedFunc.h. Without the size mode the deleting destructor of `pair<long, CCharString>` 0x004DA68A has 33 bytes instead of 31. With it, but without the constructor, the deleting destructor of the class 0x00D13110 has 28 bytes instead of 30.
  - One specialized function in size mode: 0x00F2D6E0, `CPersistContext::TransferVector<long>`. The text stands in engine/CPersistContext.h behind a switch. Without it the copy of 0x005815D6 has 188 bytes instead of 135, as at HEAD; with the size mode at the end of the file more than thirty other copies are wrong.
  - Frame pointer left out again behind the row: 0x00CD34C5 (0x004292C0 and 0x004294E2).
  - Speed mode again at the end of the file: 0x0121A7CA and 0x01228ED8 (without it `vector destructor iterator` 0x00401400 has 42 bytes instead of 49).
- **Five rows declare a specialization without a body** (`template<> ...;`), so that the compiler calls the function and writes no copy of it. HEAD does not have these lines. Without the line a copy differs: 0x00E621F0 (0x008AD5F0, 284 bytes), 0x00E64210 (0x008AD5F0, 287 bytes, and 0x008ADF90), 0x00EE8870 (0x0042AAB3 and 0x008ADF10), 0x00F2D6E0 (0x0043336A, 104 bytes), 0x00F3A890 (0x0045BC09, 243 bytes).
- **Three rows get a compiler flag that HEAD does not have:** 0x00AFE9B0 /Gr (without it the copies of 0x00440F00, 0x00AFE6F0 and 0x00AFE7C0 differ; the last two are not rows of the kit), 0x00C3D7B0 /EHsc (0x00C3D9A0), 0x00C754A0 /EHsc (0x00C75410).
- **@NSWR@ rows set shared switches that steer the compiler or give a copy its bytes.** The table "Switches that steer" has every one with what happens without it.
- **One name is not in a PDB:** 0x00CDBDC0, `_M_insert_overflow` of the vector of `CDataMarkerOutput::CElement`. It is protected now, as in STLport; HEAD had it public. DESCRIPTIVE.tsv has the line. The names of the string arrays in 0x0121A7CA and 0x01228ED8 change with the unnamed namespace and are `const` now.
- **Two rows do not write a class table any more that HEAD's object has; neither uses it.** 0x00E6DA80: `CScriptGameResourceObjectBase`; 0x00D2ED20 writes it with the two slots of Fable.exe. 0x00C754A0: `CFloatAllpassSection`; 0x00C74F60 writes it (0x012BF074, one slot, 0x00C75470). VT_GONE.tsv has both.
- **0x00F2D6E0 (`CScriptDef::Transfer`, 23,755 bytes):** its test is HEAD's, which links the object. The controls took every 20th change.
- **Step 6b finds no clash.** An earlier state of the kit had 96: a row wrote a function that a landed file defines too. They are cured in the kit, not listed:
  - **Six rows are thin rows of the file that has their class now:** 0x00F28BA0 of 0x00F26F00, 0x00F34F80 of 0x00F25B00 and 0x00F35780 of 0x00F26DB0 (implicit copy constructors: Ego_r.pdb and FableWin.pdb mark them compiler-generated), 0x00E322F0 of 0x00E2AB60, 0x00BC9B80 of 0x00BCA510, 0x00BC9C30 of 0x00BCA6B0.
  - **Seven rows joined, so that both sides have one text:** 0x00E32310 (thin row of 0x00E2AB60), 0x00C739C0 (of 0x00C73790), 0x0122ADB0 (of 0x00BDF100), 0x00B93F40 (`CEngineScene::RenderScene`, on the shared map and the shared scene map now), 0x00F28BD0, 0x00F34FB0 and 0x00F357B0 (`_M_insert_overflow` of three vectors, on the shared vector text).
  - **Five rows left and keep the text of HEAD:** 0x00AFE6F0, 0x00AFE7C0, 0x00BA48F0, 0x00BA50A0, 0x00F3F960. Later work.
  - **@NCL@ pairs stand at HEAD already and stay.** The landed object of the row has the same function beside the same home, so the gate counts them as old debt. The table "Functions that a row and another file define" has each. In @NS2W@ of them the row has a plain definition.
- **Packing: ehconf.py ends in a traceback,** because it takes the functions 0x0121A7CA, 0x01228ED8 and 0x0122ADB0 for unwind rows. Its question was answered from the tables: the seven unwind rows have no new name, so none disagrees with its parent.
- **FABLE_RETAIL_STLP_OVERFLOW_ONE_EXPANDED in stlport/fable_containers.h is new:** `_M_insert_overflow` writes the one new element in place and not through a call of `_Construct`. Fable.exe does so at 0x00F28C57 to 0x00F28C87 in 0x00F28BD0. Without it the three rows have 308 bytes instead of 340.
- **0x00BC9C30: two deleting destructors in its object, 0x00B9C110 and 0x00BCA060, are not right, as at HEAD.** The object of its new file 0x00BCA6B0 calls a destructor by a name that has no home; Fable.exe calls 0x0099A300 there. The cure is one switch in 0x00BCA6B0, which is not a row of the kit: later work.
- **0x00C754A0 names `___CxxFrameHandler`** in its exception table, with the target 0x00BFEB34, as Fable.exe.
- **Three destructors stay calls, as at HEAD:** 0x00CACD60 in 0x00CAF230 and its three clean-up rows, 0x00B59730 in 0x00B3ECA0, 0x00C75400 in 0x00C754A0. Written out in these rows they would be second definitions beside the strong home. So the copies of 0x00CAF480 and 0x00B59780 still differ. The cure is a change of the three homes to shared copies: later work, listed in LATER_ROWS.tsv.
- **@NSAME@ rows keep the text of HEAD** and only get tables or a test: @SAME@. The three clean-up rows of 0x00CAF230 include its file.
- **Five rows of the orders are not in the kit:** 0x00BE3110 and 0x00F36A30 landed with C_ONEFILE_3. 0x00B48BE0, 0x00B48CB0 and 0x00B48D80 (`CDynamicObjectHeap`) belong to account A's kit A_HEAP_1.
- **Three deleting destructors were added.** 0x00AF6B90, the deleting destructor of `NParticleEngine::CComponentInstance`. It is a thin row of 0x00AF6550 now, so both have one class text and the ring in the link order is gone. The other two stand in slot 0 of a class table which a row of the kit writes; their landed rows had stand-in names, so the table named a function without a home. Each is a thin row of the constructor now, and Fable.exe holds its address nowhere but in that slot:
  - 0x00BB1760, `??_GCEngineSubPrimitive2DSprite`, of 0x00BACE50 (table 0x012A5438).
  - 0x00F388D0, `??_GCGPUScratchBufferTextureManager`, of 0x00F37520 (table 0x01301CE4).
  0x00F39D10, `??_GCSurfaceCompositor`, slot 0 of table 0x01301CF0 in 0x00F38990, keeps the text and the name of HEAD.
- **engine/CEngineSubPrimitive2DSprite.h does not declare the destructor any more when FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS is set,** as engine/CEngineSubPrimitiveSprite.h does already. The switch is old and off by default. In Fable.exe the deleting destructor 0x00BB1760 calls the destructor of the root base, 0x0099A300, so the class has none of its own; with the declaration it called a destructor that has no home.
- **Correction for account A's name table:** `~CDeferredCommand` belongs to 0x00CAF480, not to 0x01217210.

## What was wrong

The rows declared classes for themselves that a shared header has: @NLH@ classes, structures and enums in @NLHR@ rows, most of them a private copy of the STLport vector, list or tree. @NLOC@ in @NLOCR@ rows are left. @NNOH@ of these have no shared header at all; the others stand in the table of local classes. In @HGR@ rows copies of other functions that the row uses did not have the bytes of Fable.exe. These @HGO@ copies are right now, or they left the object because the row only calls them.

## What to read

- **`NParticleEngine::CComponentInstance` 0x00AF6550 and 0x00AF6B90:** one file, one class text from engine/CComponentInstance.h.
- **`CGPUScratchBufferTextureManager` 0x00F36F40, 0x00F37520, 0x00F386D0:** no local class is left. The two nested records `CResourcePage` and `CScratchPool`, the destructor and `FreeResourceEntry` stand in the shared header behind one switch.
- **`CScorpionHome::Main` 0x00D67270 and 0x00D643A0, `MakeNPCComment` 0x00DE3F90:** the script classes, `CScriptThing` and `CCountedPointer` come from the shared headers.
- **`CEngineScene` 0x00B94060, 0x00B942A0, 0x00B943F0:** scene, map, cells and render statistics come from the shared headers. `RenderPrimitiveList` and `RenderPrimitiveListToShadowBuffer` are private, as in the PDBs.
- **Particles:** 0x00AF90C0 and 0x00B00DB0 use engine/CParticleSystem.h, 0x00BBC130 the particle group headers, 0x00B21A50 engine/CPSCSplineBase.h.
- **0x00BBDAD0 `list<CEnginePrimitiveHandle>::_M_fill_insert`:** the list is the shared one now. The body stands in stlport/fable_containers.h behind a switch, and the row instantiates it.
- **0x00BC9B80 `CEngineTreeFilerBase::FindID`:** an inline member of engine/CEngineTreeFiler.h. The file of 0x00BCA510 calls it and holds the copy.
- **0x00C3D7B0 `~CCodaListener`:** the class table has one slot, as in Fable.exe.
- **0x00F28BA0 `CHeroSoulsWaveDef`:** `Transfer`, `Copy` and `GetSizeofClass` stand in the class table.

## Shared headers

@SWITCHES@

In engine/CEngineInternalPrimitiveBase.h the older switch FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_CLEARPRIMITIVELIST works now also when the class is declared through _CLASS (0x00B93660 needs that). The only other row that sets it, 0x00B4AAA0, does not use that branch.

## Tests

- @NOWN@ rows have a test of their own that links the object of the row and runs its function; without the object the test does not link. 0x00F2D6E0 keeps HEAD's test, which does the same. @NMD@ rows keep HEAD's test (named on top).
- **Control.** @T@ objects with one changed instruction each in the function of the row: the tests failed on @TF@ and passed on @TP@. Every row has changed objects that fail.
- The changed objects that pass are listed in controls.tsv. They are sorted by the kind of the instruction; they were not proven one by one.

## Proof

- **Bytes.** All @@NALL@@ rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** @@TABLES@@
- **Readers of the changed headers.** @READERS@
- **Against Fable.exe alone.** The object of every row was compared with Fable.exe itself, not with an older object of ours: @EXE@.
- **Copies that the rows use.** No used copy that was right at HEAD is wrong now, and no new one differs. @NUSED@ known ones are left (see below).
- **Copies outside the kit (step 6b).** @@STEP6B@@
- **Selection change (step 7d).** @@SELG@@
- **Step 7b (owner link).** @@STEP7B@@
- **Tests.** @@TESTS@@
- **Call targets (step 4c).** @@CALLT@@
- **Things (ROWDATA).** @@ROWD@@
- **Local models.** @@LOCALS@@

**Names closed.** @@MOVES@@

**NONAME lines** (calls to a name without a home, in the objects of the rows): @@NONAMEX@@

**LEFT.tsv.** @@LEFTX@@

**Not checked.** The game was not run.

## Functions that a row and another file define

Step 6b names @NCL@ pairs, all as at HEAD. "In the row" says how the object of the row has the function; the other file defines it plainly. Where the row has a pick-any copy, a build of all files keeps the plain definition.

| function | home | kit rows | in the row |
|---|---|---|---|
@CLASH@

The cure is one shared text (inline in the header) or a declaration in the row; not tried.

## Copies that differ

All of them differ at HEAD too.

Used by the row, or by a class table that the row writes (accepted as open work; none is new):

| home | bytes in our object | bytes in Fable.exe | rows |
|---|---|---|---|
@USED@

The copy of `~CDeferredCommand` is compared with 0x01217210, because a name table gives it that address. Its real home is 0x00CAF480 (named on top).

Not used by the row:

| home | bytes in our object | bytes in Fable.exe | rows |
|---|---|---|---|
@UNUSED@

## Local classes that a shared header has

@LOCAL@

Local classes without a shared header: @NOHL@.

## Switches that steer

What the text of each switch holds: I = `noinline` or `FABLE_FORCEINLINE`, M = an `optimize` pragma, S = a comment that calls the text scaffolding, B = none of these, but the switch shows or hides the body of a function. The last column says what the row is without the switch; "copies" names the homes of the copies that then differ from Fable.exe, with the length of the wrong copy where it was measured.

@STEER@

## Landing

- Queue subject: land: particles, engine scene, sound and cutscene rows use the shared classes and the shared STLport text
- Body: @@NALL@@ rows. The rows use the shared classes and the shared vector, list and tree instead of private copies. @NHDR@ shared headers get declarations and a few small bodies behind switches. @NOWN@ rows get a new test that runs the code of the row.
