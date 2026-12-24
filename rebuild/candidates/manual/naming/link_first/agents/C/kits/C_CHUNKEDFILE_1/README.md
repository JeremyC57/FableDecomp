# C_CHUNKEDFILE_1: the chunked file classes have right class tables and one name per function

Account C kit (builder CB2): 75 rows, 2 shared headers, 8 rows with a new name of their own function (RENAME.tsv has these and the names of the callees). **Built from B's hand-over** (B_CHUNKEDFILE_1, 85 rows). The other 13 rows of B's kit, which have no name in common with these, are C_CHUNKEDFILE_2. Built with `respell_batch.py prep / build` (names in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at 7a6fd3d1a1. It needs no other open kit; C_CHUNKEDFILE_2 can land before or after it.

**What differs from B's patch.** Every row was compiled and compared again on the newest text, and all checks in section 2 are new. These rows have another text:

- 0x00AA84F0, CChunkedFileSuperChunk::AddSubChunk, was not in B's kit. It had a full text of its own, and 0x00AA8830 defines the same function as well: retail has it expanded twice there. Both definitions were strong. It includes 0x00AA8830 now and has no code of its own (69 bytes, equal to Fable.exe). The two places in Fable.exe: 0x00AA897B to 0x00AA8A49, where _M_insert_overflow is expanded as well, and 0x00AA8B15 to 0x00AA8B4E, which calls it. Each begins with SetParent's store.
- 0x00AA8D50, the deleting destructor of CChunkedFileChunk. B's text built an object of a made-up derived class, because CChunkedFileChunk is abstract, and that class had a function table with no counterpart in Fable.exe. The object of 0x00AA8830 holds the function already, so the row includes that file now (36 bytes, equal to Fable.exe). The address stands in slot 0 of the class table 0x0129E474 and nowhere else.

- 0x00AA7850 CreateNewInstance and 0x00AA8D80, the deleting destructor of CChunkedFileRawDataChunk, are thin rows of 0x00AA8830 as well. That unit has the class's constructors and its destructor, and all of these functions are in lib_chunked_file.obj in Ego_r and FableWin. CreateNewInstance is one more ordinary function there; the compiler writes the deleting destructor with the class table. At HEAD both rows wrote the class out themselves, and 0x00AA8D80 forced the destructor inline; nothing is forced now.
- Six classes have one unit each (22 rows, next section but one). In B's patch each of these rows wrote its class out itself, and constructors and destructors stood in up to four objects.
- 0x00ABC6E0 and 0x00ABECF0 were not in B's kit. They are thin rows of two of these units.

AddSubChunk, the deleting destructor and 0x00AA8830 are in lib_chunked_file.obj in Ego_r and in FableWin.

**Six homes turn pick-any.** What each one is, and which objects hold a copy:

| Home | Kind | Basis | Copies in other objects |
|---|---|---|---|
| 0x00A9A2E0 deleting destructor of C3DAnimFileRootChunk | made by the compiler | own rule for `??_G`; slot 0 of 0x0129DFF0 | 0x00A98E60 0x00A98F40 0x00A99420 0x00A99510 0x00A9A730, and the kit row 0x00A999B0 |
| 0x00A9CE20 deleting destructor of C3DMeshFileRootChunk | made by the compiler | the same; slot 0 of 0x0129E090 | 0x00A9AD80 0x00A9AE60 0x00A9B640 0x00A9B740 0x00A9BBE0 0x00A9D2A0 |
| 0x00AA7590 CChunkedFileChunk(const char*) | inline function | MAY list, HOME_CHANGE.tsv | the kit row 0x00AA83B0 |
| 0x00AA75C0 ~CChunkedFileChunk | inline function | MAY list, HOME_CHANGE.tsv | 0x00AA9600 (thin row of the kit row 0x00AA8360), and the kit rows 0x00AA8360 0x00AA83B0 0x00AA8490 |
| 0x00AA76D0 CChunkedFileRawDataChunk(const char*) | inline function | MAY list, HOME_CHANGE.tsv | none |
| 0x00A9D330 ~CMirroredTextureHighlightsChunk | inline function | MAY list, HOME_CHANGE.tsv | 0x00A9BBE0 |

Every copy in this table is identical to its home (`comdat_cmp`, in step 6b of the pre-check). At HEAD the copies of 0x00AA75C0 in 0x00ABC8E0 and 0x00AC4FE0 differed. Both rows are in the kit and no longer hold one.

## Six units, one per class

At HEAD the constructor, the destructor, CreateNewInstance and the deleting destructor of these classes were four rows with a class text of their own each. Every object needed the neighbours' functions and defined them again, some of them strongly. Now each class has one unit on the class of its shared header, and the other rows only include it. Every row matches Fable.exe without a flag, and the tables are right in every slot.

| Class | Unit | Thin rows |
|---|---|---|
| C3DMeshFileSmoothingGroupsChunk | 0x00ABC470 constructor | 0x00ABC4A0 destructor, 0x00ABC500 CreateNewInstance, 0x00ABECB0 deleting destructor |
| C3DMeshFileUniqueVerticesChunk | 0x00ABC560 constructor | 0x00ABC590, 0x00ABC5F0, 0x00ABECF0, the same three |
| C3DMeshFileGroupChunk | 0x00ABC650 constructor | 0x00ABC680, 0x00ABC6E0, 0x00ABEDD0, the same three |
| C3DMeshFileTrianglesChunk | 0x00ABC860 constructor | 0x00ABC890, 0x00ABC8E0, 0x00ABEE50, the same three |
| C3DAnimFileBoneMaskChunk | 0x00AB0700 constructor | 0x00AB0730 CreateNewInstance, 0x00AB0B50 deleting destructor |
| CMirroredTextureHighlightsChunk | 0x00AC4FE0 CreateNewInstance | 0x00A9D330 destructor, 0x00A9D360 deleting destructor |

- **The first four classes.** Constructor, destructor and CreateNewInstance stand next to each other in Fable.exe in this order. All three PDBs have them in lib_3d_mesh_file_submesh.obj, and both PDBs that list the destructors flag them as written (compgen=0). They are ordinary functions of one file, so constructor and destructor stay strong; the compiler expands them in CreateNewInstance and in the deleting destructor, as retail's did. The shared headers declare both.
- **C3DAnimFileBoneMaskChunk.** Its destructor 0x00A9A7C0 is made by the compiler (compgen=1 in Ego_r and FableWin), and the PDBs have it in another object, lib_3d_anim_file.obj. The row stays a file of its own. It defined the constructor a second time; now a small helper in an unnamed namespace, which nothing calls and which is marked, makes the compiler write the destructor.
- **CMirroredTextureHighlightsChunk: 0x00A9D330 goes from strong to pick-any.** The class's own object, lib_mirrored_texture_highlights_chunk.obj, has nine functions of the class in all three PDBs. The destructor, the constructor, GetChunkDescription and the deleting destructor come from lib_3d_mesh_file.obj instead (FableWin and Ego_d). So they were inline in the header, and the shared header has constructor and destructor that way already. Fable.exe has the destructor's body inline in 0x00A9D360 and in 0x00A9BBE0, and the constructor's in 0x00AC4FE0. `obj_homes.py` prints OWN OBJECT ONLY for it, because the tool does not know which object is the class's own.

## 1. What changes

Two parts: (A) the shared chunk classes, 20 rows; (B) the class tables of the other chunk classes, 55 rows.

### A. The shared chunk classes

**Problem.** The chunk rows wrote the chunk classes out themselves, some as `..._Retail` twins, so the constructor of CChunkedFileChunk and the destructor of CChunkedFileSuperChunk each had two names. Seven rows also held a copy of that destructor that does nothing (5 bytes against 95). Eight rows wrote the virtual functions out with invented names (`v01`, `UnusedSlot01`), so the class tables they emit sent those slots to nothing or to the wrong function.

**Names closed: 6**: 0x00AA7590 CChunkedFileChunk(const char*) and 0x00AA8490 ~CChunkedFileSuperChunk. The others are 0x00A96A90 erase and 0x00A97040 _M_fill_insert of vector<C3DVertex2>, 0x00AA8400 CChunkedFileSuperChunk::RemoveAllSubChunks and 0x00AC27A0 C3DMeshPartitionElement::WriteToFile. The class tables 0x0129E474, 0x0129E4B8 and 0x0129E4F0 have one name each as well.

**Name that stays open.** 0x00AA75C0 ~CChunkedFileChunk: 0x00AA7370 has a class of its own with a non-virtual destructor.

**Rows (20).** 0x00AA84F0 0x00AA7710 0x00A98AB0 0x00A9A2E0 0x00A9A8C0 0x00A9C960 0x00A9CE20 0x00AA7590 0x00AA75C0 0x00AA76D0 0x00AA7850 0x00AA83B0 0x00AA8490 0x00AA8830 0x00AA9670 0x00AAE0B0 0x00AAE400 0x00ABC8E0 0x00ABFBB0 0x00AC4FE0

**Names of the rows' own functions.** SELF_SYMBOLS.tsv. The points to look at:

- 0x00AA83B0 is the private copy constructor CChunkedFileSuperChunk(const CChunkedFileSuperChunk&) of FableWin.pdb. It reads its argument at +4, the ChunkType of another chunk, and hands it to the base constructor. It landed as a constructor from a made-up SChunkInfo.
- 0x00AA7850 is CChunkedFileRawDataChunk::CreateNewInstance() const, slot 9 of the class's vftable 0x0129E4B8 (both PDBs).
- 0x00A9A2E0 and 0x00A9CE20 are the scalar deleting destructors of C3DAnimFileRootChunk and C3DMeshFileRootChunk (slot 0 of the class tables 0x0129DFF0 and 0x0129E090, both PDBs); HEAD had a member with a made-up name. They are thin rows now: the sources of 0x00A98AB0 and 0x00A9A8C0 (CreateNewInstance) store the table, so the compiler writes the function out there.
- 0x00A9C960 keeps its name. The destructor it calls is respelt, and its value type now derives from CChunkedFileSuperChunk of the shared header, in place of 0x30 bytes of padding. The unknown word at +0x2C is kept.

**Class tables.** 0x00A98AB0 0x00A9A8C0 0x00AA9670 0x00AAE0B0 0x00AAE400 0x00ABC8E0 0x00ABFBB0 and 0x00AC4FE0 now declare the virtual functions of both PDBs in retail's slot order; every slot of the tables they emit names the function that Fable.exe holds there (`vtpre.sh`, gate step 6).

**Headers.** engine/C3DMeshFileTrianglesChunk.h gets FABLE_RETAIL_C3DMESHFILETRIANGLESCHUNK_GETCHUNKINFO: the declaration of GetChunkInfo, slot 2 of the table 0x0129ED34 (0x00ABBE90, both PDBs). User: 0x00ABC860. engine/CChunkedFileSuperChunk.h gets FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK_REMOVEALLSUBCHUNKS: the declaration of RemoveAllSubChunks 0x00AA8400 (both PDBs). User: 0x00AA8490.

**Thin rows and flags.** 0x00AA7590, 0x00AA75C0, 0x00AA76D0, 0x00AA7850, 0x00AA84F0, 0x00AA8D50 and 0x00AA8D80 include the source of 0x00AA8830. At HEAD it defines 0x00AA7590, 0x00AA75C0, 0x00AA76D0 and 0x00AA84F0 strongly already. The first three are `inline` there now, as retail expands them in several callers, so each address has one body in one source. AddSubChunk stays an ordinary function. All seven take that owner's flags `/O2 /Oy /W3 /GS` (CATALOG_EDITS.tsv). Their own bodies have no array to guard and are the same with and without /GS; the owner's body needs it, because ReadFromFile has the array `char chunktype[5]` on its stack, and Fable.exe has the guard there (0x00AA8B9E).

**Home changes (HOME_CHANGE.tsv).** Four homes are neither template functions, members of a class template nor deleting destructors. They are inline functions of a shared header or unit, and Fable.exe has each inline at the places named (functions of Fable.exe; 0x00AA7850 and 0x00AA8D80 are thin rows here). These rows match retail that way, hold every function and address that the home refers to, and do not call it (`inline_places.py`).

| Home | Inline in |
|---|---|
| 0x00AA7590 CChunkedFileChunk(const char*) | 0x00AA8830, 0x00AA7850, 0x00AA83B0 |
| 0x00AA75C0 ~CChunkedFileChunk | 0x00AA8490, 0x00AA8D80 |
| 0x00AA76D0 CChunkedFileRawDataChunk(const char*) | 0x00AA8830, 0x00AA7850 |
| 0x00A9D330 ~CMirroredTextureHighlightsChunk | 0x00A9D360, 0x00A9BBE0 |

**0x00AA7710 ~CChunkedFileRawDataChunk becomes a thin row of 0x00AA8830 too.** At HEAD it is a source of its own that defines ~CChunkedFileChunk strongly, the name that 0x00AA75C0 takes here, and ~CChunkedFileRawDataChunk is defined strongly in both sources. Now one source holds each. The row's CompilerFlags change from none to `/O2 /Oy /W3 /GS`, the owner's. Its own 35 bytes are the same with and without /GS and equal retail; its test stays and passes.

**OPTION_S.tsv.** Besides the kit's own thin rows it has a line for each landed row outside the kit that only includes a kit row's source, so that the link check reads the two as one unit: 0x00AA9600 (of 0x00AA8360), 0x00AAB150 (of 0x00AA9B20), 0x00AAB6E0 (of 0x00AAAA10), 0x00ABE080 (of 0x00AB9A70), 0x00ABE0B0 (of 0x00AB9BB0), 0x00ABE0D0 (of 0x00AB9D50), 0x00AC1940 (of 0x00AC03B0), 0x00AC1E90 (of 0x00AC0AB0).

### B. The class tables of the other chunk classes

**Problem.** These rows store the class table of a chunk class or of its base, but wrote the virtual functions out with invented names, or left them out. VC7.1 writes the table beside the constructor, so each of these objects carried a table whose slots pointed to the wrong function or to a name nobody defines. A virtual call through such a table goes wrong.

**Cure.** Each class in these rows now declares its virtual functions as both PDBs give them, in the order of the slots in Fable.exe. The method and the texts come from research on the chunked file classes (RS3); every slot was read in Fable.exe. The row's own bytes and calls are unchanged.

**Order of overloads.** GetAsSuperChunk has a const and a non-const form. VC7.1 lays overloads out in reverse, and retail has the non-const one in slot 6, so it is declared first.

**Rows (55, with 0x00AA8D50 and 0x00AA8D80 as thin rows of 0x00AA8830; the unit's third new thin row, 0x00AA7850, is in the list of 20 above, so the two lists together are the 75 rows).** 0x00A999B0 0x00A9A7C0 0x00A9D330 0x00A9D360 0x00AA4530 0x00AA59C0 0x00AA5A60 0x00AA7250 0x00AA72A0 0x00AA8360 0x00AA8D50 0x00AA8D80 0x00AA9650 0x00AA9B20 0x00AA9DA0 0x00AAAA10 0x00AAE090 0x00AAE170 0x00AAE250 0x00AAE2A0 0x00AAF730 0x00AAF7A0 0x00AB0020 0x00AB00C0 0x00AB0700 0x00AB0730 0x00AB0B50 0x00AB9A70 0x00AB9BB0 0x00AB9BE0 0x00AB9D50 0x00AB9DA0 0x00ABC470 0x00ABC4A0 0x00ABC500 0x00ABC560 0x00ABC590 0x00ABC5F0 0x00ABC650 0x00ABC680 0x00ABC6E0 0x00ABC860 0x00ABC890 0x00ABD080 0x00ABD0D0 0x00ABECB0 0x00ABECF0 0x00ABEDD0 0x00ABEE50 0x00ABFB90 0x00AC02B0 0x00AC03B0 0x00AC0AB0 0x00AC66A0 0x00AC66E0

**Rows with more than a list of functions:**

- 0x00AA59C0 is C3DMeshFileXVertexDataChunk::CreateNewInstance() const, slot 9 of its table (both PDBs). HEAD had it on a factory class made up in the row.
- Slot 0, the deleting destructor. The compiler writes it out beside the table, and at HEAD many of these unused copies differed from the home. They are equal now. Two things were needed. First, the destructor is what retail has: a written empty one where retail stores the class table in it, an implicit one where it does not. Second, a helper in an anonymous namespace shows the compiler the destructor before it writes slot 0, so that it expands it there as retail does (scaffolding, marked): 0x00AA59C0 0x00AA5A60 0x00AAE170 0x00AAE250 0x00AB0020 0x00AB00C0 and 0x00AC4FE0.

**Left out.** 0x00AC5190 and 0x00AC56F0 need the name of 0x00AC61F0, and 0x00AA46B0, 0x00AA4710 and 0x00AA49F0 need that of 0x00AA49D0; other kits give these.

## 2. Copies, tests, checks

**Copies that differ from retail.** None in the kit's 75 objects (`pk_all.py`, every copy of a function that has a landed row). At HEAD the same objects held 35. Only one of them was used, _M_insert_overflow of the vector of sub-chunks in 0x00AA84F0 (home 0x00AA94E0).

**Outside copies.** step 6b of the pre-check read every landed object with one of the 48 symbols that this kit names anew or turns pick-any: 46 copies, all identical and pick-any. No landed object outside the kit has a copy that differs. Two copies stand beside a strong home, as at HEAD: ~C3DAnimFileSequenceChunk in 0x00A999B0 (home 0x00A55420) and ~C3DMeshFileConvexVolumeChunk in 0x00AAAA10 (home 0x00A9D3F0). Both copies are equal to their homes; the kit does not change the kind of these two homes.

**Helpers without a home (NOHOME_BOOK.tsv, 8 lines).** The deleting destructors in slot 0 of eight class tables. Each equals retail at its address: 0x00AAB110 0x00AAEE70 0x00AAEEB0 0x00AAEED0 0x00AAFFF0 0x00AB0A10 0x00ABEEB0 0x00AC1900. Those rows are landed under private names. They can take `??_G<class>@@UAEPAXI@Z`, as the note of each line gives it.

**Models that stay in a row.** All are at HEAD already.

| Models | Rows |
|---|---|
| C3DAnimFileRootChunk | 0x00A98AB0 0x00A999B0 |
| CChunkedFileChunk | 0x00A98AB0 0x00A999B0 0x00A9A7C0 0x00A9A8C0 0x00AA4530 0x00AA59C0 0x00AA5A60 0x00AA7250 0x00AA72A0 0x00AA8360 0x00AA9670 0x00AAE0B0 0x00AAE170 0x00AAE250 0x00AAE400 0x00AAF730 0x00AAF7A0 0x00AB0020 0x00AB00C0 0x00ABD080 0x00ABFBB0 0x00AC02B0 0x00AC03B0 |
| CChunkedFileSuperChunk | 0x00A98AB0 0x00A999B0 0x00A9A8C0 0x00AA5A60 0x00AA8360 0x00AA9670 0x00AAE0B0 0x00AAE170 0x00AAE250 0x00AAE400 0x00AAF730 0x00AAF7A0 0x00AB0020 0x00AB00C0 0x00ABD080 0x00ABFBB0 |
| SArray | 0x00A98AB0 0x00A9A8C0 0x00AA9670 0x00AAE0B0 0x00AAE400 0x00ABFBB0 |
| C3DAnimFileLoader, CChunkedFileLoader | 0x00A999B0 |
| C3DAnimFileBoneMaskChunk | 0x00A999B0 0x00A9A7C0 |
| CMatrix3x4 | 0x00A999B0 0x00AA59C0 0x00AA9B20 0x00AA9DA0 0x00AAAA10 0x00AB9BB0 0x00AB9BE0 0x00AB9D50 0x00AB9DA0 0x00ABD0D0 0x00AC0AB0 0x00AC66A0 0x00AC66E0 |
| CCharString | 0x00A999B0 0x00AA59C0 0x00AAE170 0x00AAE250 0x00AAF730 0x00AAF7A0 0x00AB0020 0x00AB00C0 0x00ABD080 |
| C3DAnimFileHelpersChunk | 0x00A999B0 0x00AAE090 0x00AAE0B0 |
| C3DAnimFileTimingEventChunk | 0x00A999B0 0x00AAE170 0x00AAE250 |
| C3DAnimFileMovementVectorChunk | 0x00A999B0 0x00AAE2A0 0x00AAE400 |
| C3DAnimFileSequenceChunk | 0x00A999B0 0x00AAF730 0x00AAF7A0 |
| C3DAnimFileObjectChunk | 0x00A999B0 0x00AB0020 0x00AB00C0 |
| _STLP_alloc_proxy, _Vector_base, allocator, vector | 0x00A999B0 |
| C3DMeshFileRootChunk | 0x00A9A8C0 |
| PairVal | 0x00A9C960 |
| CBaseClassNonCopyable | 0x00AA5A60 0x00AA7250 0x00AA72A0 0x00AA8360 |
| C3DAnimFileXAllocationSizeChunk | 0x00AA4530 |
| C3DMeshFileChunk, CDataInputStream | 0x00AA59C0 |
| CDataOutputStream | 0x00AA59C0 0x00AA9B20 0x00AA9DA0 0x00AAAA10 0x00AAE170 0x00AAE250 0x00AAF730 0x00AAF7A0 0x00AB0020 0x00AB00C0 0x00AB9D50 0x00AB9DA0 0x00ABD080 0x00ABD0D0 0x00AC0AB0 0x00AC66A0 0x00AC66E0 |
| C3DMeshFileXVertexDataChunk, CVertexCompressionParams | 0x00AA59C0 0x00AA7250 |
| C3DMeshFileXTriangleStripChunk | 0x00AA5A60 0x00AA72A0 |
| CCountedPointer | 0x00AA5A60 |
| C3DMeshFileHelpersChunk | 0x00AA9650 0x00AA9670 |
| C3DMeshFileHelperPointChunk | 0x00AA9B20 0x00AA9DA0 |
| C3DVector | 0x00AA9B20 0x00AA9DA0 0x00AB9BB0 |
| CChunkedFileChunkFactory | 0x00AA9B20 0x00AAAA10 0x00AB9D50 0x00AB9DA0 0x00AC0AB0 0x00AC66A0 |
| C3DMeshFileConvexVolumeChunk, C3DVector4 | 0x00AAAA10 |
| CArray | 0x00AAF730 0x00AB0020 0x00AB00C0 |
| C3DMeshFileTransformationChunk | 0x00AB9BB0 0x00AB9BE0 |
| C3DMeshFileBoneChunk | 0x00AB9D50 0x00AB9DA0 |
| C3DMeshFilePrimitiveChunk | 0x00ABD080 0x00ABD0D0 |
| C3DMeshFileMaterialListChunk | 0x00ABFB90 0x00ABFBB0 |
| C3DMeshFileMaterialExtChunk | 0x00AC02B0 0x00AC03B0 |
| C3DMeshFileMaterialChunk, CRGBColour | 0x00AC0AB0 |
| C3DMeshFileClothChunk | 0x00AC66A0 0x00AC66E0 |

**Class tables.** Every table that the 75 objects hold is right in every slot (`vtgate2.py`). At HEAD 73 of these objects had 351 wrong slots together; the other two rows, 0x00ABC6E0 and 0x00ABECF0, were added later and not counted.

**COMDAT selection.** Six rows change from strong to pick-any, the six homes in the table at the top. The other 69 keep their kind.

**Checks.**

- Each row was compiled at HEAD and with the kit. The row's own function is byte-equal in all 75, and the targets of its calls and data were compared with Fable.exe (`4c`, `4d` of the pre-check).
- Build: 75 rows proven, 0 lines left; the tracker moves are as predicted (12). Behaviour tests: 75 PASS (`logs/kit_tests.log`). No test file changes.
- The landed rows that include one of the changed headers, or the header changed by C_CHUNKEDFILE_2 (147 for engine/CChunkedFileSuperChunk.h, 30 for engine/C3DMeshFileTrianglesChunk.h) read the same text as before. Their preprocessed text is the same with the headers of HEAD and with the changed ones (`equiv_check.py`, 0 differences).
- For the build the catalog lines (eight rows take /GS) were one local commit, which was dropped afterwards. Pre-check and gate run on plain FullDecomp.
- Pre-check with LAND_PRE=1 (`logs/precheck.log`): passed. Full gate: `logs/land_check.log`.

## Landing

- Queue subject: land: the chunked file classes have right class tables and one name per function
- Body: 75 rows, built from B's hand-over. The rows that store the class table of a chunk class declare its virtual functions as both PDBs have them, in the slot order of Fable.exe, so a virtual call reaches the right function. The constructor of CChunkedFileChunk and the destructor of CChunkedFileSuperChunk have one name each. Six chunk classes are one unit each on their shared header, so constructor and destructor are defined once.
