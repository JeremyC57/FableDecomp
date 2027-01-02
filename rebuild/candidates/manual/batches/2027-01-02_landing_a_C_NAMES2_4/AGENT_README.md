# C_NAMES2_4: CGraphicInfoFrame::GetFrame has one name and one body

Eight rows, no header change. Five rows change a file. The other three, 0x0041C0E0, 0x0041C150 and 0x0041C700, are thin rows of 0x0041C090; no file of theirs changes, but the builder takes them because their object changes.

0x0041C260 gets the name of FableWin.pdb. 0x00B2D330 now uses the body of the shared header, and its copy of GetFrame equals 0x0041C260. Before, that copy left out a part of the function.

## Read this first

- **Each address keeps a function of its own.** Eight addresses have a function before the kit and eight after it. 0x0041C260 is now a thin row of 0x0041C090, whose object already had the function with all its 567 bytes.
- **No call gets another target.** 0x0041C260 has no caller in Fable.exe and no stored address; every user expands it.
- **The text of 0x00B2D330 follows the debug build.** It is plain C++ and has all 1,723 bytes of Fable.exe.

## Names

| Address | Was | Is |
|---|---|---|
| 0x0041C260 | `?GetFrame@CGraphicInfoFrame@@QAE_NAAVCGraphicFrame@@KK@Z` | `?GetFrame@CGraphicInfoFrame@@QBE_NAAVCGraphicFrame@@KK@Z` |

FableWin.pdb has the function const, in ui_sprite.obj, from lib_graphic_data_bank.hpp, lines 718 to 763. So it is an inline function of a header. This is the only PDB with the function.

Two copies without an address of their own change their name too:

- `CGraphicInfo::GetBank` in the objects of 0x0041C090 and 0x009FF8D0 is private, as FableWin.pdb and Ego_d.pdb have it (`?GetBank@CGraphicInfo@@ABEPAVCGraphicDataBank@@XZ`). Switch FABLE_RETAIL_CGRAPHICINFO_GETBANK_PRIVATE, which stands in the header already. In 0x00B2D330 the copy was private before.
- `std::_Destroy` of one CGraphicFrame in the objects of 0x00B2D330 and 0x00B2EFB0 is __fastcall, the name of 0x00B2EEC0. Both copies are equal to 0x00B2EEC0.

## 0x00B2D330, UpdateDiskCacheTexture

With the shared body of GetFrame, one byte was wrong: 0x00B2D6D0, `[ecx+eax]` in Fable.exe and `[eax+ecx]` in ours. FableWin.exe has a debug build of the function at 0x02D89BC0, and FableWin.pdb has its lines (engine_surface_composition_manager.cpp, 512 to 612) and its locals.

- **The cause.** The landed text had `GFGetTopBit(dimensions.X) - GFGetTopBit(32)`, and the same for Y. The debug code calls GFGetTopBit once for each and then has `sub eax,5`, at 0x02D89FA4 (line 553) and at 0x02D89FB2 (line 554). With `- 5` the byte is right; no other change is needed for it.
- **Taken over from the debug build, no byte changes:** the names of the locals; graphic_bank, blend and render_surface_texture_handle as locals of their own; and the morph. IsNearlyIdentical and the map get it from the cache (0x02D89DB4, 0x02D8A8A3), RenderToTexture gets `morph` (0x02D8A87F).
- **Two named locals are not in the debug build,** and Fable.exe's bytes do not come out without them. They stay, with a line in the head of the source. logs/log_forms.txt has every byte that differs:

| Form | Bytes | Differ | From | To |
|---|---|---|---|---|
| without texture_index | 1,723 | 675 | 0x00B2D398 | 0x00B2D919 |
| without bank_index | 1,712 | 1,254 | 0x00B2D3F0 | 0x00B2D9DF |
| without both | 1,723 | 651 | 0x00B2D398 | 0x00B2D9BC |

The debug build has these things that the kit's text has not:

- line 547, a call of GetCompressedPixelFormat into a local pixel_format that nothing reads; Fable.exe has no such call;
- the debug messages of the lines 555, 556, 576, 581 and 586; Fable.exe has none of them;
- `key.first` for the first number of the name string, and the question `cache.BankFileIndex == 0`. Here they read texture_index and bank_index, the two locals of the table.

The landed text had a third local, morph_id. It is not needed and is gone. logs/log_grid.txt has all 64 combinations.

### The switches

These are new in the file. Each of the first eleven is needed: without it the file does not compile or other bytes come out (logs/log_forms.txt). The last two change no byte. STLP_DESTROY_FASTCALL gives the name of `_Destroy`. CGRAPHICINFO_GETBANK_PRIVATE changes nothing here, because CGRAPHICINFO_SPRITE makes GetBank private already; it says the same as in the two other files.

| FABLE_RETAIL_ | Gives |
|---|---|
| STATICBLOCKS_TEXTURE_HELPERS | CResource with ListRemove and ListInsert |
| CIVCOUNTEDPOINTER, CIVCOUNTEDPOINTER_RESET_ADOPT | the counted pointer of the frame data, and its Reset that takes over the reference of a new object |
| CRESOURCELIST, CRESOURCE_TOUCHRESOURCE | the resource list and CResource::TouchResource |
| CGRAPHICINFOFRAME_GETFRAME | CGraphicInfoFrame::GetFrame |
| CGRAPHICINFO_SPRITE, CGRAPHICINFO_PASS22_SPRITE | the picture's header; GetWidth, GetHeight and IsAlpha |
| CGRAPHICINFOFRAME_CURRENTLOADEDMIPMAP | GetCurrentLoadedMipmapLevel |
| CGRAPHICDATABANK_PEEKGRAPHIC | the body of CGraphicDataBank::PeekGraphic |
| PRELOAD_COMPLETED_BANK_PASS29 | the declaration of CGraphicDataBank::FrameEnd 0x009FD660 |
| CGRAPHICINFO_GETBANK_PRIVATE, STLP_DESTROY_FASTCALL | the private GetBank, the __fastcall `_Destroy` |

## The other rows

- **0x0041C090:** the GetBank switch, and the comment of the unit names 0x0041C260 as a thin row. Its thin rows 0x0041C0E0, 0x0041C150 and 0x0041C700 include this file and their own files do not change. On the new object all three are equal to Fable.exe and pass their landed tests (logs/log_thin.txt).
- **0x009FF8D0:** the GetBank switch.
- **0x00B2EFB0:** the STLport text of stlport/fable_containers.h and the class of engine/CGraphicFrame.h in place of local classes.

## Copies of GetFrame

logs/copies.txt: 74 landed rows whose text can give a copy, compiled at the head. One copy of GetFrame differed from 0x0041C260, the one in 0x00B2D330 (496 bytes), which this kit cures. All the others under this name are equal. The old, non-const name stands in one object only, the landed file of 0x0041C260 itself. 6b finds no differing one either, so the kit has no DIFFCOPY_OK.txt.

## Homes

0x0041C260 goes from strong to pick-any. It is an inline function of a header by the lines of FableWin.pdb, and it stands in the MAY list since C_NAMES2_1 (HOME_CHANGE.tsv). No home goes to strong.

## Tests

Three of the eight tests change: 0x0041C260, 0x00B2D330 and 0x00B2EFB0. All eight run the row's object. The five rows that change a file do not link without it (logs/selflink.txt).

- **0x0041C260:** calls the const name; otherwise unchanged.
- **0x00B2D330:** the landed test, with four more things that it sees: the stack after the call, a string that is given back twice, the end of the list of layers, and sizes just below a power of two. ListRemove and ListInsert are named, because the object asks for them; this function never gets there, as it asks for frames with flag 8.
- **0x00B2EFB0:** new. The landed test ran a copy of the text. This one runs ranges of no, one, two and three frames and compares the order of all calls, both counts and every pointer, also those around the range.

logs/variants.txt: 715 planted mistakes in three rows, one instruction at a time, 556 rejected. All 46 of 0x00B2EFB0 are rejected. Left are 159:

- 0x0041C260, 10: 9 in the two places that wait for a failed `operator new` and for old frame data where there are none; 1 in a value that nothing uses.
- 0x00B2D330, 149. They are in code that this function cannot reach or that the test does not reach, or the value is the same:
  - 90 in the three places that let an old frame go: the list is new, and each place of it is filled once;
  - 24 in GFGetTopBit: for a size of 0 or above 65,535, or a shift that gives the same for smaller sizes;
  - 15 where `operator new` fails or old frame data would be let go;
  - 5 in the comparison of the index with the number of graphics: the test asks only for graphics that are there;
  - 3 for frame data that are gone after a good load;
  - 5 that give the same value: another register (2), the end of the storage in place of the end of a list that is full (2), a number whose bit the register has already (1);
  - 3 in the address of the empty tag, 2 in the question whether the list is there, 1 in the argument that RenderToTexture does not use, 1 in a filler.

The mistakes were not planted in 0x0041C090 and 0x009FF8D0, whose code does not change.

## Checks

```
build: 8 rows proven, 1 renames, 8 leafeq, 1 self respells, 1 table lines, 1 predicted moves (tracker check: matches (1 moves)), 0 lines left
3d: orphan_check rc 0
orphan check: 1 symbols lose their last address
strong-definition pre-check: 8 row objects, 56 self hits compiled, 0 clashes, 2 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
new-self check (S2_CST-2): 1 new selves (0 homes define no copy, 0 anonymous-namespace), 37 candidate objects read (34 landed compiled, 0 not compilable), 36 define the self: 36 identical pick-any copies, 0 T3 pick-any debt, 0 pre-existing outside copies listed (OUTSIDE_COPIES.txt)
OWNLINK C_NAMES2_4: 8 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=0 LNK2005/LNK1169 lines=0; gained 0
CALLTARGETS C_NAMES2_4: 104 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
class tables with the kit's name tables: 1 objects, 0 bad
strict leaf + headers: 8 / 8 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_NAMES2_4 8 rows, 0 not PASS
PKGATE C_NAMES2_4 PASS
alignment: 5 rows, 0 differ
KIT_C_NAMES2_4_PRECHECK_PASS
```

- home_change.py --report, both directions: 5 rows measured, 4 unchanged, 1 changed, 0 not measured. logs/home_change.txt. The five are the rows that change a file, and the alignment line counts the same five. The three thin rows are in logs/log_thin.txt: on the head's unit object and on the new one they have the same bytes, relocations and selection.
- EXPECTED_MOVES.tsv was written before the build, from the name: one line. logs/moves_expected.txt is that list, logs/moves_tracker.txt is what the tracker printed: the two lists are equal.
- HAND.tsv has one line, the name of 0x0041C260.
- strongdef by hand names two old double definitions of 0x00B2D330, `GetDimensionsAndAdjustMipmapLevel` (home 0x00B2AEF0) and `RenderToTexture` (home 0x00B2B180). They are there at the head, and the kit does not change them.
- Head: built at 1e77f47337. C_NAMES2_3 and C_NAMES2_5 have landed since. logs/head_diff.txt compares the kit's files and the table lines of its rows with the later head: 0 of 8 files and 0 lines differ. Three shared headers changed in between; the five changed rows compiled at 6b2ae1e5e8 are equal and pass, and every function of their four objects is the same as at 1e77f47337.
- Stage hash 3532064c4d8ac6e1c13ab0ded46b55be4b194af6 (8 files), the sha1 of the lines "path, tab, sha1" in FILES.tsv.

## Not checked

- The game was not built or started with these files, and no plain link of all objects was made.

## Landing

- Queue subject: `land: CGraphicInfoFrame::GetFrame has its const name, and every copy of it is the whole function`
- Body: `UpdateDiskCacheTexture is written after the debug build: 5 stands where the landed text had GFGetTopBit(32). With that its copy of GetFrame, which left out the touch of the resource, is the body of the shared header and equal to 0x0041C260.`
