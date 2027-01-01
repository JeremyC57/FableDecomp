# C_USED_2: copied containers, counted pointers and beams that did something else than Fable.exe

51 rows, all proven by the builder on dcf483594c. They are of three kinds:

- **42 rows with a fault.** Every one held at least one wrong copy of a library or class function that its own code calls, directly or through others. In 36 rows the copy is now equal to its home in bytes and call targets. In 6 rows it is gone, and the row calls the home as Fable.exe does.
- **Eight rows where I found no fault in the copy of 0x00433530:** 0x004B2B70, 0x0057E2F1, 0x00606300, 0x00775C60, 0x007CB8B0, 0x008A8F20, 0x00A8B990 and 0x00E247F0. Their copy of 0x00433530 had another form than the home, and step 6b asked for them (section "Eight rows that 6b asked for").
- **One thin row:** 0x009E3560 includes the file of 0x009E2E30 and changes with it.

Every own function keeps its bytes and call targets. No shared header changes, no name changes, no new function, no asm, no volatile. Three rows get the compiler flag /Gr (section "/Gr").

**Correction first.** I told you that 0x00507650 calls 0x0051CF10 and 0x0051D0A0. It refers only to 0x0051D0A0; the declaration of 0x0051CF10 was not needed and is out. Both homes are landed rows, and both compile equal to Fable.exe.

**What the reviewer should read first**

- One used copy in the 42 rows still differs from its home: 0x0042ABCA in 0x00545B10. It does the same thing (section "Seven copies that still differ"). In the eight added rows there are nine more, all as at the head (section "Eight rows that 6b asked for").
- The element copy of CCharString with FABLE_FORCEINLINE in the text of 0x00606300. It is hand-written there, as in the landed row 0x0047FE83.
- The three /Gr lines in CATALOG_EDITS.tsv.

## The faults

These copies are not the rows' own functions. The rows' code calls them, so our program would do the wrong thing wherever the link takes the copy.

| Fault at the head | Rows (home of the copy) |
|---|---|
| A `CIntelligentPointer` is copied as raw bytes. The thing does not count the pointer, and frees its control block while the pointer is in use | 0x0065574C (0x004AA030), 0x0074D3E0 (0x0074CFE0), 0x0076A990 (0x007698C0), 0x00783F00 (0x00783DD0), 0x00788F17 and 0x00788F42 (0x00788D88), 0x0080E4E0 (0x00788F76) |
| A copied object shares the blocks of the original: two owners free one block | 0x0051A9D0, 0x0051AB90 and 0x00507650 (0x00519B80, `CRegion::operator=`), 0x0051B420 and 0x0051BA50 (0x0051A900, copy constructor of `CRegion`), 0x006CA850 (0x006CB200), 0x006DCCC0 (0x006DBD20, 0x006DBDC0), 0x007DB2E0 (0x007DC650), 0x00AD85D0 (0x00AD7050) |
| The growth of a vector takes no new block and writes past the end, or only moves the end | 0x0044A3B0 and 0x008ED3B0 (0x00433530), 0x004CD400 (0x004CCCE0), 0x00743E60 (0x00743270), 0x008ADF90 (0x008AD5F0), 0x008F71A0 (0x008F7390), 0x00947110 (0x00436AC0), 0x00A43FF0 (0x00A43F20) |
| The growth calls a made-up function that exists nowhere | 0x005FDAD0 (0x00412330), 0x00666B50, 0x007714B0, 0x0077A350, 0x00F37030 and 0x00F372B0 (0x00440990), 0x007B7140 (0x007B6EF0) |
| The growth never frees the old block | 0x008F4990 (0x0066C3F0) |
| `insert_unique` with a place counts the size up and puts in no node | 0x004C5890 (0x004C4D50), 0x00802190 (0x00801EC0) |
| The copying of a list calls a made-up function, or copies nothing | 0x00545B10 (0x0042B4C3), 0x00A85050 (0x005152C0) |
| The insertion of a range only appends at the end, without growth | 0x009B5DB0 (0x009B3630), 0x009B6E00 (0x009B4240). The rows' own call is right as it was; for any other caller of the copy it is wrong |
| `delete` without the class in view: the memory is freed, the destructor does not run | 0x00506D40 (0x0051CCD0, the connection nodes of a region graph), 0x009E2E30 (0x009B0E90, 0x009E2960, 0x009E2970, font banks and symbol maps) |
| The destructor of a lightning beam does not kill the living beam thing, which stays in the world | 0x007A4210 (0x007A0770) |
| Layers are destroyed through a name that exists nowhere; the lines of their blockages are not freed | 0x0051D630 (0x00519EF0) |

- **Gone, the row calls the home now:** 0x0051A9D0 and 0x0051AB90 call 0x00519B80, 0x0051B420 and 0x0051BA50 call 0x0051A900, 0x007A4210 calls 0x007A0770, 0x00507650 calls 0x0051D0A0.
- **How the rows were cured:** the local stand-ins are replaced by the shared headers (stlport/fable_containers.h, fable_map.h, engine/CIntelligentPointer.h, CCountedPointer.h, CRegion.h and others) with switches that exist already, by STLport's text in rows that hold their own small model, or by a declaration. logs/model.txt has one line per row (the thin row aside). 31 rows start from the drafts of account C (28 December), which I merged into today's files.
- **Nothing made up is left:** no row's own code reaches a function whose name stands nowhere in our tables (`CRetailVector_long_InsertGrow` and the like are gone).
- **The comments** of seven sources described the stand-ins. They say now what stands there. The `// Flags:` line of 0x0051AB90 said `/Gr` while the catalog has no flag for it; it says `none` now.

## /Gr

CATALOG_EDITS.tsv adds `/O2 /Oy /W3 /Gr` to 0x0051D630, 0x008ADF90 and 0x00A43FF0; their `// Flags:` lines say the same. The flag makes free functions without a written convention `__fastcall`.

- Fable.exe has the free functions of these three units as `__fastcall`. Each one that an object calls is equal to its home with it: 10 in 0x0051D630, 7 in 0x00A43FF0, 2 in 0x008ADF90. They take their first two arguments in ecx and edx at the addresses named in logs/calling_convention.txt.
- No called name turns from YA into YI. logs/calling_convention.txt lists each free function before and after: a called one was YI before as well, or was not in the object. The names that do turn belong to small functions that are expanded everywhere; nothing calls them.
- Without the flag the own function or the copies differ. The functions come from the shared STLport header, so the convention cannot be written at a declaration in the row.

## Eight rows that 6b asked for

0x0044A3B0 held `vector<CCharString>::_M_insert_overflow` (home 0x00433530) as a strong definition. It comes from the shared header now and is pick-any, as at the home. So step 6b compares it with every other copy, and stopped on these eight, which differ from the home at the head already.

- **Before:** the same work in another form. In seven rows the second copying of a region is called instead of expanded. In 0x0057E2F1, a unit for size, all helpers are called. Same order: new block, elements before the place, the new ones, the rest, old elements destroyed, old block freed. Side by side in logs/eight_other_rows.txt.
- **Now:** equal to the home. Five rows get the switch FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE. 0x0057E2F1 and 0x00A8B990 include stlport/fable_vector_ccharstring_grow_speed.h, 0x00A8B990 also with FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26. Switches and header exist already.
- **0x00606300** grows a `vector<CWideString>` as well (0x00412330), and Fable.exe calls the element copy there while it expands it at 0x00433530. So the row gets FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26 and the element copy of CCharString with FABLE_FORCEINLINE in its own text, the same lines as in the landed row 0x0047FE83. Both growth functions are equal to their homes with it. The shared header with the same lines changes the row's own function, so it is not used there.
- **0x0057E2F1** gets three more copies equal to their homes with it: 0x004133A0, 0x00433040 and 0x0044BFF0. They did the same work before too.
- **Another way was tried first:** with the function only declared in 0x0044A3B0, its own function differs from Fable.exe.
- **Tests:** these eight keep their tests, since nothing changes in what the copies do.
- **Nine used copies of other functions still differ there,** with the same bytes as at the head. I read all nine beside Fable.exe (logs/nine_used_copies.txt); each does the same work:
  - 0x0057E2F1: growth of `vector<long>` 0x00440990 and of `vector<float>` 0x004408A0 (new size, copying with memmove, new elements, rest, old block freed if there is one; the first has the helpers in place, the second calls them), `push_back` 0x00485FF3 and 0x00568850 (the first without the test for a null end, which can only be null when the vector has no room and grows), and the step to the next tree node 0x004292C0.
  - 0x00606300: growth of `vector<unsigned long>` 0x00464ACE, speed code where the home is size code.
  - 0x00775C60: `operator[]` of the shop item map 0x00778280 calls the constructor of CShopItem where Fable.exe expands it.
  - 0x00A8B990: constructors of `vector<CCharString>` 0x0057FCDD and `vector<bool>` 0x00451583, with the base constructor and the filling in place where Fable.exe calls them.

## Seven copies that still differ

All seven have the same bytes in the objects of the head. Side by side in logs/seven_other_copies.txt.

- **0x0042ABCA in 0x00545B10, used:** the destructor of `_List_base<CComponent*>`. Fable.exe calls `clear` 0x0042A18F and then frees the head if it is not null. The copy has the text of `clear` in place: it walks from the first node to the head, frees each node, links the head to itself, then frees the head if it is not null. Same calls of `free` in the same order, same memory at the end. Not a fault. The new test runs it on the empty list of each deletion.
- **0x0050D2C0 in 0x00506D40, unused,** and **0x009E29C0 in 0x009E2E30, unused:** `CCountedPointer::ReleaseData`. The two words of the pointer are set to 0 in the other order, as the last thing before the return.
- **0x005BBBCE in 0x006CA850, unused:** the deleting destructor of `CEngineTextureMorph`. Same test and same two calls of `free` and `operator delete`; the stack is cleaned with `add esp,4` where Fable.exe has `pop ecx`.
- **0x00485033 and 0x0048550C in 0x007B7140, unused:** `CDefPointer::Release` and destructor. The pointer is set to 0 with `mov` where Fable.exe has `and`.
- **0x00A01B50 in 0x00947110, unused:** `CIntelligentPointer<CThing>::GetPItem` is a jump to the base's `GetPItem`, which is the function at this address. It belongs to the GetPItem wave, which the owner has put off.

## Tests

The tests of the 42 rows with a fault are new, and each runs the row's own object. The old ones passed before and after the cure, because none of them reached the copies.

- **Counted pointers:** things count their pointers. The tests check the count after each copy and after each destruction, in both orders.
- **Shared blocks:** the source is changed and destroyed after the copy, and the copy has to stay as it was. Every block is freed exactly once.
- **Growth:** filling through the own function past the room, then the growing function called by itself in the object at every place, with 0 to 4 new elements, with room and without, and with a value that stands in the old block. Checked: the size of the new block, the old block freed once, every element, no write behind the end.
- **No memory:** where Fable.exe survives a refused request (vectors whose elements are made with a constructor, an empty vector growing by one), the tests refuse it and check that nothing is written to address 0. Vectors of plain numbers and pointers, and tree nodes, crash in Fable.exe in that case, so there is no such test for them.
- **Beams:** 0x007A4210 calls its destructor for a living beam thing (killed), a dead one and none (left alone). `~CLightningBeam` itself is the landed row 0x007A0770; here a stand-in with the same rule takes its place, and the test shows that the deleter calls it once and frees the beam.
- **Deleters:** 0x00506D40 and 0x009E2E30 run the deleters that they put into the count blocks.

**They reject the faults.** All 42 new tests fail with the objects of the head (logs/tests_on_todays_objects.txt): 22 by a failed check, 10 by an access fault. In 10 rows the head's object calls a body under a made-up or other name that it leaves open, and the test stops there. Those ten, and 13 others, also fail with 58 wrong variants of the cured code (logs/variants.txt): old block not freed, room grown by n only, rest behind the place lost, too many new elements, nodes put at the end, a count that starts at two.

## Checks

| Check | Result |
|---|---|
| builder | 51 rows proven, 0 renames, 0 name moves, 0 lines left |
| strict leaf and headers | 51 rows, all pass (52 / 52 lines: the thin row is read twice) |
| tests | 51 rows, 0 not PASS |
| 3d, landed rows that still use a deleted name | rc 0, 0 orphans |
| 5, copies (pkgate) | PASS |
| 6, class tables | 12 objects, 0 bad, 0 refused |
| 6b, strong definitions, with the kit's texts in the tree | 457 self hits, 0 clashes, 9 from HEAD |
| 6b, new pick-any function 0x00433530 | 45 objects define it, 45 identical |
| 7b, owner link | 0 gained; double definition lines (LNK2005 and LNK1169): 8 (HEAD 17) |
| 4c, call targets | 803 references, 0 bad, 0 bad values, 0 names without home or binding, 0 rows not read, 1 stand-in |
| pre-check | KIT_C_USED_2_PRECHECK_PASS, no name moves |

- **The builder ran five times.** Run 1 refused the changed catalog. Run 2 left out 0x0051AB90 for its `// Flags:` line. Run 3 had 43 rows; 6b stopped it on the eight rows above. Run 4 had all 51; step 5 stopped it on 0x00606300, where the first cure also changed the copy of 0x00412330 and left it unequal. Run 5 is this kit.

- The strict run, 3d, 6b and the builder ran with the three /Gr lines in the tree's catalog. The builder refuses a changed catalog, so I hid that one file from `git status` while it ran, as mk_cx1.sh and the earlier kits with catalog lines do. The gate applies the same lines at step 1b.
- The nine clashes from HEAD are in rows of this kit and are as they were. Six are equal to their homes and only defined twice: 0x0057A5DD in 0x0057E2F1; 0x00777790, 0x00777860 and 0x00777BA0 in 0x00775C60; 0x00A892E0 and 0x00A8B6C0 in 0x00A8B990. Two differ and do the same work: 0x00778280 in 0x00775C60 (on the list of C_STRONG_1) and 0x00440990 in 0x0057E2F1 (C_STRONG_2). The ninth, 0x00769040 in 0x0076A990, is a pick-any copy against a strong home; my lists of strong doubles do not have this kind yet.
- No row of C_ONE_LEFT3 (33abffbdde) or C_CARRAY_1 is in the list. C_CARRAY_1 has claimed engine/CArray.h, which 0x009B5DB0 and 0x009B6E00 read.

- logs/edits.patch has the 50 changed sources. The 42 new tests are in stage/ only, because the patch with them is larger than a log may be.

## Not checked

- Sixteen unused copies in the eight added rows also differ from their homes, with the same bytes as at the head. I did not read them.
- The kit is built and checked at dcf483594c. C_CARRAY_1 landed after that and changed engine/CArray.h; no file of this kit changed with it. At 4a1d1e71fc I compiled 50 of the 51 rows again (all but the thin one): all functions equal to the kit's objects. Strict, tests and pre-check did not run there.
- No link of the whole program: 7b links the 51 objects.
- The trees in the tests of 0x004C5890 and 0x00802190 grow through a stand-in of `_Rebalance` that only colours. The order of the keys and the links are checked, the balance is not.
- Copies that the builder lists as unused and equal to the head were compared with their homes by machine only; I read the seven above.

## Landing

- Queue subject: `land: copied regions and pointers own their memory, and growing lists really grow`
- Body: `Copies of library functions in 42 rows did something else than Fable.exe (nine more rows change with them): vectors that wrote past their end, copies that shared one block, counted pointers that nobody counted, deleters that skipped the destructor, and a lightning beam that stayed in the world. They are the functions of Fable.exe now, or the row calls them there. Three rows are compiled with /Gr, as their units were. No own function changes a byte.`
