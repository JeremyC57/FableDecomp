# B_REVERB_4: the tests of the reverb rows compile the rows' own sources

Account B kit (B7), after B_REVERB_1 to B_REVERB_3A. Built with `respell_batch.py prep / build --headers`; tests only, no row source, header or table changes.
Built at __BASE__. Gated at __GATED__.

**Problem.** The tests of these 55 rows held their own copy of the function and of its classes, under names that are gone (CReverbFilterTap, CDspGain, CReverbDiffuserStage, CVtable_012bf0c8, CVtable_012b9584, CLandscapeBackgroundPatch and others). They tested the copy, not the row. Three rows had a test that printed its pass line and checked nothing (0x00C69A10, 0x00C77590, 0x00C77650).

**What each test does now.** It includes the row's own source file, gives the functions that the source calls as small stand-ins (the mixer, the heap, the neighbour members), and checks the result on the shared classes. Members are read through `#define private public`, as in other landed tests. Every check of the old test is kept; the list says what is new.

| Rows | Kept | New |
|---|---|---|
| 13 function rows: 00c744e0 00c74ce0 00c74d30 00c75670 00c75a20 00c75c30 00c75ca0 00c75e90 00c76b60 00c89110 00c891a0 00c896c0 00c89b60 | all values and call orders | arguments handed on (settings, buffers, counts), bytes after the output |
| 8 constructors of the parts | base runs, sizes, member positions | the offset at which each base constructor runs, and that no byte is written except the class tables (and the constants pointer of the long reverb) |
| 8 destructors of the parts | order | the offsets, four objects in an array, nothing freed |
| 8 deleting destructors of the parts | destroyed, freed, no-free path, returned object | both flag values through the class table and the compiler's own `delete` |
| CFloatReverbConstants 00c69870 00c698b0 | defaults, one base destructor, freed once | the object ends with the table of CReverbConstants, its values stand |
| CFloatReverbDspEngine 00c6a3d0 00c6a650 00c6a780 00c6a8b0 00c6a9f0 | order of the parts, positions, freed once, the failure paths of Create | the base class is the real one (its source is included too); Create reacts to each of the six constants, the memory is 16-byte aligned |
| CReverbDspEngine 00c77410 00c77430 00c77440 00c77470 00c774a0 00c774f0 00c77590 00c775a0 00c775e0 00c77650 | all values | settings that arrive during a fade wait for its end; Clear changes no byte; the deleting destructor is taken from the class table the object has while its destructor runs |
| 00c6afc0 | constants, one record, one engine, two zeroes | where the record and the engine are built, the rest untouched |

**Tried.** 23 single changes to the sources of 19 of these rows (a wrong constant, a dropped call, a wrong bound) were compiled in turn: the test fails on each.
The pass lines the catalog asks for are unchanged, so `CLandscapeBackgroundPatch_00c699f0_TEST PASS` and two like it still name an old class.
The tests of the unwinding rows (0x012164E0 and on) are not part of this kit.

**Homes.** No change. **Names, tables.** No change.

**EXPECTED_MOVES (__NM__).** __MOVES__

## Landing

- Queue subject: land: B_REVERB_4, the reverb rows' tests compile the rows' own sources, 55 tests
- Body: tests only; every old check is kept, three empty tests now check their function.
