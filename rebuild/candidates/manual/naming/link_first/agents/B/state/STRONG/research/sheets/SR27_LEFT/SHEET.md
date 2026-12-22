# SR27_LEFT: where every row of list SR27 is

Nothing is built from this sheet. It plans no row; no ruling is needed.

## Rows of the list per sheet (rows, blocks)
- CTXDEF_PAIR: 6 rows, 17 blocks
- IPTR_CTORS: 3 rows, 11 blocks
- VEC_MEMBERS_27: 20 rows, 27 blocks
- done at HEAD: 1 rows, 4 blocks
- COMBATACTION_VEC: 1 rows, 2 blocks
- FILL_N: 13 rows, 13 blocks
- APPEARANCEENTRY_RESIZE: 1 rows, 1 blocks
- HDR_VECRESIZE: 6 rows, 6 blocks
- EXPERIENCESPEND_RESIZE: 1 rows, 1 blocks
- CLOTHINGSUITPART_FIND: 1 rows, 1 blocks
- VECMEMBERS: 1 rows, 1 blocks
- SORT_PARTICLEVEC: 1 rows, 1 blocks
- SORT_MORPHENTRY: 1 rows, 1 blocks
- SORT_SKELMORPH: 1 rows, 1 blocks
- VERTEXBLEND2_ERASE: 1 rows, 1 blocks

## Rows not planned by me, and why
- 00475e92 00476123 00478be4 004ed07d 004f9d32 00b2ec80: HDR_VECRESIZE. complete older sheet, checked against HEAD: no row it edits has changed; build it as it is.
- 00579ef5: EXPERIENCESPEND_RESIZE. complete older sheet, checked against HEAD: no row it edits has changed; build it as it is.
- 0046ffd0: APPEARANCEENTRY_RESIZE. complete older sheet, checked against HEAD: no row it edits has changed; build it as it is.
- 00656fab: VECMEMBERS. complete older sheet, checked against HEAD: no row it edits has changed; build it as it is.
- 00abea40: VERTEXBLEND2_ERASE. complete older sheet, checked against HEAD: no row it edits has changed; build it as it is.
- 005ba7f9: CLOTHINGSUITPART_FIND. complete older sheet, checked against HEAD: no row it edits has changed; build it as it is.
- 0076aae0: SORT_PARTICLEVEC. complete older sheet, checked against HEAD: no row it edits has changed; build it as it is.
- 0081bda0: SORT_MORPHENTRY. complete older sheet, checked against HEAD: no row it edits has changed; build it as it is.
- 008b2580: COMBATACTION_VEC. complete older sheet, checked against HEAD: no row it edits has changed; build it as it is.
- 0086c620: SORT_SKELMORPH. held by kit agent B6 (B_SH_SORT_SKELMORPH).
- 009d2a40: done at HEAD. landed kit B_VECFILL_1 respelt 00567560 to its own vector; 009ccb20 00a5b590 00ac85d0 00f3ae50 now use the name of 009d2a40: no edit.

## Rows of the `others` column left alone
- 004706f6 00470a28 00656f6d 00f34c50 00f35450 00a96ae0 00f3f780 00428d80 00f27d10 0040e9a0: held by account A; my names do not depend on them.

## Order
- HDR_VECRESIZE (00475e92) calls 00440e00 of VEC_MEMBERS_27; the two names are independent, any order.
- Read: HEAD state of every row the older sheets edit. Not read again: their recipes and drafts.

STATUS: READY (index only)
