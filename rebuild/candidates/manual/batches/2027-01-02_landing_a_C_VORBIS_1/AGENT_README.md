# C_VORBIS_1: the files of libogg and libvorbis that we had in pieces are one unit each

62 rows: 60 become thin rows of an existing unit, two units change their source. The builder proves 63 rows on 700e40ddd7; the one more, 0x00C89BE0, is a thin row of 0x00C8BB20 that was there already; its file only gets the comment line with its flags. 30 rows get the compiler flags of their unit. 19 test files change.

## The fault

Each row had its own file with second copies of the functions around it. Static functions of the library got another storage class or name that way.

- **Seven rows need a function that no object offers:** 0x00C8BF90, 0x00C8C3E0, 0x00C8C580 and 0x00C8C730 need `_fetch_and_process_packet` and `_ov_getlap`; 0x00C9C1E0 and 0x00C9C2F0 need `mdct_butterfly_32`, and each needs the function of the other; 0x00CA0620 needs `local_book_besterror`. They are static in the objects of their own rows.
- **A plain link stops at these names.** The map of the test program exe_third shows aliases to the same code in place of `_ov_initset`, `_ov_initprime` and `_ov_getlap`, and no stub, so the calls of the four vorbisfile rows reached the right function. The other three rows were not followed in the map.
- **Copies that differed from Fable.exe:** `_ov_initset` and `_ov_initprime` in the first four rows, and `_2class` in 0x00CA1310 (537 bytes). The row's own function uses them, except in 0x00C8BF90. With the real unit all are equal.
- **Invented names:** `_ov_initset_scaffold`, `_ov_initprime_scaffold`, `_ov_getlap_scaffold`, `vorbis_floor0_map_lazy_init_caller`, `BINBYTES_caller`, `floater_interpolate_caller`, `vorbis_mdct_butterfly_16_caller` and `vorbis_mdct_butterflies_caller`. None is left in the kit.

## The units

| Unit | File of the library | Thin rows |
|---|---|---|
| 0x00C8BB20 (changed) | libvorbis lib/vorbisfile.c | 30: 0x00C89C10 to 0x00C8CB20, see OPTION_S.tsv |
| 0x00C8D690 | libogg src/framing.c | 0x00C8CCF0, 0x00C8CD00, 0x00C8CD10, 0x00C8CD20, 0x00C8CD30, 0x00C8CDC0, 0x00C8CDE0 |
| 0x00C8D9D0 | libogg src/framing.c | 0x00C8DB10, 0x00C8DB20 |
| 0x00C8F960 | lib/block.c | 0x00C8FA60 |
| 0x00C91AB0 | lib/psy.c | 0x00C92660 |
| 0x00C95A10 | lib/sharedbook.c | 0x00C95C60, 0x00C95C80 |
| 0x00C9C620 | lib/mdct.c | 0x00C9BEB0, 0x00C9BF30, 0x00C9C000, 0x00C9C1E0, 0x00C9C2F0, 0x00C9C400, 0x00C9C500 |
| 0x00C9CC60 | lib/bitrate.c | 0x00C9CB40, 0x00C9CB60, 0x00C9CB80, 0x00C9CFF0, 0x00C9DA80 |
| 0x00C9DD60 | lib/envelope.c | 0x00C9E280 |
| 0x00CA02B0 | lib/res0.c | 0x00CA0620 |
| 0x00CA0890 | lib/res0.c | 0x00CA1310 |
| 0x00CA1E80 | lib/floor1.c | 0x00CA3420 |
| 0x00CA36E0 (changed) | lib/floor0.c | 0x00CA39C0 |

- **0x00C8BB20** now also holds the functions that seek by time and those that join two streams. The text is the vendor's, as it stood at the landed rows. All 32 functions of vorbisfile.c in it that have a row are equal to Fable.exe with every call target.
- **Five functions of it have no row:** `ov_raw_seek_lap`, `ov_pcm_seek_lap`, `ov_pcm_seek_page_lap`, `ov_time_seek_lap` and `ov_time_seek_page_lap`. They are in the vendor's file and we know no address for them.
- **0x00CA36E0:** the invented caller is now `floor0_inverse2` with its real convention, equal to Fable.exe. `floor0_map_lazy_init` is still written as a static function of its own.
- In the objects of the kit every function that has an address is equal to it, all 63 row functions included (logs/copies.txt).

## The flags

- **vorbisfile.c is compiled with /GS.** Fable.exe shows it in `ov_raw_seek`: 0x00C8AB76 reads the cookie at 0x0139C8A8, and 0x00C8AE82 calls the check 0x00BFE9F9. Under /GS all 32 functions are equal, also those without an array.
- **The other three:** 0x00C9CB40, 0x00C9CB60 and 0x00C9CB80 get /TC and /Gr, as 0x00C9CC60 has them; that file is C. 0x00C8DB10 had /Gr alone and gets its unit's whole line.
- CATALOG_EDITS.tsv has the 30 lines. No flag changes outside the kit.

## Both directions

- **Static or not:** a static function of a unit cannot be called by name from another file. logs/names_needed.txt lists every name that one of the library rows needs and no object of these rows offers, those of the runtime library and of data included. At the head the three names of `vorbisfile.c` and `res0.c` and the three of `mdct.c` are in it; with the kit none of the six. `LACING_ADJUST`, which 0x00C9CB40 needs, is not in it: the file of 0x00C9CB60 offered it as an external function, and now it is static again.
- **Double definitions:** logs/ownlink_unit.log counts 153 lines at the head (the closing line included) and none now. Between all library rows 52 functions stood in more than one unit, now 14 (logs/doubles.txt). Both lists use the builder's objects for the kit and, for the other rows, objects of the head's source.

## Still open

- **12 more rows of vorbisfile.c** have a file of their own: 0x00C8A7E0, 0x00C8A920, 0x00C8A950, 0x00C8A960, 0x00C8AA00, 0x00C8AA80, 0x00C8B880, 0x00C8B9B0, 0x00C8B9D0, 0x00C8BAE0, 0x00C8BB10, 0x00C8CB70. They come later as C_VORBIS_2. Two of them have a second `ov_time_total`, equal to Fable.exe.
- **Local class:** `PKCBufferedReader` in 0x00C8BB20 is still a local class, as at the head, though libpk/PKCBufferedReader.h exists.
- **0x00C93C40** needs `bark_noise_hybridmp` of 0x00C931D0, which is static there: the same fault as above, found while checking this kit. Not in this kit.

## Tests

- **19 tests now run the row's own object.** Eight need the whole unit: the seven rows that needed a missing function (0x00C8BF90, 0x00C8C3E0, 0x00C8C580, 0x00C8C730, 0x00C9C1E0, 0x00C9C2F0, 0x00CA0620), and 0x00C9CB40, whose object at the head lacks its neighbours. None of the eight links with the head's object. The other eleven call the row by its name and pass with the head's objects too: 0x00C8AAF0, 0x00C8BAB0, 0x00C8CCF0, 0x00C8CD00, 0x00C8CD10, 0x00C8CD20, 0x00C8CD30, 0x00C8CDC0, 0x00C8CDE0, 0x00C95C60, 0x00C95C80.
  - The four vorbisfile tests play short streams through the object; the functions of libogg and of the decoder are scripted.
  - The two mdct tests compare the whole transform, both ways, with the plain sum of its definition for 64 to 2048 points.
  - The bitrate test adds eight blocks and compares the two sums that the limits are kept with.
  - The test of 0x00CA0620 encodes 40 vectors with a book of 25 entries; each must get the nearest entry by plain distance.
  - The old tests of the eight stay in the files as a second part.
- **One instruction of the object changed at a time,** 734 changes, 527 rejected. logs/changes.tsv has them all. In the 19 rows' own functions 36 changes pass:
  - 20 change the size of a block on the stack. 18 make it larger or keep it, which nothing can see. Two in 0x00C8C3E0 make it too small or leave it out: the test does not notice that, so it is a gap.
  - 6 pass -2 in place of -1 to `ov_info`, which takes every negative number as "the current stream".
  - 4 in `_ov_splice` move samples from the loop over groups of four to the loop over single ones, with the same result.
  - 3 are in the first three shifts of `ogg_page_granulepos`; the wrong bit falls out at the top.
  - 3 are instructions that only fill space.
  The others that pass are in functions that 0x00C8C3E0, 0x00C9CB40 and 0x00CA0620 only run on the way. Most are in `_fetch_and_process_packet` (paths for other files than these short streams) and in `local_book_besterror` (its four loops over groups of four, which a book of five levels and two values hardly enters).
- **Test runs a copy** (the function is written out in the test, the object is not run), 43 rows: 0x00C89C10, 0x00C89C80, 0x00C89CB0, 0x00C89D70, 0x00C89E80, 0x00C8A0A0, 0x00C8A1D0, 0x00C8A4B0, 0x00C8A520, 0x00C8A540, 0x00C8A8B0, 0x00C8AB70, 0x00C8AE90, 0x00C8B490, 0x00C8B770, 0x00C8BB20, 0x00C8BEE0, 0x00C8C1D0, 0x00C8C200, 0x00C8C240, 0x00C8C8C0, 0x00C8C9A0, 0x00C8CA90, 0x00C8CAE0, 0x00C8CB20, 0x00C8DB10, 0x00C8DB20, 0x00C8FA60, 0x00C92660, 0x00C9BEB0, 0x00C9BF30, 0x00C9C000, 0x00C9C400, 0x00C9C500, 0x00C9CB60, 0x00C9CB80, 0x00C9CFF0, 0x00C9DA80, 0x00C9E280, 0x00CA1310, 0x00CA3420, 0x00CA36E0, 0x00C89BE0. Most of them are static or need a whole stream. 0x00CA39C0 runs its object, as before.

## Checks

```
build: 63 rows proven, 0 renames, 52 leafeq, 0 self respells, 0 table lines, 0 predicted moves (tracker check: matches (0 moves)), 0 lines left
3d: orphan_check rc 0
strong-definition pre-check: 63 row objects, 0 self hits compiled, 0 clashes, 0 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
OWNLINK C_VORBIS_1: 63 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=145 LNK2005/LNK1169 lines=153; gained 0
CALLTARGETS C_VORBIS_1: 442 references, 0 BAD, 0 BAD VALUE, 7 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
strict leaf + headers: 71 / 71 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_VORBIS_1 63 rows, 0 not PASS
PKGATE C_VORBIS_1 PASS
KIT_C_VORBIS_1_PRECHECK_PASS
```

- home_change.py --report: 63 rows measured, none changes from strong to pick-any or back. The output is in logs/home_report.log.
- Stage hash d19738b79e7a274227fd36792d3e649c7996fc7b (82 files), the sha1 of the lines "path, tab, sha1" in FILES.tsv.

## Not checked

- The game was not built or started with these files, and no plain link of all objects was made.

## Landing

- Queue subject: `land: the files of libogg and libvorbis that stood in pieces are one unit each`
- Body: `62 rows of the sound library become thin rows of the unit that holds their original file, so static functions are static again and no row has a copy of its neighbours. Seven rows needed a function that no object offered, and three copies that were used differed from Fable.exe; both are cured. vorbisfile.c is one unit with the flags that Fable.exe shows. 19 tests run the row's own object.`
