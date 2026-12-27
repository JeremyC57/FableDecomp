# C_LEVELWAD_1: the level list of the WAD build step comes from the real function (3 rows)

Account C kit (second builder machine). Rows 0x00501D30 (`CWorldMap::GetLevelFilesFromWorldFile`) and 0x00502170 (`CWorldMap::CreateWorldLevelWad`), and 0x00414E30 (`CStringParser`'s constructor from a text). No header changes. One compiler flag changes, for 0x00501D30 and its thin row. Built with `respell_batch.py prep / build` at 7dc88a4607, gated at c9f0c6e50e.

**On top: what needs reading**

- **This kit changes what a linked program does.** 0x00502170 had its own copy of `GetLevelFilesFromWorldFile`, a stand-in that did not read the world file and called a helper that exists nowhere. Fable.exe calls 0x00501D30 there (one call, at 0x005021AF). Now the row does too.
- **Both functions stand in one source file,** the one of 0x00501D30; 0x00502170 is a thin row of it (`OPTION_S.tsv`). Both stay strong. Reason: in 0x00502170 Fable.exe keeps begin and end of the list in registers after the call, which VC7.1 does only when it can see that the callee does not keep the list's address.
- **0x00414E30 goes from strong to pick-any.** Its body stands in the class's header. Fable.exe expands it in 0x00501D30 (0x00501DD2 to 0x00501E0D) and calls it in ten other places. In Ego_r.pdb and FableWin.pdb the function stands in `command_line.obj`, a file that only uses the parser, among other functions of headers; the parser's own functions stand in `lib_string_parser.obj` in both. The object of 0x00501D30, and with it that of the thin row 0x00502170, holds an equal pick-any copy, which a strong home does not allow. The row uses the shared header now instead of a local class.
- **A fault of 0x00414E30's object goes with it:** its deleting destructor (slot 0 of 0x0122D874) did not end the list of comments. Fable.exe's 0x004047D0 does.
- **0x00501D30 gets the flag `/Gr`** (`CATALOG_EDITS.tsv`; the thin row has the same flag as its parent). The reason stands in Fable.exe, not only in equal bytes: STLport's free functions take their first two arguments in `ecx` and `edx` there. `_M_fill_insert` 0x004126E0 calls 0x0040DD60, 0x0040FBF0, 0x0040F5B0 and 0x0040E0D0 that way, and `_M_insert_overflow` 0x00412330 calls 0x0040DD60; the PDB names of these functions say `__fastcall` (`YI`). Without the flag the object holds copies of `_M_fill_insert` (286 bytes for 256) and `_M_insert_overflow` (280 bytes, other call of the helper) that differ from these homes, and `resize` uses them. The landed row 0x0040DD60 and the `CWorldMap` row 0x00509A20 carry the same flag. The flag changes no other function of the object: only the names of the helpers.

## 1. What changes

- The shared switch `FABLE_RETAIL_STLP_VECTOR` shows the bodies of STLport's `resize`, `_M_fill_insert` and `_M_insert_overflow`; 1,292 landed rows have it. The row's special switch that only declared `resize` goes away. The landed switch `FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD` gives the helper of `_M_fill_insert` the name of its home 0x0040FBF0.
- 0x00502170 uses the shared `std::vector` instead of a local class, and calls 0x00501D30 by its PDB name.
- `reloc_bindings.tsv`: the binding of the stand-in's name goes. No other row used it.

## 2. Evidence

- Own functions: 1,087 and 383 bytes, equal.
- Copies: C's reader found no copy that differs from its home in any object, used or unused.
- 0x00414E30: 88 bytes, equal; its class table is right.
- Class tables in the joined object: `CDiskFileWin32` 16 slots, `CStringParser` 1, `CWADBank` 20, all right. Gate step 6: 3 OK.
- Checks before the gate, with the kit applied at 7dc88a4607: pre-check PASS; step 4: 3 of 3 rows; step 4c: 116 references, 0 BAD, 1 call whose name is not that of the home: 0x00501D30 calls 0x004046B0 as the destructor of the list's base class, as it does at HEAD since C_LISTBASE_1; the landed row of the home has that same name (its Leaf line and `reloc_bindings.tsv`), only the generated naming status `naming/status/NAMES.tsv`, which this check reads, still has the older name `~list`; step 4d: 3 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 3 rows, 0 not PASS. All three link the row's own object.
  - 0x00501D30 runs on ten small world files: empty, other words only, one level, several levels, levels out of order, map 0, a map without a name, the proximity switch, a name without its closing sign, and a name without its opening sign (the function throws).
  - 0x00502170 runs through 0x00501D30 in the same object, from the text to the files that go into the bank.
  - The test shows the old fault: the old object does not link, and with its missing helper added it puts no level into the bank and the test fails.
  - 0x00414E30: every argument reaches `Init`, the list starts empty, and the deleting destructor ends all members. HEAD's object fails this test.
  - `CStringParser` (in the tests of the other two rows), the strings, the file and the bank are stand-ins, so the tests say nothing about them.

## 3. Not checked

- The order of functions in a linked image.
- `g_WADBuildLevels` (0x0137545A) keeps the descriptive name that it has at HEAD.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: the WAD build step reads the level list with the real function (C_LEVELWAD_1)`
- Body: `CWorldMap::CreateWorldLevelWad had a stand-in for the function that reads the world file, so a linked program would have found no levels. Both functions stand in one source file now, as in Fable.exe, and the call reaches the real one. Both keep their bytes. CStringParser's constructor from a text is a function of its header now.`
