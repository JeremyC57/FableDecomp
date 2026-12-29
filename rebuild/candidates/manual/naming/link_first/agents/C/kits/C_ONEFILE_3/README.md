# C_ONEFILE_3: five source files for functions that were defined twice, 13 rows

Account C link-first kit, from A's list of double definitions. 13 rows, two switches in two shared headers, one new compiler flag for four rows and one for a fifth. No function changes: every row's own bytes are Fable.exe's before and after. No name changes.

**On top.**

- **Five files hold twelve rows now.** Rows of one source file of the game stand in one text; the other rows include it: 0x00AB37B0 with 0x00AB3740 and 0x00AB3870, 0x00ADD690 with 0x00ADD920, 0x00B3BE10 with 0x00B3C4B0 and 0x00B3C5D0, 0x00BE2CD0 with 0x00BE3110, 0x00F35C60 with 0x00F36A30. The thirteenth row, 0x0047CE40, comes along for its selection (next point).
- **One home becomes pick-any: 0x0047CE40, std::fill for bytes** (HOME_CHANGE.tsv). It was a strong definition written out in its row. With /Gr the three rows of 0x00B3BE10 write copies of it, as other rows do at HEAD (among them 0x009AFB90, 0x009F4590, 0x00A4EFC0, 0x00A7AF60). In Fable.exe it is called six times from byte vector code and is expanded in place in the byte fill_n 0x0040E3A0, so it is an inline function. No PDB has the name, because the debug builds use another standard library; it is the `unsigned char` overload of fill in STLport 4.6, _algobase.h. Its body comes from stlport/fable_containers.h now, 46 bytes, equal to Fable.exe's.
- **/Gr is new for 0x0047CE40, 0x00B3BE10, 0x00B3C4B0 and 0x00B3C5D0.** Fable.exe shows it: 0x00485B6C hands std::__copy_trivial its arguments in ecx and edx (0x00485BA3). Without the flag the three rows of 0x00B3BE10 have the same bytes, but their copies of 0x00485B18, 0x00485B6C and 0x00485F3A push the arguments and differ from their homes, and the unused copy of the constructor vector<bool>(n, x) 0x00451583 differs too (44 bytes for 49).
- **/GS is new for 0x00BE3110.** One file has one set of flags, and 0x00BE2CD0 has it at HEAD.
- **Two shared headers change, one switch each, off by default:** FABLE_RETAIL_CENGINELANDSCAPEMESHBUILDER_BUILDSHAREDINDEXBUFFERS in engine/CEngineLandscapeMeshBuilder.h (the declaration of the function) and FABLE_RETAIL_CVERTEXSTREAMFORMAT_GETDATATYPESIZE_DECL in engine/CVertexStreamFormat.h (GetDataTypeSize is declared, its body stands in the .cpp). Only rows of this kit set them. The 205 readers of the two headers were preprocessed with the old and the new text: 0 differ.
- **No device is left.** The `__declspec(noinline)` marks in 0x00AB37B0, 0x00ADD920, 0x00B3C5D0 and 0x00BE3110 and the `auto_inline` pragmas in 0x00BE3110 are gone.
- **One helper that is not of the game:** AddressOfByteFill in 0x0047CE40 (see What to read). It is a strong function in an unnamed namespace, and foreignsel.py stops at it.
- **Used copies that differ from their home: 0. New unused copies that differ: 0.**

## What was wrong

Five rows had a second, strong definition of a function that has a row of its own, with other bytes than Fable.exe. Fable.exe calls the home in every one of these places.

| Row | Function defined a second time | Bytes, copy and home |
|---|---|---|
| 0x00AB37B0 | CVertexStreamFormat::GetDataTypeSize 0x00AB3740 (0x00AB3870 had a pick-any copy) | 98, 108 |
| 0x00ADD920 | C3DBoundingSphere::FastBuildFromPoints 0x00ADD690 | 660, 648 |
| 0x00B3C5D0 | CEngineResourceManager::BuildAlphaStippleTexture 0x00B3BE10 | 1609, 1684 |
| 0x00BE3110 | CEngineLandscapeMeshBuilder::BuildSharedIndexBufferGenerationTables 0x00BE2CD0, a stand-in body | 27, 1088 |
| 0x00F36A30 | NFractal::CNoise::PerlinNoise 0x00F35C60 | 320, 316 |

0x00B3C5D0 also defined BuildHWStipplePatterns 0x00B3C4B0 a second time, with the right bytes.

Copies of vector functions differed too. 0x00B3BE10 used wrong copies of two of them (0x00451583 and 0x00486189), 0x00B3C5D0 of eight (0x00451583, 0x00464931, 0x004649A3, 0x00464ACE, 0x00485B6C, 0x00485F3A, 0x00486189 and 0x004861DF). All of them are equal to their homes now, or the row calls the home.

## What to read

- **GetDataTypeSize 0x00AB3740** has one `case` for each enumerator, grouped by size. With the labels of one size on one return the function has 98 bytes and a table of byte indexes; 0x00AB37B0 and 0x00AB3870 then differ from Fable.exe too. The names of the enumerators are those of Ego_d.pdb.
- **0x00B3BE10.** The file is speed code. The copies of vector<unsigned char>, of the constructor vector<bool>(n, x) and of vector<long>::push_back are size code, as at their homes: stlport/fable_vector_byte_size.h, stlport/fable_vector_bool_fill_ctor_size.h and FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26. The headers stand at HEAD; stlport/ does not change. The three rows have the same bytes with and without the two size headers.
- **Two resize functions are declared as specializations and not defined:** vector<CTexture>::resize 0x0049B7F0 and vector<unsigned long>::resize(n, x) 0x00464931. Fable.exe calls both (0x00B3C665 and 0x00B3C8CA). Without the two lines the compiler expands them and 0x00B3C5D0 has 1425 bytes for 1363.
- **The byte fill_n 0x0040E3A0** is written into the three rows by the compiler: unused, equal to its home.
- **The local classes are gone** from 0x00AB3740 (with an enum of its own, whose enumerators had made-up names), 0x00AB37B0, 0x00ADD920, 0x00B3C4B0 and 0x00BE3110; the shared headers of the engine classes take their place. No row of the kit has a class of its own.
- **Lines of the old head comments** that spoke of stand-ins, of local models or of the noinline marks are gone.
- **GFLimit** in 0x00F36A30 was written out in the row; it comes from engine/GFLimit.h now.
- **At2 in 0x00F35C60 keeps two pairs of brackets round its sum.** The bytes need them: with one pair the function has 312 bytes for 316. A comment at the line says so.
- **Two switches lose their last user:** FABLE_RETAIL_NFRACTAL_CNOISE_DONOR_LERP_PASS26 and FABLE_RETAIL_NFRACTAL_CNOISE_GRADIENT_GROUPING_PASS26 in engine/NFractal_CNoise.h. The kit leaves the header as it is.
- **0x0047CE40** has a helper that takes the address of the function, so that the compiler writes it from the header. It is AddressOfByteFill in an unnamed namespace, and nothing calls it. Without it the object holds no copy of the row's function (measured). A static reference in its place makes the compiler write a start-up function, so the helper stays. The landed row 0x00405BC0 does the same.

## Tests

- All 13 rows have a test that links the object of the row; none runs a copy of the function.
- **Controls.** The own function of every row was changed at one place at a time (a constant, an offset, a jump turned round, a call): 635 changed objects, 547 fail the test. The 88 that pass were read, and none changes what the function gives for the inputs of the test:
  - 0x00AB3870 22: the factor of a division by 20, moves over an empty tail of a list, the size of a type that has no D3D type (its declaration is thrown away), a value above the last type.
  - 0x00ADD690 and 0x00ADD920 10 each: indices that are written again before they are read, the start value 1e30 of a minimum, the limit of an unrolled loop, flag bits that only NaN sets. NaN is not tested.
  - 0x00B3BE10 12: more repeats of a pass that has settled, `true` as 5, the emptying of a list at its end, the null pointer of an empty mask list (the loop round it does not run when there are no points), flag bits.
  - 0x00B3C4B0 1: a bit that the next shift drops. 0x00B3C5D0 8: the upper half of size checks that is never above zero, sizes that are only asked for zero, the end of the storage of the 0x1000-byte list, which never grows.
  - 0x00BE2CD0 14: twelve in two arms of the strip that no grid reaches (the test proves it for its grids), one in a size check, one in the first compare of an arm that is not taken. 0x00BE3110 5: stack room, a value that the callee sets, 16 against 20 in a loop that doubles.
  - 0x00F36A30 6: stack room and flag bits.

## Proof

- **Bytes.** All 13 rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** 3 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py).
- **Copies that the rows use.** 0 used copies differ from their home.
- **Copies outside the kit (step 6b).** 0 clashes. 9 names are new in the kit; 7 objects of landed rows outside write copies of them, all identical, 0 listed as different.
- **Selection change (step 7d).** 1 homes, 0x0047CE40, go from strong to pick-any. 1 stand in HOME_CHANGE.tsv and on the MAY list of home_change.py (0x0047CE40). No other home changes.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 13 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Call targets (step 4c).** 149 references read, 0 to a wrong address or value.
- **Things (ROWDATA).** 13 rows read, 61 constants, strings and tables compared, 0 differ.
- **Local models.** local_models.py: 13 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv is empty.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**LEFT.tsv.** No line: the build proved all 13 rows that have a HEAD object.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C a74b2f1c1e; stage sha 1f8e07c74c7723fd63ee272cdcfa9883d7b130fa.

## Landing

- Queue subject: land: five source files hold twelve functions, six of them had a second definition in another object
- Body: BuildAlphaStippleTexture, BuildHWStipplePatterns, BuildSharedIndexBufferGenerationTables, FastBuildFromPoints, GetDataTypeSize and PerlinNoise were defined in their own object and once more in the object of a caller, five of them with other bytes than Fable.exe. Caller and callee stand in one file now, as in the game's source, on the shared headers and with one set of flags. The byte std::fill 0x0047CE40 takes its body from the shared header.
- For A: lines 347, 348, 370, 392, 426, 1166 and 1953 of the table of double definitions (DOUBLE_DEFS_2026-12-23.tsv) end with this kit.
