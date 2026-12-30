# C_CPPFORM_1: functions of a .cpp file that were landed as inline ones, 24 rows

Account C link-first kit, from the list of pick-any rows whose source is a .cpp file. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **Five homes go from pick-any to strong**: 0x004AFD80, 0x00AA7590, 0x00AA75C0, 0x00AA76D0 and 0x00761B90, each with a line in TO_STRONG.tsv. The reason is the source line in FableWin.pdb.
- **Four rows get /GS and three get /Gr**, because they join a file that is compiled with it: 0x00AA8360, 0x00AA83B0, 0x00AA8490 and 0x00AA9600; 0x00761B90, 0x00761BD0 and 0x00765370. CATALOG_EDITS.tsv has the lines.
- **Three homes stay pick-any**: 0x00765370, 0x00AA8D50 and 0x00AA8D80 are scalar deleting destructors (??_G). The compiler makes them itself in every file that needs them, so pick-any is the only form they can have.
- **Three pairs of double definitions end**: 0x00760020 and 0x00760190, each with 0x007634E0, and 0x004AF5B0 with 0x004B01B0.
- **Two shared headers change**: engine/CQuestManager.h loses the switch FABLE_RETAIL_CQUESTMANAGER_CONTAINSREGION_BOOL_ARMS, which has no user after this kit, and in engine/NShape_CSubdivisionTriangle.h a switch gives a declaration where it gave an inline body. No row outside the kit gets another text by them.
- **No device is new**: no pragma, no forced inlining, no helper function. Three __forceinline and two helper functions (in 0x004AFD80 and 0x00761BD0) went.
- **Six switches that the shared headers have already are new in three files**, each needed (logs/measure.out): in 0x004B01B0 ..._CQUESTMANAGER_ACTIVEQUEST_CONTAINSREGION and ..._CQUESTMANAGER_ISACTIVEQUESTINREGION (two declarations; the file does not compile without them), ..._STLP_FIND_RANDOM_DISPATCH and ..._STLP_FIND_NOINLINE_BODY (the body of std::__find, which HEAD's file wrote out itself); in 0x007634E0 ..._C3DVECTOR_CROSSWITHUP, the inline function that the row 0x00760190 uses; in 0x00AA8830 ..._CCHUNKEDFILESUPERCHUNK_REMOVEALLSUBCHUNKS, a declaration.

## 1. What changes

24 rows. 0 functions take another name; the others keep theirs and only call by better names. Shared headers: 2 edited, 0 new; see below.


**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe :

| Target | Name | Rows |
|---|---|---|

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x00AA8360 - -> /O2 /Oy /W3 /GS, 0x00AA83B0 - -> /O2 /Oy /W3 /GS, 0x00AA8490 - -> /O2 /Oy /W3 /GS, 0x00761B90 - -> /O2 /Oy /W3 /Gr, 0x00761BD0 - -> /O2 /Oy /W3 /Gr, 0x00765370 - -> /O2 /Oy /W3 /Gr, 0x00AA9600 - -> /O2 /Oy /W3 /GS.

**Not a plain rename.** The five functions were written `inline`, so that several rows could expand them without a second strong definition. In the retail source they are ordinary functions, and the functions that expand them stand in the same source file. 0x00AA8360 had a class family of its own beside the shared headers. The file of UpdateSubdivisions 0x007634E0 held strong second bodies of 0x00760020 and 0x00760190, which had files of their own, and the file of 0x004B01B0 one of 0x004AF5B0. The kit has 24 rows.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00AA8360 | CBaseClassNonCopyable CChunkedFileChunk CChunkedFileSuperChunk | none |

**Measured against Fable.exe.** exe.py: rows 24 equal to Fable.exe 24 other bytes 0 other target 0. retail.sh: 24 rows EQUAL.

**Why the five are strong.** srclines.py on FableWin.pdb gives lines of a .cpp file for each: ContainsRegion quest_manager.cpp 2867-2874, the constructor of CSubdivisionTriangle tc_geometric_shapes.cpp 887-890, the constructor of CChunkedFileChunk lib_chunked_file.cpp 161-164, its destructor 170-171, the constructor of CChunkedFileRawDataChunk 655-658. Fable.exe has them expanded only in functions of the same source file. A line in a .cpp file alone would not do, for `inline` may stand there too, so each has a second reason. For three it is the place in the debug object, where a function that is emitted on demand follows its first user: ContainsRegion is function 237 of quest_manager.obj and its first user 121; the constructor of CChunkedFileChunk is function 15 of lib_chunked_file.obj and its first user 27; the constructor of the raw data chunk is 62 and its first user 56. The other two do follow their first user, so for them the place says nothing. The destructor 0x00AA75C0 is reached by a call or a jump from functions of at least three other source files (0x00A999B0 of lib_3d_anim_file.cpp, 0x00AA5C80 of lib_3d_mesh_file_extras.cpp, 0x00ABC7B0 of lib_3d_mesh_file_submesh.cpp), though it is empty: those files saw a declaration only. The constructor 0x00761B90 stands in Fable.exe directly in front of its destructor, among the 49 functions 0x0075FE30 to 0x007634E0, which all have lines of tc_geometric_shapes.cpp; what the same object has from a header or from the compiler begins behind them, at 0x00763A10. That is a sign and not a proof: it is the weakest of the five. (logs/srclines.out, logs/place.out; TO_STRONG.tsv has a line for each.)

**The file of 0x00AA8830** (CChunkedFileSuperChunk::ReadFromFile) had seven functions of lib_chunked_file.cpp already. The two constructors of the super chunk, 0x00AA8360 and 0x00AA83B0, and its destructor 0x00AA8490 are in it now; they expand the constructor and the destructor of CChunkedFileChunk. The functions stand in the order of their addresses in Fable.exe. The three get /GS, the flag of that file; none of them has a buffer that needs a check, and their bytes do not change.

**Six rows come along because their objects change**, though their own code does not: 0x00AA7710, 0x00AA7850, 0x00AA84F0, 0x00AA8D50 and 0x00AA8D80 include the file of 0x00AA8830, and 0x00AA9600 included that of 0x00AA8360, which is a thin row now; it takes the file of 0x00AA8830 itself. It gets /GS with it: without the flag its copy of ReadFromFile has 876 bytes for 889. The header proof does not see such rows; tools/includers.py finds them.

**The file of 0x004B01B0** (CQuestManager::IsRegionValidInRegionLockingMode) has GetActiveQuestFromScriptName 0x004AF5B0, ContainsRegion 0x004AFD80 and IsActiveQuestInRegion 0x004AFDD0 as well now, in the order of their addresses. It had a strong body of the first one already, a second definition beside the row 0x004AF5B0; that row is thin now. The file-local helper that took the address of ContainsRegion to keep a copy of it is gone, and so is the copy of std::__find that was written out in the file: stlport/fable_algorithm.h has the same body behind FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH and FABLE_RETAIL_STLP_FIND_NOINLINE_BODY, which 0x004AFD80 and 0x004AFDD0 set already. The `noinline` in the second one does nothing here: without the keyword every function of the file has the same bytes. With a declaration alone ContainsRegion, IsActiveQuestInRegion and 0x004B01B0 have 43, 83 and 262 bytes for 41, 72 and 277.

**engine/CQuestManager.h.** FABLE_RETAIL_CQUESTMANAGER_CONTAINSREGION_BOOL_ARMS is gone: the three rows of this kit were its only users. They take the declaration of ContainsRegion that is there for 0x004B11A0 (FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST_CONTAINSREGION). The comment "Not with _CONTAINSREGION" went with it: both switches may stand together now, and the function is declared once. The other inline body behind ..._REGIONLOCK is left for 0x004B3860 and 0x004B3A20, which do not call it, so that their text does not change.

**The file of 0x007634E0** (NShape::CBasicShape::UpdateSubdivisions) is seven rows of tc_geometric_shapes.cpp now, in the order of the source lines: IsLineIntersectingWithOthersInList 0x00760020 (82-128), IsTriangleWithPointsInside 0x00760190 (132-185), FractureShape 0x00763060 (189-293), UpdateSubdivisions (845-882), the constructor 0x00761B90 (887-890) and the destructor 0x00761BD0 (894-896) of CSubdivisionTriangle, and its deleting destructor 0x00765370, which stays pick-any. The bodies of 0x00760020 and 0x00760190 are those of their own rows; the second bodies in this file had another text for two lines. They have to stand here: with declarations alone FractureShape has 1156 and 1164 bytes for 1146, and UpdateSubdivisions 639 for 627.

**Three __forceinline went.** The hand-written specialization of std::__uninitialized_fill_n for C3DVector is gone: without it every function of the file has the same bytes. The bodies of ~CClosedShapeBase and ~CSubdivisionTriangle in that file had the keyword so that 0x00765370 expands them. With the destructor at its place behind the constructor it is not needed. The helper function of 0x00761BD0, which only called the constructor, is gone too.

**engine/NShape_CSubdivisionTriangle.h.** The constructor had an inline body behind FABLE_RETAIL_NSHAPE_CONSTRUCTOR_BODIES_PASS26; the switch gives its declaration now. The comment in 0x00761B90 that the body stays in the header is corrected.

**Tests.** 22 of the 24 tests are written anew. The tests of 0x00760020 and 0x00760190 linked their row already; they get lines for the names that the larger file needs. Of the other old tests only that of 0x00761B90 linked its row; the rest held a copy or a model of the function. All 24 link their row now, and none of them links without it. The new ones call the function by an alternate linker name and stop at any call that is not expected. Nine of the 13 chunk tests compare every byte of the object; the other four, those of the destructors 0x00AA7710, 0x00AA8490, 0x00AA8D80 and 0x00AA9600, compare the class tables, the calls and the freed blocks. That of ReadFromFile 0x00AA8830 reads streams of up to five chunks, registered types and unknown ones, with the bytes of the stream lying ready in pieces of 0, 3, 4, 8 and 200; a plain model writes down every call the function has to make, with order and values, and then the list, the counts, the parents and all memory are compared. That of AddSubChunk adds nine references to six chunks and checks parent, order, counts and the one block that is left after each. That of the destructor 0x00AA8490 holds chunks in both arrays, one of them twice and one that somebody else holds too, and counts each release and each block that is freed. That of 0x004B01B0 runs every choice of four quest names, one of them unknown. FractureShape cuts 6000 drawn shapes and UpdateSubdivisions 1500; a model with plain arrays says which triangles come out, what is left, how often the two functions outside the file are asked, and that all other memory is given back. 90 controls were run, each with one error in the function, and the tests failed on every one of them.

**Comments.** Five names of parameters and locals are now those of FableWin.pdb: script_name and pactive_quest in 0x004AF5B0, active_quest in 0x004AFDD0, chunktype in 0x00AA8360, src in 0x00AA83B0. Comments that HEAD has and that were not true are corrected: 0x004AF5B0 spoke of explicit locals that its text does not have and called 0x004B01B0 by an old name; the heads of 0x00AA7590, 0x00AA76D0, 0x00AA84F0 and 0x00761B90 name the parameters as the text does.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse.
- Slot names against the homes: all 555 slots of the 6 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.

## 3. Open work

- 0x004B3860 and 0x004B3A20 still see an inline body of ContainsRegion in engine/CQuestManager.h. Neither calls it and no copy of it is in their objects; the body can go when the two rows are touched.
- 0x005FD0F0 calls ContainsRegion through a class of its own.
- 0x00ABC890, 0x00ABC7B0, 0x009FC5C0 and 0x0083FBC0 were on the same list of pick-any rows. They are strong at HEAD already.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 24.
- Behaviour tests (`logs/kit_tests.log`): 24 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 20 rows pass, 0 stop.
- Call targets (step 4c): C_CPPFORM_1: 141 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_CPPFORM_1: 24 rows read, 5 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 24 row objects, 0 clashes; 5 new self names, 0 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_CPPFORM_1 renamed homes 5 call sites 10 groups to look at 0
- Local classes (`local_models.py`): 20 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 294 names, 0 wrong.
- The builder's check (`LAND_BUILDER=1 land_check.sh`: steps 0 to 6b, the tracker and the size guard) passed on FullDecomp-C b507b6911e (`logs/land_check.log`, last line). Steps 7b, 7c and 7d and the selection report were read ahead on its objects, without a stop.
- **Selection change (step 7d).** 5 homes, 0x004AFD80, 0x00761B90, 0x00AA7590, 0x00AA75C0, 0x00AA76D0, go from pick-any to strong: 5 with the reason in TO_STRONG.tsv (0x004AFD80, 0x00761B90, 0x00AA7590, 0x00AA75C0, 0x00AA76D0).
- The builder's check (LAND_BUILDER=1: steps 0 to 6b, the tracker, the size guard) passed on this stage on b507b6911e (`logs/land_check.log`); the full gate runs once, at the landing.

## Landing

- Queue subject: land: five functions that were landed as inline ones are ordinary functions again, in one file with the functions that expand them (24 rows)
- Body: CQuestManager::CActiveQuest::ContainsRegion, the constructor and the destructor of CChunkedFileChunk, the constructor of CChunkedFileRawDataChunk and the constructor of NShape::CSubdivisionTriangle were pick-any. FableWin.pdb has all five on lines of a .cpp file. They are strong now. The functions that Fable.exe has them expanded in stand in the same file: ReadFromFile of the super chunk with its two constructors and its destructor, three functions of CQuestManager, and UpdateSubdivisions of the basic shape with six more rows of tc_geometric_shapes.cpp.
