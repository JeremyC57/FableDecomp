# C_CHUNKEDFILE_1: the chunked file classes have right class tables and one name per function

Account C kit (builder CB2): 86 rows, 2 shared headers, NAMES names. **Built from B's hand-over** (B_CHUNKEDFILE_1, 85 rows). Built with `respell_batch.py prep / build` (names in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at BASEHASH. It needs no other open kit.

**What differs from B's patch.** Every row was compiled and compared again on the newest text, and all checks in section 2 are new. Two rows have another text:

- 0x00AA84F0, CChunkedFileSuperChunk::AddSubChunk, was not in B's kit. It had a full text of its own, and 0x00AA8830 defines the same function as well: retail has it expanded twice there. Both definitions were strong. It includes 0x00AA8830 now and has no code of its own (69 bytes, equal to Fable.exe).
- 0x00AA8D50, the deleting destructor of CChunkedFileChunk. B's text built an object of a made-up derived class, because CChunkedFileChunk is abstract, and that class had a function table with no counterpart in Fable.exe. The object of 0x00AA8830 holds the function already, so the row includes that file now (36 bytes, equal to Fable.exe).

Homes that go from strong to pick-any: 0x00A9A2E0, 0x00A9CE20, 0x00AA7590, 0x00AA75C0, 0x00AA76D0, 0x00ABC7B0, 0x00ABC890. Landed objects outside the kit with a copy of them (OUTSIDE):

- 0x00A9A2E0 and 0x00A9CE20, the deleting destructors of the two root chunks: twelve rows of the loaders and savers (0x00A98E60 to 0x00A9D2A0), all equal (outdiff).
- 0x00AA7590 CChunkedFileChunk::CChunkedFileChunk(const char*): only 0x00AA8830.
- 0x00AA75C0 CChunkedFileChunk::~CChunkedFileChunk: only 0x00AA8830, equal to retail; 0x00AA7710 is a thin row of it now. The copies in 0x00ABC8E0 and 0x00AC4FE0 differed; both rows are in the kit and lose them.
- 0x00AA76D0 CChunkedFileRawDataChunk::CChunkedFileRawDataChunk(const char*): only 0x00AA8830.
- 0x00ABC7B0 and 0x00ABC890, the destructors of C3DMeshFileVerticesChunk and C3DMeshFileTrianglesChunk: none that differs (outdiff).

## 1. What changes

Three parts: (A) the shared chunk classes, 20 rows; (B) the class tables of the other chunk classes, 53 rows; (C) six functions of four mesh chunk classes that stood in made-up helper classes, and the rows whose class tables need them, 13 rows.

### A. The shared chunk classes

**Problem.** The chunk rows wrote the chunk classes out themselves, some as `..._Retail` twins, so the constructor of CChunkedFileChunk and the destructor of CChunkedFileSuperChunk each had two names. Seven rows also held a copy of that destructor that does nothing (5 bytes against 95). Eight rows wrote the virtual functions out with invented names (`v01`, `UnusedSlot01`), so the class tables they emit sent those slots to nothing or to the wrong function.

**Names closed: 6**: 0x00AA7590 CChunkedFileChunk(const char*) and 0x00AA8490 ~CChunkedFileSuperChunk. The others are 0x00A96A90 erase and 0x00A97040 _M_fill_insert of vector<C3DVertex2>, 0x00AA8400 CChunkedFileSuperChunk::RemoveAllSubChunks and 0x00AC27A0 C3DMeshPartitionElement::WriteToFile. The class tables 0x0129E474, 0x0129E4B8 and 0x0129E4F0 have one name each as well.

**Name that stays open.** 0x00AA75C0 ~CChunkedFileChunk: 0x00AA7370 has a class of its own with a non-virtual destructor.

**Rows (20).** 0x00AA84F0 0x00AA7710 0x00A98AB0 0x00A9A2E0 0x00A9A8C0 0x00A9C960 0x00A9CE20 0x00AA7590 0x00AA75C0 0x00AA76D0 0x00AA7850 0x00AA83B0 0x00AA8490 0x00AA8830 0x00AA9670 0x00AAE0B0 0x00AAE400 0x00ABC8E0 0x00ABFBB0 0x00AC4FE0

**Names of the rows' own functions.** SELF_SYMBOLS.tsv. The points to look at:

- 0x00AA83B0 is the private copy constructor CChunkedFileSuperChunk(const CChunkedFileSuperChunk&) of FableWin.pdb. It reads its argument at +4, the ChunkType of another chunk, and hands it to the base constructor. It landed as a constructor from a made-up SChunkInfo.
- 0x00AA7850 is CChunkedFileRawDataChunk::CreateNewInstance() const, slot 9 of the class's vftable 0x0129E4B8 (both PDBs).
- 0x00A9A2E0 and 0x00A9CE20 are the scalar deleting destructors of C3DAnimFileRootChunk and C3DMeshFileRootChunk (slot 0 of the class tables 0x0129DFF0 and 0x0129E090, both PDBs); HEAD had a member with a made-up name. They are thin rows now: the sources of 0x00A98AB0 and 0x00A9A8C0 (CreateNewInstance) store the table, so the compiler writes the function out there.
- 0x00A9C960 keeps its name; only the destructor it calls is respelt.

**Class tables.** 0x00A98AB0 0x00A9A8C0 0x00AA9670 0x00AAE0B0 0x00AAE400 0x00ABC8E0 0x00ABFBB0 and 0x00AC4FE0 now declare the virtual functions of both PDBs in retail's slot order; every slot of the tables they emit names the function that Fable.exe holds there (`vtpre.sh`, gate step 6). In 0x00ABC8E0 the row's vector model also frees its storage and the class has an empty written destructor, so the deleting destructor in slot 0 is equal to its home 0x00ABEE50.

**0x00AC4FE0** is in the kit for its copy of ~CChunkedFileChunk (11 bytes, calls ~CBaseClass; nothing refers to it). The home 0x00AA75C0 becomes pick-any here, so the copy goes: that class only declares the destructor. The row's own class has the empty written destructor, and a helper in an anonymous namespace makes the compiler expand it in the deleting destructor (scaffolding, marked), so slot 0 is equal to its home 0x00A9D360.

**Header.** CChunkedFileSuperChunk.h gets FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK_REMOVEALLSUBCHUNKS: the declaration of RemoveAllSubChunks 0x00AA8400 (both PDBs). User: 0x00AA8490.

**Thin rows and flags.** 0x00AA7590, 0x00AA75C0, 0x00AA76D0, 0x00AA84F0 and 0x00AA8D50 include the source of 0x00AA8830, which defines the first four bodies strongly at HEAD already. The first three are `inline` there now, as retail expands them in several callers, so each address has one body in one source. AddSubChunk stays an ordinary function. All five take that owner's flags `/O2 /Oy /W3 /GS` (CATALOG_EDITS.tsv). Their own bodies have no array to guard and are the same with and without /GS; the owner's body needs it.

**Home changes (HOME_CHANGE.tsv).** Five homes are neither template functions, members of a class template nor deleting destructors. They are inline functions of a shared header or unit, and Fable.exe has each inline at the places named. These rows match retail that way, hold every function and address that the home refers to, and do not call it (`inline_places.py`).

| Home | Inline in |
|---|---|
| 0x00AA7590 CChunkedFileChunk(const char*) | 0x00AA8830, 0x00AA7850, 0x00AA83B0 |
| 0x00AA75C0 ~CChunkedFileChunk | 0x00AA8490, 0x00AA8D80 |
| 0x00AA76D0 CChunkedFileRawDataChunk(const char*) | 0x00AA8830, 0x00AA7850 |
| 0x00ABC890 ~C3DMeshFileTrianglesChunk | 0x00ABEE50 |
| 0x00ABC7B0 ~C3DMeshFileVerticesChunk | 0x00ABEE10 |

**0x00AA7710 ~CChunkedFileRawDataChunk becomes a thin row of 0x00AA8830 too.** At HEAD it is a source of its own that defines ~CChunkedFileChunk strongly, the name that 0x00AA75C0 takes here, and ~CChunkedFileRawDataChunk is defined strongly in both sources. Now one source holds each. The row's CompilerFlags change from none to `/O2 /Oy /W3 /GS`, the owner's. Its own 35 bytes are the same with and without /GS and equal retail; its test stays and passes.

**OPTION_S.tsv.** Besides the kit's own thin rows it has a line for each landed row outside the kit that only includes a kit row's source, so that the link check reads the two as one unit: 0x00AA9600 (of 0x00AA8360), 0x00AAB150 (of 0x00AA9B20), 0x00AAB6E0 (of 0x00AAAA10), 0x00ABE080 (of 0x00AB9A70), 0x00ABE0B0 (of 0x00AB9BB0), 0x00ABE0D0 (of 0x00AB9D50), 0x00AC1940 (of 0x00AC03B0), 0x00AC1E90 (of 0x00AC0AB0).

### B. The class tables of the other chunk classes

**Problem.** These rows store the class table of a chunk class or of its base, but wrote the virtual functions out with invented names, or left them out. VC7.1 writes the table beside the constructor, so each of these objects carried a table whose slots pointed to the wrong function or to a name nobody defines. A virtual call through such a table goes wrong.

**Cure.** Each class in these rows now declares its virtual functions as both PDBs give them, in the order of the slots in Fable.exe. The method and the texts come from research on the chunked file classes (RS3); every slot was read in Fable.exe. The row's own bytes and calls are unchanged.

**Order of overloads.** GetAsSuperChunk has a const and a non-const form. VC7.1 lays overloads out in reverse, and retail has the non-const one in slot 6, so it is declared first.

**Rows (53, with 0x00AA8D50 as a thin row).** 0x00A999B0 0x00A9A7C0 0x00A9D330 0x00A9D360 0x00AA4530 0x00AA59C0 0x00AA5A60 0x00AA7250 0x00AA72A0 0x00AA8360 0x00AA8D50 0x00AA8D80 0x00AA9650 0x00AA9B20 0x00AA9DA0 0x00AAAA10 0x00AAE090 0x00AAE170 0x00AAE250 0x00AAE2A0 0x00AAF730 0x00AAF7A0 0x00AB0020 0x00AB00C0 0x00AB0700 0x00AB0730 0x00AB0B50 0x00AB9A70 0x00AB9BB0 0x00AB9BE0 0x00AB9D50 0x00AB9DA0 0x00ABC470 0x00ABC4A0 0x00ABC500 0x00ABC560 0x00ABC590 0x00ABC5F0 0x00ABC650 0x00ABC680 0x00ABC860 0x00ABC890 0x00ABD080 0x00ABD0D0 0x00ABECB0 0x00ABEDD0 0x00ABEE50 0x00ABFB90 0x00AC02B0 0x00AC03B0 0x00AC0AB0 0x00AC66A0 0x00AC66E0

**Rows with more than a list of functions:**

- 0x00AA59C0 is C3DMeshFileXVertexDataChunk::CreateNewInstance() const, slot 9 of its table (both PDBs). HEAD had it on a factory class made up in the row.
- Slot 0, the deleting destructor. The compiler writes it out beside the table, and at HEAD many of these unused copies differed from the home. They are equal now. Two things were needed. First, the destructor is what retail has: an empty written one where retail stores the class table in it (0x00ABC470 0x00ABC500 0x00ABC560 0x00ABC5F0 0x00ABC650 0x00ABC860, and ~CChunkedFileChunk in 0x00AA8360), an implicit one where it does not. Second, a helper in an anonymous namespace shows the compiler the destructor before it writes slot 0, so that it expands it there as retail does (scaffolding, marked): 0x00AA59C0 0x00AA5A60 0x00AAE170 0x00AAE250 0x00AB0020 0x00AB00C0 and the first six above.
- 0x00ABC860: its model of the vector had no destructor. It uses engine/CArray.h now.
- 0x00ABC890, the destructor of C3DMeshFileTrianglesChunk, is an inline member now, with an emit helper in an anonymous namespace (scaffolding, marked): the constructor 0x00ABC860 emits it as a pick-any copy, so its home must be pick-any too. 0x00ABEE50, the deleting destructor, includes this source; at HEAD it held a second strong definition of the destructor and a constructor that differed from its home.

### C. Functions out of made-up helper classes

**Problem.** The constructors and factories of four mesh chunk classes store class tables, but some of the functions in these tables were landed in helper classes made up in their rows (`..._Methods`, `...Factory`). So a true table was not possible.

**Cure.** Six of these functions get the names that both PDBs give them, as members of their own class. The rows that store the tables then declare the classes as the PDBs have them, in the slot order of Fable.exe.

| Home | Name now | Class table, slot |
|---|---|---|
| 0x00ABEC70 | C3DMeshFileVerticesChunk::GetChunkDescription() const | 0x0129ECF8, 1 |
| 0x00ABD150 | C3DMeshFileVerticesChunk::ReadFromFile | 0x0129ECF8, 7 |
| 0x00AA6A60 | C3DMeshFileXUVTangentChunk::ReadFromFile | 0x0129E3C0, 7 |
| 0x00AAA0C0 | C3DMeshFileDummyObjectChunk::CreateNewInstance() const | 0x0129E5F4, 9 |
| 0x00AC2970 | C3DMeshFilePartitionChunk::ReadFromFile | 0x0129EF4C, 7 |
| 0x00AC2920 | C3DMeshFilePartitionChunk::WriteToFile const | 0x0129EF4C, 8 |

0x00ABC800, 0x00AA5B30 and 0x00AC29C0 are CreateNewInstance() const of their classes, slot 9 of the same tables. 0x00AA5B30 and 0x00AC29C0 stood on factory classes at HEAD.

**Rows (13).** 0x00AA5B30 0x00AA6A60 0x00AA9E10 0x00AAA0C0 0x00ABC780 0x00ABC7B0 0x00ABC800 0x00ABD150 0x00ABEC70 0x00ABEE10 0x00AC2920 0x00AC2970 0x00AC29C0

**Header.** engine/C3DMeshFilePartitionChunk.h: FABLE_RETAIL_C3DMESHFILEPARTITIONCHUNK declares the real class (PDB members, virtual functions in slot order). Users: 0x00AC2920, 0x00AC2970, 0x00AC29C0. Without the switch the text is as at HEAD.

**Rows with more than a name:**

- 0x00ABD150 and 0x00AA6A60 read through CDataInputStream of the shared header and resize a real vector, as retail does. In 0x00ABD150 the vector's erase 0x00A96A90 and _M_fill_insert 0x00A97040 are declared `extern template`, so the object calls them and holds no copies.
- 0x00ABC7B0, the destructor of C3DMeshFileVerticesChunk, is an inline member now, with an emit helper in an anonymous namespace (scaffolding, marked). The constructor and the factory emit it as a pick-any copy, so its home must be pick-any too. 0x00ABEE10, the deleting destructor, includes this source; at HEAD it had a second strong definition of the destructor and a constructor that differed from 0x00ABC780.
- 0x00AC2970 creates a C3DMeshPartitionElement and gives it to CCountedPointer::Reset 0x00AC38A0.

**Left out.** 0x00AC5190 and 0x00AC56F0 need the name of 0x00AC61F0, and 0x00AA46B0, 0x00AA4710 and 0x00AA49F0 need that of 0x00AA49D0; other kits give these. 0x00ABECF0 stays as at HEAD: no form with the true table has given retail's bytes yet.

## 2. Copies, tests, checks

**Copies that differ from retail and stay.** HEADNEQ

**Outside copies.** OUTSIDE2

**Two definitions of one constructor or destructor, as at HEAD.** 21 constructors and destructors of the chunk classes are ordinary functions in their own row and pick-any copies in a neighbour that creates or destroys the class. The bytes are equal, and HEAD has the same 21. Step 6b counts them as debt of HEAD. A later kit can make one unit of each pair.

**A second strong definition goes.** At HEAD 0x00ABEC70 defined CCharString::CCharString(const char*, long) itself, a stand-in, beside the strong home 0x0099EBF0. It is gone. Copies of this constructor in 0x0099F690, 0x0099F9B0, 0x004FE630, 0x005ACEDA and 0x00B05A90 are not changed by this kit.

**Helpers without a home (NOHOME_BOOK.tsv, 10 lines).** The deleting destructors in slot 0 of ten class tables. Each equals retail at its address: 0x00AA7370 0x00AAB110 0x00AAEE70 0x00AAEEB0 0x00AAEED0 0x00AAFFF0 0x00AB0A10 0x00ABEEB0 0x00AC1900 0x00AC3960. Those rows are landed under private names. They can take `??_G<class>@@UAEPAXI@Z`, as the note of each line gives it.

**Models that stay in a row.** All are at HEAD already.

| Models | Rows |
|---|---|
| C3DAnimFileRootChunk | 0x00A98AB0 0x00A999B0 |
| CChunkedFileChunk | 0x00A98AB0 0x00A999B0 0x00A9A7C0 0x00A9A8C0 0x00A9D330 0x00A9D360 0x00AA4530 0x00AA59C0 0x00AA5A60 0x00AA5B30 0x00AA7250 0x00AA72A0 0x00AA8360 0x00AA8D80 0x00AA9670 0x00AAE0B0 0x00AAE170 0x00AAE250 0x00AAE400 0x00AAF730 0x00AAF7A0 0x00AB0020 0x00AB00C0 0x00AB0700 0x00AB0730 0x00ABC470 0x00ABC4A0 0x00ABC500 0x00ABC560 0x00ABC590 0x00ABC5F0 0x00ABC680 0x00ABC780 0x00ABC7B0 0x00ABC800 0x00ABC860 0x00ABC890 0x00ABC8E0 0x00ABD080 0x00ABECB0 0x00ABEDD0 0x00ABFBB0 0x00AC02B0 0x00AC03B0 0x00AC4FE0 |
| CChunkedFileSuperChunk | 0x00A98AB0 0x00A999B0 0x00A9A8C0 0x00AA5A60 0x00AA8360 0x00AA9670 0x00AAE0B0 0x00AAE170 0x00AAE250 0x00AAE400 0x00AAF730 0x00AAF7A0 0x00AB0020 0x00AB00C0 0x00ABC680 0x00ABC860 0x00ABC890 0x00ABC8E0 0x00ABD080 0x00ABEDD0 0x00ABFBB0 0x00AC4FE0 |
| SArray | 0x00A98AB0 0x00A9A8C0 0x00AA9670 0x00AAE0B0 0x00AAE400 0x00ABFBB0 |
| C3DAnimFileLoader, CChunkedFileLoader | 0x00A999B0 |
| C3DAnimFileBoneMaskChunk | 0x00A999B0 0x00A9A7C0 0x00AB0700 0x00AB0730 |
| CMatrix3x4 | 0x00A999B0 0x00AA59C0 0x00AA5B30 0x00AA9B20 0x00AA9DA0 0x00AA9E10 0x00AAA0C0 0x00AAAA10 0x00AB9BB0 0x00AB9BE0 0x00AB9D50 0x00AB9DA0 0x00ABC650 0x00ABD0D0 0x00AC0AB0 0x00AC66A0 0x00AC66E0 |
| CCharString | 0x00A999B0 0x00AA59C0 0x00AA5B30 0x00AAE170 0x00AAE250 0x00AAF730 0x00AAF7A0 0x00AB0020 0x00AB00C0 0x00ABD080 |
| C3DAnimFileHelpersChunk | 0x00A999B0 0x00AAE090 0x00AAE0B0 |
| C3DAnimFileTimingEventChunk | 0x00A999B0 0x00AAE170 0x00AAE250 |
| C3DAnimFileMovementVectorChunk | 0x00A999B0 0x00AAE2A0 0x00AAE400 |
| C3DAnimFileSequenceChunk | 0x00A999B0 0x00AAF730 0x00AAF7A0 |
| C3DAnimFileObjectChunk | 0x00A999B0 0x00AB0020 0x00AB00C0 |
| _STLP_alloc_proxy, _Vector_base, allocator, vector | 0x00A999B0 0x00ABC8E0 |
| C3DMeshFileRootChunk | 0x00A9A8C0 |
| PairVal | 0x00A9C960 |
| CMirroredTextureHighlightsChunk | 0x00A9D330 0x00A9D360 0x00AC4FE0 |
| CBaseClassNonCopyable | 0x00A9D360 0x00AA5A60 0x00AA7250 0x00AA72A0 0x00AA8360 0x00AA8D80 0x00ABC4A0 0x00ABC590 0x00ABC680 0x00ABC7B0 0x00ABC890 0x00ABC8E0 0x00ABECB0 0x00ABEDD0 0x00AC4FE0 |
| C3DAnimFileXAllocationSizeChunk | 0x00AA4530 |
| C3DMeshFileChunk, CDataInputStream | 0x00AA59C0 0x00AA5B30 |
| CDataOutputStream | 0x00AA59C0 0x00AA5B30 0x00AA9B20 0x00AA9DA0 0x00AA9E10 0x00AAA0C0 0x00AAAA10 0x00AAE170 0x00AAE250 0x00AAF730 0x00AAF7A0 0x00AB0020 0x00AB00C0 0x00AB9D50 0x00AB9DA0 0x00ABC650 0x00ABD080 0x00ABD0D0 0x00AC0AB0 0x00AC66A0 0x00AC66E0 |
| C3DMeshFileXVertexDataChunk, CVertexCompressionParams | 0x00AA59C0 0x00AA7250 |
| C3DMeshFileXTriangleStripChunk | 0x00AA5A60 0x00AA72A0 |
| CCountedPointer | 0x00AA5A60 0x00ABC8E0 0x00AC4FE0 |
| C3DMeshFileXUVTangentChunk | 0x00AA5B30 |
| CChunkedFileRawDataChunk | 0x00AA8D80 |
| C3DMeshFileHelpersChunk | 0x00AA9650 0x00AA9670 |
| C3DMeshFileHelperPointChunk | 0x00AA9B20 0x00AA9DA0 0x00AA9E10 0x00AAA0C0 |
| C3DVector | 0x00AA9B20 0x00AA9DA0 0x00AA9E10 0x00AB9BB0 |
| CChunkedFileChunkFactory | 0x00AA9B20 0x00AA9E10 0x00AAA0C0 0x00AAAA10 0x00AB9D50 0x00AB9DA0 0x00ABC650 0x00AC0AB0 0x00AC66A0 |
| C3DMeshFileDummyObjectChunk | 0x00AA9E10 0x00AAA0C0 |
| C3DMeshFileConvexVolumeChunk, C3DVector4 | 0x00AAAA10 |
| CArray | 0x00AAF730 0x00AB0020 0x00AB00C0 0x00ABC8E0 |
| C3DMeshFileTransformationChunk | 0x00AB9BB0 0x00AB9BE0 |
| C3DMeshFileBoneChunk | 0x00AB9D50 0x00AB9DA0 |
| C3DMeshFileSmoothingGroupsChunk | 0x00ABC470 0x00ABC4A0 0x00ABC500 0x00ABECB0 |
| C3DMeshFileUniqueVerticesChunk | 0x00ABC560 0x00ABC590 0x00ABC5F0 |
| C3DMeshFileGroupChunk, C3DVertexBlend2 | 0x00ABC650 0x00ABC680 0x00ABEDD0 |
| C3DMeshFileVerticesChunk | 0x00ABC780 0x00ABC7B0 0x00ABC800 |
| C3DMeshFileTrianglesChunk | 0x00ABC860 0x00ABC890 0x00ABC8E0 |
| C3DMeshFilePrimitiveChunk | 0x00ABD080 0x00ABD0D0 |
| C3DMeshFileMaterialListChunk | 0x00ABFB90 0x00ABFBB0 |
| C3DMeshFileMaterialExtChunk | 0x00AC02B0 0x00AC03B0 |
| C3DMeshFileMaterialChunk, CRGBColour | 0x00AC0AB0 |
| C3DMeshPartitionElement | 0x00AC2920 0x00AC2970 |
| C3DMeshFileClothChunk | 0x00AC66A0 0x00AC66E0 |

**Class tables.** VTAB

**COMDAT selection.** SELECTION

**Checks.**

- Each row was compiled at HEAD and with the kit. The row's own function is byte-equal in all 86, and the targets of its calls and data were compared with Fable.exe (`4c`, `4d` of the pre-check).
- Build: BUILT. Behaviour tests: 86 PASS (`logs/kit_tests.log`). 0x00ABEC70 has a new test on the real class; all others stay.
- INCLUDERS
- For the build the catalog lines (six rows take /GS) were one local commit, which was dropped afterwards. Pre-check and gate run on plain FullDecomp.
- Pre-check with LAND_PRE=1 (`logs/precheck.log`): passed. Full gate: `logs/land_check.log`.

## Landing

- Queue subject: land: the chunked file classes have right class tables and one name per function
- Body: 86 rows, built from B's hand-over. The rows that store the class table of a chunk class declare its virtual functions as both PDBs have them, in the slot order of Fable.exe, so a virtual call reaches the right function. The constructor of CChunkedFileChunk and the destructor of CChunkedFileSuperChunk have one name each. Six functions that stood in made-up helper classes are members of their own classes.
