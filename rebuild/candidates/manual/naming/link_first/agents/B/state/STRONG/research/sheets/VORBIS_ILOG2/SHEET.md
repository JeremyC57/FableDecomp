# VORBIS_ILOG2: libvorbis ilog2 becomes a file static of each file, as in retail

Settles 00c8f060 (9 uses) and 00ca17a0 (1 use), and 00c8db60 with its 2 uses. 8 rows to edit, no header, no name changes.

## Names and copies
- Retail has ONE COPY PER FILE, so one shared unit for all is wrong: info.c 00c8db60, block.c 00c8f060, floor1.c 00ca17a0 (all `static int ilog2`), and mapping0.c 00c9ec20 (named ilog there).
- Sources: the libvorbis 1.0.1 files, and vendor_signatures.tsv, which gives file and name for 00c8db60, 00c8f060, 00c9ec20 at grade high. 00ca17a0 has no vendor line; its one caller is floor1_pack 00ca17c0 and it stands directly before it.
- Today all four rows define an external @ilog2@4 and the callers bind whichever the link keeps.

## Rows to edit (all in src/, NOT compiled)
- 00c8f200 00c8f5f0 00c8ff00 00c8e6e0: the declaration of ilog2 becomes `static __declspec(noinline)` with the library body, inside the extern "C" block. 00ca17c0: its existing definition becomes static.
- 00c8f060 00c8db60 00ca17a0: include rows (Option S) of the caller in their own file. Self stays @ilog2@4, now with internal linkage.
- Precedent for statics as rows: __vds_shared_init@12 in 00c8f200 itself, __vorbis_pack_info in 00c8e6e0.
- Tests: none includes its row; no edit.

## Decisions
- 00c9ec20 stays: it is the only external @ilog2@4 left and nobody binds it. A respell to ilog would need the two mapping0 rows and settles nothing.
- After the kit the name @ilog2@4 is the self of four rows, three of them static. The three have no external symbol, so they cannot take uses from each other. To check: that A's census accepts a static self for a thin row (it does for 00c8f200, which is not thin).

## Read or inferred
- Read: all calls in retail, the row sources, the library sources. Inferred: 00c8f200 and 00c8e6e0 keep their bytes with the body in sight. The vendor objects, built from the whole files with the static in sight, equal retail there, so this is likely;
  00ca17c0 has the body in its unit already.

STATUS: READY TO TRY (compile 00c8f200 first, then 00c8e6e0; if either changes bytes, stop and report)
