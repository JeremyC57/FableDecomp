# C_ZDEFLATE_1: deflate.c of zlib becomes one unit

15 rows, all proven by the builder: 0x00C00600 0x00C00630 0x00C006A0 0x00C00AE0 0x00C00D50 0x00C00DD0 0x00C00E60 0x00C00FD0 0x00C01090 0x00C011A0 0x00C013C0 0x00C01750 0x00C01B60 0x00C01F90 0x00C021C0. Each row held a part of deflate.c with the neighbours it needed, so `longest_match` and others stood in several forms. Now the file stands once, in the row of `z_deflate` 0x00C006A0, and the other 14 rows include it. Every function keeps its bytes and its call targets. No new row, no asm, no volatile, no name change, no table line, no header change. It is the sister of C_ZTREES_1 and has the same form.

**On top: what needs reading**

- **The unit text** (rebuild/src/compiled/00/c0/global_00c006a0_00c006a0.cpp) is zlib's deflate.c with zlib's comments, made by script from the file of zlib 1.2.1. **That is a deviation to accept:** the order was the text of the landed rows, but no row held the whole file, and the rows had their parts in different forms. What the script does: prototypes in place of the old parameter lists, the names with the prefix `z_`, and the branches that Fable.exe does not have left out. The declarations in front are those of the trees unit. zlib's copyright line and the licence notice of zlib.h stand at the head, and a line says what is altered.
- **`z_deflateParams` 0x00C01C00 is not in the unit**, by your order. The head comment names it and its place, LEFT.tsv has the line with the evidence, nothing in Fable.exe calls it or holds its address (logs/params_refs.txt), and the 15 functions are equal without it. `deflateSetDictionary`, `deflatePrime`, `deflateBound` and `deflateCopy` have no place in Fable.exe and are left out too.
- **`/GS` is inferred from the library, not shown by these functions.** trees.c and inftrees.c have it in Fable.exe (`gen_codes` 0x00C05230, `inflate_table` 0x00C064D0). No function of deflate.c has an array on the stack: all 15 are the same with and without the flag, and none of the 15 touches the security cookie in Fable.exe (logs/gs.txt, one line for each).
- **Compiled as C (`/TC`).** The names stay: for all 15 functions the own name and every name they refer to are the same before and after (logs/names.txt). `configuration_table` is static now, as in zlib; no row outside the unit refers to it. No tool had to be adapted.
- **Data:** `configuration_table` is equal to Fable.exe at 0x012AE260, its ten function pointers go to the right functions, and the copyright text is equal at 0x012AE228 (logs/tables.txt). The 126 bytes in that log are the table (120) and the version text "1.2.1" of `z_deflateInit2_` right behind it, here as in Fable.exe.
- **Who includes these files:** nobody outside the kit. 173,389 files under rebuild/ were read at the head, 0 include lines name a file of the 15 rows (logs/includers.txt).
- **Flags:** 15 hand-written lines in CATALOG_EDITS.tsv bring all rows to `/O2 /Oy /W3 /GS /TC`; 0x00C013C0 and 0x00C01750 had `/TC`, the others no line. The builder ran on a local commit that holds only these lines. It was never pushed and is taken back; everything after the build ran on the real head 026c67a32b.
- **One test changes:** 0x00C00600 keeps its check and gets a part that runs the row's own object, which holds the whole unit.
  - 96 streams go through `z_deflateInit_`, `z_deflateInit2_`, `z_deflate`, `z_deflateReset` and `z_deflateEnd`: all levels, strategies and window sizes, with zlib header, gzip header or none, in pieces with every kind of flush, with small output buffers, with refused arguments and with allocations that fail.
  - The functions of trees.c and the allocator are small stand-ins that note what they are given. The expected values are hashes of all return values, messages, output bytes, state fields and hash chains; Fable.exe's functions give them for the same streams with the same stand-ins in the emulator (logs/roundtrip/defemu.py).
  - It stands at 0x00C00600 and not at 0x00C006A0 because the test of 0x00C006A0 has a function `z_deflate` of its own.
  - 28 wrong variants, at least one for each of the 15 functions and five for the table, are all rejected (logs/variants.txt).
  - The other 14 tests stay as they are. They run alone, on a copy of the text of their own, and do not touch the object.

## Round trip with both units

logs/roundtrip: the ten texts of C_ZTREES_1 (empty, one letter, short, repeated, zeros, random, words, binary, longer than the 32K window, counts that grow like Fibonacci numbers) at levels 1, 6 and 9, without a flush, with a partial flush and with a sync flush. Trees.c and deflate.c are both our units now. All 90 runs unpack to the text, and the packed bytes of all 90 are equal to those of Fable.exe's functions in the emulator.

On the unpacking side 0x00C03CB0, 0x00C06060 and 0x00C064D0 are our rows. Row 0x00C02470 (`inflate`) has no text, it is a proven library stub, so zlib's inflate.c stands for it. That file brings its other functions with it, so our rows 0x00C021F0, 0x00C02240, 0x00C02310, 0x00C02350, 0x00C038D0 and 0x00C039F0 did not run here. zutil.c, crc32.c and compress.c are zlib's too. This is a script with a log, not a row test: a row test links the row's object only.

## Results

- builder: 15 rows proven, 0 renames, 0 table lines; 14 thin rows (OPTION_S.tsv)
- `// Vendor-proof:` lines: 15 of 15 proven again on the staged texts (logs/vendor_proof.txt)
- strict leaf and headers: 15 of 15 MATCH or RELOCATION_MATCH with PASS
- tests: 15 of 15 PASS
- 3d: orphan_check rc 0
- 6 and 6b: 60 call references, 0 bad; 0 self hits, 0 clashes
- 7b with one object per unit, as the gate links: 0 duplicate lines, HEAD has 4 for the same rows; gained 0 (logs/ownlink_unit.log). When every thin row is linked as its own object, the tool reports 5 gained names, because each thin row then brings the whole unit, as in C_ZTREES_1.
- package gate PASS, class tables 0 bad, pre-check PASS
- LEFT.tsv: one line, 0x00C01C00

## Not checked

- The binary of a full link was not run.
- The round trip uses strategy 0 and the zlib header only. The other strategies, the gzip header and raw streams are compared with Fable.exe in the row test, with the stand-ins for trees.c.

## Landing

- Queue subject: `land: the compressor of zlib is one file again, compiled as C`
- Body: `deflate.c of zlib 1.2.1 stood in 15 rows with a part of the file in each. It is one unit now in the row of z_deflate 0x00C006A0, compiled as C, and the other 14 rows include it. All 15 functions keep their bytes and call targets. With the trees unit, packed output equals that of Fable.exe's own functions in 90 runs.`
