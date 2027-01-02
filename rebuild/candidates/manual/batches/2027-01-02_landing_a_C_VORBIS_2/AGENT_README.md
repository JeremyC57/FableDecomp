# C_VORBIS_2: vorbisfile.c is one whole unit, and 12 of the 14 double functions of libvorbis are gone

30 rows change their source: 27 become thin rows of an existing unit, two units get more functions, and 0x00C4AFD0 takes its class from the shared header. The builder proves 61 rows on 5b0968652a: these 30 and the 31 rows that were thin rows of 0x00C8BB20 already; their sources stay. 21 rows get the compiler flags of their unit. 30 test files change. One shared header gets a switch that is off by default.

## The fault

- **14 functions were strong in more than one unit,** in 28 units together (logs/doubles.txt). Each copy was equal to Fable.exe, so nothing behaved wrongly, but a plain link stops at them.
- **0x00C93C40 needs a function that no object offers:** `bark_noise_hybridmp` 0x00C931D0 is static in psy.c and in the object of its own row.
- **0x00C8CB70 had a local `floor(float)`** that differed from Fable.exe. The function's text now does the two conversions itself and the copy is gone.

With the kit two are left, `_ilog` and `vorbis_book_init_decode`, both between 0x00C94EE0 and its unit 0x00C95580. That row follows by itself as C_VORBIS_3: its unit has /MD, and the gate's link of all changed objects cannot hold objects of both runtime libraries. The name that 0x00C93C40 needed is no longer missing (logs/names_needed.txt).

## The units

| Unit | File of the library | New thin rows |
|---|---|---|
| 0x00C8BB20 (changed) | lib/vorbisfile.c | 0x00C8A7E0, 0x00C8A920, 0x00C8A950, 0x00C8A960, 0x00C8AA00, 0x00C8AA80, 0x00C8B880, 0x00C8B9B0, 0x00C8B9D0, 0x00C8BAE0, 0x00C8BB10, 0x00C8CB70 |
| 0x00C9FF80 (changed) | lib/res0.c | 0x00C9FE80, 0x00C9FEA0 |
| 0x00C8D9C0 | libogg src/framing.c | 0x00C8D970 |
| 0x00C8DD30 | lib/info.c | 0x00C8DD90, 0x00C8DE50 |
| 0x00C8F200 | lib/block.c | 0x00C8F5F0, 0x00C8FF00 |
| 0x00C90D60 | lib/analysis.c | 0x00C90D40 |
| 0x00C931D0 | lib/psy.c | 0x00C93C40 |
| 0x00C94490 | lib/psy.c | 0x00C94310, 0x00C943F0 |
| 0x00C94810 | lib/psy.c | 0x00C92640 |
| 0x00C965C0 | lib/codebook.c | 0x00C96450 |
| 0x00C9DD60 | lib/envelope.c | 0x00C9DD40 |
| 0x00C9EF90 | lib/mapping0.c | 0x00C9EF70 |

- **0x00C8BB20** now holds every function of vorbisfile.c that has a row, 44 of them, and all are equal to Fable.exe with every call target. Five functions of it still have no known address: `ov_raw_seek_lap`, `ov_pcm_seek_lap`, `ov_pcm_seek_page_lap`, `ov_time_seek_lap` and `ov_time_seek_page_lap`.
- **0x00C9FF80** gets `res0_pack` and its static `ilog`.
- In the objects of the kit every function that has an address is equal to it, all 61 row functions included (logs/copies.txt).
- 0x00C94EE0 is the only row that dropped out, for the reason above.

## The class PKCBufferedReader

- **The switch** FABLE_RETAIL_PKCBUFFEREDREADER_STREAM in libpk/PKCBufferedReader.h is off by default and adds declarations only: `Tell` 0x00C4AA20, `Seek(long, ESeekOrigin)` 0x00C4AFD0 and the enum. In the whole-class form of the header it also declares the other Seek, `Seek(unsigned long)` 0x00C4AA40. The comments name both.
- **The values of the enum** are those that the comparisons in 0x00C4AFD0 show. The names are descriptive, as before; libpk has no PDB.
- **0x00C8BB20 and 0x00C4AFD0** use the header; both had a local class. 0x00C4AA20, 0x00C4AA30, 0x00C4AA40 and 0x00C4B890 keep their small local classes for a later kit.
- **The header changes nothing for anybody else** (logs/header_proof.txt): the preprocessed text of all 58,980 rows of the catalog and of their tests is the same with the old and the new header. A marker line put into the header shows up in 437 rows, so the comparison does see the header. 176 readers were also compiled both ways; the objects are the same.

## Flags

- 17 rows get a line for the first time. Twelve of them get /GS, the flag of vorbisfile.c that C_VORBIS_1 proved. The other nine lines also bring a thin row to the line of its unit. CATALOG_EDITS.tsv has all 21. No flag changes outside the kit.

## Tests

- **23 more tests now run the row's own object:** 22 thin rows and 0x00C4AFD0. Four of them reject the object of the head: 0x00C8B880, 0x00C8B9D0 and 0x00C8CB70 do not link with it, 0x00C93C40 fails. The other 19 pass with the head's object too; the function in it was already equal, so they cannot tell the two apart. 0x00C9FEA0 ran its object before; its test now also checks which of the two forms a class is written in, and has names for the rest of the larger object.
  - 0x00C93C40 compares the noise curve with the best straight line through each window, worked out directly.
  - 0x00C8B880 seeks in a stream whose every byte is a page one sample long, so the place it stops at shows the exact sample.
  - 0x00C8F5F0 and 0x00C8FF00 check every block asked for, every function called and the finished state. They also run 0x00C8F200.
- **Six tests of C_VORBIS_1 link the larger object now.** Their stand-ins for `ov_halfrate_p`, `ov_pcm_total` and `ov_time_seek_page` would define these functions twice; they are gone and the real ones run. Wrong variants rejected before and now:

| Row | Variants | Rejected before | Rejected now |
|---|---|---|---|
| 0x00C8AAF0 | 17 | 17 | 17 |
| 0x00C8BAB0 | 11 | 11 | 11 |
| 0x00C8BF90 | 65 | 60 | 60 |
| 0x00C8C3E0 | 233 | 138 | 140 |
| 0x00C8C580 | 36 | 27 | 27 |
| 0x00C8C730 | 36 | 27 | 27 |

  Compared variant by variant: every variant that was rejected before is rejected now. In 0x00C8C3E0 two were at first rejected only by chance, through what lay on the stack; the test now makes sure of it, and counts one more call. These six tests need the larger object and do not link with the head's.

- **One instruction changed at a time,** 1012 changes in all, 836 rejected (logs/changes.tsv). In the own functions of the 24 rows (the 23 and 0x00C9FEA0) 419 of 458 are rejected; 0x00C8BB10 has no instruction that the tool changes. The 39 that pass:
  - 10 are instructions that only fill space.
  - 9 change the size of a block on the stack; one of them, in 0x00C8DE50, leaves the block out. The test does not notice that, so it is a gap.
  - 7 in 0x00C93C40 move lines from the loop over groups of four to the loop over single ones.
  - 6 pass -2 in place of -1 where every negative number means the same.
  - 3 change the lowest bit of a number, below what the result can show.
  - 3 give the same result for every value that occurs.
  - 1 in 0x00C8B9B0 changes the upper half of the returned -131. It shows only when the lowest bit of edx happens to be 0 at the call, also a gap.
  The other 21 that pass for 0x00C8F5F0 are in 0x00C8F200, which it runs on the way.
- **Test runs a copy** (the function is written out in the test, the object is not run), 31 rows: 0x00C89BE0, 0x00C89C10, 0x00C89C80, 0x00C89CB0, 0x00C89D70, 0x00C89E80, 0x00C8A0A0, 0x00C8A1D0, 0x00C8A4B0, 0x00C8A520, 0x00C8A540, 0x00C8A8B0, 0x00C8AB70, 0x00C8AE90, 0x00C8B490, 0x00C8B770, 0x00C8BB20, 0x00C8BEE0, 0x00C8C1D0, 0x00C8C200, 0x00C8C240, 0x00C8C8C0, 0x00C8C9A0, 0x00C8CA90, 0x00C8CAE0, 0x00C8CB20, 0x00C90D40, 0x00C96450, 0x00C9DD40, 0x00C9EF70, 0x00C9FF80. `todB` 0x00C90D40, 0x00C9DD40 and 0x00C9EF70 is static, so no test can call it by name.

## Checks

```
build: 61 rows proven, 0 renames, 56 leafeq, 0 self respells, 0 table lines, 0 predicted moves (tracker check: matches (0 moves)), 0 lines left
3d: orphan_check rc 0
strong-definition pre-check: 61 row objects, 0 self hits compiled, 0 clashes, 0 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
OWNLINK C_VORBIS_2: 61 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=145 LNK2005/LNK1169 lines=538; gained 0
CALLTARGETS C_VORBIS_2: 362 references, 0 BAD, 0 BAD VALUE, 11 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
strict leaf + headers: 104 / 104 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_VORBIS_2 61 rows, 0 not PASS
PKGATE C_VORBIS_2 PASS
KIT_C_VORBIS_2_PRECHECK_PASS
```

- home_change.py --report: 61 rows measured, none changes from strong to pick-any or back. The output is in logs/home_report.log.
- Stage hash 00f70e72649463108ecb641f0c37f443b5c3df2a (61 files), the sha1 of the lines "path, tab, sha1" in FILES.tsv.

## Not checked

- The game was not built or started with these files, and no plain link of all objects was made.

## Landing

- Queue subject: `land: vorbisfile.c is one whole unit, and 12 double functions of libvorbis are gone`
- Body: `27 rows of the sound library become thin rows of the unit that holds their original file, so 12 functions are no longer defined twice and 0x00C93C40 finds the static function it needs. vorbisfile.c is complete for all 44 rows that we have of it. The stream reader comes from libpk/PKCBufferedReader.h behind a switch that is off by default. 23 more tests run the row's own object.`
