# C_CAMPOINT_1: the camera point's Construct on the shared headers, and the construction of a building in the file of its Create

Account C kit (second builder machine). 2 rows, two changed headers of `engine/`, no new header. Built with `respell_batch.py prep / build` at ca1a37e081, gated at 929e2b3ab5.

**On top: what needs reading**

- **No name changes, no home changes between strong and pick-any, no table changes, no new row.**
- **0x007E8870, `CTCDCameraPoint::Construct`:** the five local classes and the adapter with four invented virtual functions are gone. The row has the same text as the landed `CTCDNavigationSeed::Construct` 0x00778D60.
- **0x0082D920, `CThingBuilding::Create`:** `CThingBuilding::ConstructFromParams` no longer has its body in the class. FableWin.pdb gives it the source lines `thing_building.cpp` 43-45 (`srclines.py`), before `Create` in lines 122-141. The header only declares it, and the file of `Create` defines it. `Create` still expands it, as Fable.exe does.
- **The object of 0x0082D920 now has a strong function without a row:** `ConstructFromParams`, 36 bytes, equal to Fable.exe at 0x0082CFD0. Nothing in Fable.exe calls that address, and no word of the file holds it. No other source, test or binding line of the tree names it.
- **Headers:** `CTCDCameraPoint.h` gets the switch `FABLE_RETAIL_CTCDCAMERAPOINT_CONSTRUCT`, off by default, which declares `Construct` (private in both PDBs). In `CThingBuilding.h` the function loses its body under `FABLE_RETAIL_CTHINGBUILDING_CREATE`, a switch that only 0x0082D920 sets.
- **`// Leaf:` and `// Flags:` lines written by the build:** none.

## 1. Evidence

- Both rows are equal to Fable.exe: 127 and 153 bytes.
- Slots and lengths were read from Fable.exe by the builder's table check and by gate step 6 on the finished objects: 2 OK.
- Names: both stand in Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
- Access letters (`access_def.py`): 2 of 2 objects, 0 names with another letter, before and after the build.
- Copies: every function that the objects reach was compared with Fable.exe by the addresses in its own code: 3 functions, none differs.
- Header readers with the switches off, sources and tests: 1,206 rows can reach one of the two headers by their source or their test. The text after the preprocessor is the same before and after for all of them, values of `__LINE__` included. They were not compiled.
- Checks before the gate, with the kit applied at ca1a37e081: pre-check PASS; step 4: 2 of 2 rows; step 4c: 8 references, 0 BAD; step 4d: 2 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 2 rows, 0 not PASS. Both link the row's own object. That of 0x007E8870 is new; the old one tested a model. That of 0x0082D920 is the landed one.
  - Three deliberate errors, each in a copy of a row: all three tests failed.
  - Both tests were run once more with every freed block filled with 0xDD: both pass.
  - The callees are stand-ins, so the tests say nothing about them.

## 2. Open work

- 0x0082CFD0 has no row. It can be a thin row of 0x0082D920.
- Four more functions beside these classes have no row: 0x00778E40 and 0x007E89E0 (`CThing::GetTCDriver` for the navigation seed and the camera point), 0x007E8980 (`CTCDCameraPoint::Create`) and 0x00751790 (likely `CTCLook::InitialiseConsoleVariables`).
- The order of functions in a linked image was not checked.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: the camera point's Construct on the shared headers, and a building's construction in the file of its Create (C_CAMPOINT_1)`
- Body: `CTCDCameraPoint::Construct had five local classes and uses the shared headers now. CThingBuilding::ConstructFromParams stands in the .cpp file, as the debug PDB's source lines say, and no longer in the class. No name changes, and no row's own function changes a byte.`
