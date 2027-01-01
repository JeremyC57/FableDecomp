
## Tests

- Fifteen rows have a new test that links the row's own object.
- Thirty wrong variants, two or more for each of the fifteen except 0x00B38890, which has one: all rejected (logs/variants.txt).
- 0x00BA5260, 0x00BA2350 and 0x00BA6240 keep their tests. Those are models that do not run the object (MODEL_TESTS.tsv). What speaks for these three is the comparison with Fable.exe.

## Results

- builder, at 3256e2a54f: 18 rows proven, 0 renames, 0 table lines, 0 lines left
- strict leaf and headers: 23 of 23 MATCH or RELOCATION_MATCH with PASS
- tests: 18 of 18 PASS
- own functions: head object and kit object hold the same bytes for all 18 rows; the address fields differ only in the numbers of the local jump labels of 0x00BA2350
- 3d: orphan_check rc 0
- 6: 562 references, 0 bad; 6b: 0 clashes. Of the new names 151 outside copies were read: all 151 are pick-any and identical
- 7b: gained 0 by unit. Linked row by row it gains two names, `RenderPrimitiveToShadowBuffer` and `SetupStaticBlocksNoMorph`, because every thin row compiles the whole unit
- selection changes: 8 of 18 rows, strong to pick-any, all stated in HOME_CHANGE.tsv; home_change.py --report rc 0
- package gate PASS, pre-check PASS

Hand-written files: CATALOG_EDITS.tsv (one line), HOME_CHANGE.tsv (eight lines), MODEL_TESTS.tsv (three lines; added after the package gate and the pre-check). The builder ran with a local commit that held only the catalog line (28eda4bcf2); it is taken back and was never pushed.

## Not checked

- No full link and no run of the game.
- No emulator run: no function of the kit changes its bytes.
- The model tests of the three rows above.

## Landing

- Queue subject: `land: the static mesh renderer is one file again, with the texture functions of Fable.exe`
- Body: `SetupStaticBlocksNoMorph used shortened copies of GetDiffuseTexture, GetBumpTexture and GetTexture. It now stands with the other fourteen functions of engine_primitive_manager_static_meshes.cpp in one unit and uses the real ones. Three small functions that the debug build keeps inline are inline here too. All 18 functions keep their bytes and call targets; fifteen rows have a test that runs their own object.`
