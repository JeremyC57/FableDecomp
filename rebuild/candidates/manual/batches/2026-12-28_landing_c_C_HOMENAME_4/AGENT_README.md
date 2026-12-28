# C_HOMENAME_4: three STLport functions and CScriptedMapBrush::GetGameArea under their own names

Account C link-first kit, 5 rows, no shared header, no flag, no inline control. The draft is CB2's; built and gated by CB1 as the second kit of the combined order.

**On top.**

- **One unused copy that differs, as at HEAD:** `map<CCharString, long>::find` (const) in 0x004FE510, 21 bytes; its home 0x0042BEF2 differs from the first byte on. Nothing refers to it. Only a comment changes in this row.
- **Three descriptive names:** the template functions at 0x00819440, 0x00B95FA0 and 0x00B967C0 stand in no PDB name list. Each has the name under which its landed caller binds it (DESCRIPTIVE.tsv).
- No scaffolding helper, no local model of a class that has a shared header. Unwind rows of renamed parents: 0.

## What was wrong

The callers 0x0081D9F0, 0x00B97CB0 and 0x00B98170 use the shared STLport templates and call `std::__copy` and `std::__uninitialized_fill_n`. The rows at these addresses had made-up names and classes of their own, so the call had no home by name. 0x0082E280 was the function M of a made-up class.

## What to read

- **0x00819440**, `std::__copy` for `pair<unsigned long, CSkeletalMorphs::CEntry>`, called by the resize of that vector, 0x0081D9F0. The local struct of 12 bytes is gone; the row is one explicit instantiation of the shared template.
- **0x00B95FA0**, `std::__uninitialized_fill_n`, and **0x00B967C0**, `std::__copy`, both for `CCountedPointer<CEngineSceneGrid>`. The callers are `_M_insert_overflow` 0x00B97CB0 and resize 0x00B98170. The local counted pointer is gone; the shared one gives the same bytes.
- **0x0082E280, `CScriptedMapBrush::GetGameArea() const`**: Ego_r.pdb, FableWin.pdb and Ego_d.pdb, scripted_map_brush.cpp 65 to 71. It returns the box at +0x38. The callers 0x008203A0 and 0x00820B80 use the name already.
- **0x004FE510, `CWorldMap::ApplyScriptedMapBrush`**: the head comment gave 0x0042B467 as the find of the map. It is `_M_find` of the tree; find 0x0042BEF2 is expanded.

## Tests

- 0x00819440 0x0082E280 0x00B95FA0 0x00B967C0 get a new test that links the row's object. At HEAD the one of 0x0082E280 was empty (it printed one line) and the other three ran a model.
- Every range of a small array is copied to every place that `__copy` allows. The counted pointers are checked by their counts; an object that loses its last pointer is deleted once, together with its counter.
- **Control** (CB2, on the same texts): 16 objects with one error each in the function, the tests failed on all 16. 0x004FE510 keeps its test.

## Proof

- **Bytes.** All 5 rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** No object of the kit holds a class table.
- **Copies that the rows use.** usedcopies.py: 0 used copies differ from their home; one unused copy does, named on top.
- **Copies outside the kit (step 6b).** 0 clashes. 4 names are new in the kit; 8 objects of landed rows outside write copies of them, all identical, 0 listed as different.
- **Selection change (step 7d).** 3 homes, 0x00819440, 0x00B95FA0, 0x00B967C0, go from strong to pick-any. All three are instances of function templates, which the language makes pick-any. No other home changes.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 5 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Call targets (step 4c).** 3 references read, 0 to a wrong address or value.
- **Things (ROWDATA).** 5 rows read, 0 constants, strings and tables compared, 0 differ.
- **Local models.** local_models.py: 5 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv has 4 addresses that got a name: 3 end as agree_descriptive, 1 end as agree_pdb.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**LEFT.tsv.** No line: the build proved all 5 rows that have a HEAD object.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C 6790823ee3; stage sha 7fe31331944b6c810469727e39a04fd81322f1b8.

## Landing

- Queue subject: land: std::__copy and std::__uninitialized_fill_n for two element types stand on the shared templates, GetGameArea on its class
- Body: 5 rows. 0x00819440, 0x00B95FA0 and 0x00B967C0 are instances of the shared STLport templates now, under the names that their callers use. 0x0082E280 was the function M of a made-up class; it is CScriptedMapBrush::GetGameArea. In 0x004FE510 only a comment changes. Four rows get a new test that links the object of the row.
