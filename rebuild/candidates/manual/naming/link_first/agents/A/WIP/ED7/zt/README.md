# C_ZTREES_1: trees.c of zlib becomes one unit

18 rows, all proven by the builder: 0x00C03EE0 0x00C03F50 0x00C04020 0x00C04260 0x00C04340 0x00C04850 0x00C04B70 0x00C04F90 0x00C05040 0x00C050C0 0x00C05130 0x00C051C0 0x00C05230 0x00C052C0 0x00C054C0 0x00C05530 0x00C055D0 0x00C057D0. Each row held a copy of trees.c, or a part of it. The public functions `_tr_flush_block` and `_tr_align` were therefore defined with full strength in several objects, and not every copy was the same. Now the file stands once, in the row of 0x00C057D0, and the other 17 rows include it. Every function keeps its bytes and its call targets. No new row, no asm, no volatile, no name change, no table line, no header change.

**On top: what needs reading**

- **The unit text** (rebuild/src/compiled/00/c0/global_trflushblock_00c057d0.cpp). It is the text that the landed rows had, put together from 0x00C04B70 (the whole file as C) and 0x00C055D0 (the tables). In two places zlib's own spelling is back: the comparison in `gen_bitlen` and the cast in `set_data_type`. `__declspec(noinline)` is gone from the local functions; VC7.1 makes the same choice without it. zlib's copyright line and the licence notice of zlib.h stand at the head, and a line says what is altered from zlib's file.
- **Compiled as C (`/TC`), as zlib is.** The names stay: for all 18 functions the own name and every name they refer to are the same before and after (logs/names.txt). The public names `__tr_init`, `__tr_stored_block`, `__tr_align`, `__tr_flush_block`, `__dist_code` and `__length_code` are those that the six callers outside the kit use, and none of them defines one (logs/callers.txt; the objects read there are from an older full set, and a search of the sources at this head finds the same six). No tool had to be adapted: builder, strict step, tests and gate steps read the rows as they are.
- **`/GS` is shown from Fable.exe** (logs/gs.txt). `gen_codes` 0x00C05230 is the only function of the file with an array on the stack. In Fable.exe it reads the security cookie 0x0139C8A8 and calls `__security_check_cookie` 0x00BFE9F9, once each. Compiled without `/GS` it has 113 bytes, with it 138 as in Fable.exe. The other 17 do not touch the cookie in Fable.exe and are the same with and without `/GS`, so for them alone the flag could not be told.
- **The unit defines the tables** that most rows only declared before, so our link takes its values from here. All 13 (ten tables and the three descriptors) are equal to Fable.exe at the addresses that its functions refer to, and the five pointers in the descriptors go to the right tables (logs/tables.txt).
- **For the coordinator: `_tr_tally`.** It stands in the unit as in zlib's file and in the landed rows, but Fable.exe has no copy of it: deflate.c expands it, and nothing calls it. Your ruling for deflate.c is that functions without a place in Fable.exe stay out. Without it the other 18 are equal too (measured). I left it in because the order for this kit was the text of the landed rows; taking it out is one cut and a new build.
- **Flags:** 17 hand-written lines in CATALOG_EDITS.tsv bring all 18 rows to `/O2 /Oy /W3 /GS /TC`; 0x00C04B70 had them. The builder ran on a local commit that holds only these lines. It was never pushed and is taken back; everything after the build ran on the real head d8a5698396.
- **Two tests change.**
  - 0x00C04F90 called a helper that only the old row file had. It reaches `set_data_type` through `_tr_flush_block` now, as Fable.exe does; its checks are unchanged.
  - 0x00C057D0 keeps its checks and gets a part that runs the row's own object: 96 streams of one to four blocks through `_tr_init`, `_tr_align` and `_tr_flush_block`. The expected values are hashes of what the functions of Fable.exe give for the same streams in the emulator, and those bytes unpack to the data again (logs/roundtrip/unitemu.py).
  - 21 wrong variants of the unit, at least one for each of the 18 functions and three for the tables, are all rejected by one of the two tests (logs/variants.txt).
  - The other 16 tests stay as they are. They run alone, on a copy of the text of their own, and do not touch the object.

## Round trip with Fable.exe

logs/roundtrip: ten texts (empty, one letter, short, repeated, zeros, random, words, binary, longer than the 32K window, counts that grow like Fibonacci numbers) at levels 1, 6 and 9, each without a flush, with a partial flush and with a sync flush in the middle. All 90 runs unpack to the text. The packed bytes of all 90 are equal to those of Fable.exe's `deflateInit2_` 0x00C01F90 and `deflate` 0x00C006A0 in the emulator.

What stood on our side of these runs: trees.c is this unit. deflate.c is zlib's own file compiled with Z_PREFIX and /GS, because our unit for it is the next kit. Row 0x00C02470 (`inflate`) has no text, it is a proven library stub, so zlib's inflate.c stands for it, and zutil.c, crc32.c and compress.c are zlib's too. 0x00C03CB0, 0x00C06060 and 0x00C064D0 are our rows. This is a script with a log, not a row test: a row test links the row's object only.

## Results

- builder: 18 rows proven, 0 renames, 0 table lines, 0 lines left; 17 thin rows (OPTION_S.tsv)
- `// Vendor-proof:` lines: 18 of 18 proven again on the staged texts, with every relocation (logs/vendor_proof.txt)
- strict leaf and headers: 18 of 18 MATCH or RELOCATION_MATCH with PASS
- tests: 18 of 18 PASS
- 3d: orphan_check rc 0
- 6 and 6b: 43 call references, 0 bad; 0 self hits, 0 clashes
- 7b with one object per unit, as the gate links: 0 duplicate lines, HEAD has 73 for the same rows; gained 0 (logs/ownlink_unit.log). When every thin row is linked as its own object, the tool reports 2 gained names, `__dist_code` and `__length_code`, because each thin row then brings the whole unit.
- package gate PASS, class tables 0 bad, pre-check PASS

## Not checked

- The binary of a full link was not run.
- The round trip with our own unit for deflate.c; it comes with C_ZDEFLATE_1.

## Landing

- Queue subject: `land: the Huffman coder of zlib is one file again, compiled as C`
- Body: `trees.c of zlib 1.2.1 stood in 18 rows as 18 copies, which defined _tr_flush_block and _tr_align several times over. It is one unit now in the row of 0x00C057D0, compiled as C with /GS as gen_codes shows in Fable.exe, and the other 17 rows include it. All 18 functions keep their bytes and call targets. Packed output equals that of Fable.exe's own functions in 90 runs.`
